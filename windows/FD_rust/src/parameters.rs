//! Parameter operations reconstructed from FD 0x408CE0..0x40E130.
use crate::{
    catalog::{Profile, Register},
    device::Device,
    formats::{ParameterFile, ParameterKind, Segment},
    protocol::{Bus, Protocol, WriteMode},
};
use std::{collections::BTreeMap, thread, time::Duration};

fn unit(protocol: Protocol) -> usize {
    if protocol == Protocol::Modbus {
        2
    } else {
        1
    }
}
fn wire_endian(protocol: Protocol, device: &Device) -> u8 {
    if protocol == Protocol::Modbus {
        0
    } else {
        device.endian
    }
}
fn named<'a>(profile: &'a Profile, names: &[&str]) -> Option<&'a Register> {
    profile
        .registers
        .iter()
        .find(|r| names.iter().any(|name| r.name.eq_ignore_ascii_case(name)))
}
fn lock_address(protocol: Protocol, device: &Device) -> Option<u16> {
    if protocol == Protocol::Modbus {
        Some(133)
    } else {
        named(&device.profile, &["Lock", "EPROM Lock Sign", "锁标志"]).map(|r| r.address)
    }
}
fn baud_settings(value: u16, protocol: Protocol) -> Result<(u32, u8), String> {
    let sc = [
        1_000_000, 500_000, 250_000, 128_000, 115_200, 76_800, 57_600, 38_400, 19_200, 14_400,
        9_600, 4_800,
    ];
    let mb = [
        256_000, 128_000, 115_200, 57_600, 56_000, 38_400, 19_200, 14_400, 9_600, 4_800,
    ];
    let rates: &[u32] = if protocol == Protocol::Modbus {
        &mb
    } else {
        &sc
    };
    let parity = (value >> 4) as u8;
    if parity > 2 {
        return Err("Parameter specifies an unsupported parity value".into());
    }
    let baud = *rates
        .get(usize::from(value & 15))
        .ok_or("Parameter specifies an unsupported baud-rate code")?;
    Ok((baud, parity))
}
fn spans(profile: &Profile) -> Result<Vec<(String, u16, u16)>, String> {
    let mut result = vec![];
    for r in &profile.registers {
        if result.iter().any(|(region, _, _)| region == &r.region) {
            continue;
        }
        let (address, count) = profile
            .region_span(&r.region)
            .ok_or_else(|| format!("Invalid {} memory range", r.region))?;
        if count == 0 {
            return Err("Empty memory range".into());
        }
        result.push((r.region.clone(), address, count));
    }
    Ok(result)
}
fn read_range(bus: &mut Bus, id: u8, address: u16, count: u16) -> Result<Vec<u8>, String> {
    let maximum = if bus.protocol == Protocol::Modbus {
        29
    } else {
        253
    };
    let mut data = vec![];
    let mut offset = 0;
    while offset < count {
        let chunk = (count - offset).min(maximum);
        let next = address.checked_add(offset).ok_or("Read address overflow")?;
        let bytes = bus.read(id, next, chunk)?;
        if bytes.len() != usize::from(chunk) * unit(bus.protocol) {
            return Err("Incomplete parameter read".into());
        }
        data.extend(bytes);
        offset += chunk;
    }
    Ok(data)
}

fn decode_regions(
    protocol: Protocol,
    device: &Device,
    regions: &BTreeMap<String, (u16, Vec<u8>)>,
) -> Result<Vec<(u16, i32)>, String> {
    let mut values = vec![];
    for r in &device.profile.registers {
        if r.name == "NULL" {
            continue;
        }
        let Some((start, data)) = regions.get(&r.region) else {
            continue;
        };
        let offset = usize::from(
            r.address
                .checked_sub(*start)
                .ok_or("Register precedes its memory range")?,
        ) * unit(protocol);
        let length = usize::from(r.width) * unit(protocol);
        let value = r.decode_bytes(
            data.get(offset..offset + length)
                .ok_or("Register exceeds its memory range")?,
            protocol,
            wire_endian(protocol, device),
        )?;
        values.push((r.address, value));
    }
    Ok(values)
}
fn response_level(bus: &mut Bus, device: &Device, values: &[(u16, i32)]) {
    if let Some(register) = named(
        &device.profile,
        &["Ack Level", "Status Return Level", "应答状态级别"],
    ) {
        if let Some((_, value)) = values
            .iter()
            .find(|(address, _)| *address == register.address)
        {
            bus.set_response_level(*value != 0);
        }
    }
}
pub fn read_all(bus: &mut Bus, device: &Device) -> Result<Vec<(u16, i32)>, String> {
    let mut regions = BTreeMap::new();
    for (region, address, count) in spans(&device.profile)? {
        regions.insert(
            region,
            (address, read_range(bus, device.id, address, count)?),
        );
    }
    let values = decode_regions(bus.protocol, device, &regions)?;
    response_level(bus, device, &values);
    Ok(values)
}
#[derive(Debug)]
pub struct PollResult {
    pub values: Vec<(u16, i32)>,
    pub any_success: bool,
    pub failures: Vec<(String, String)>,
}
pub fn read_poll(bus: &mut Bus, device: &Device) -> Result<PollResult, String> {
    let result = poll_with(bus.protocol, device, |address, count| {
        read_range(bus, device.id, address, count)
    })?;
    response_level(bus, device, &result.values);
    Ok(result)
}
fn poll_with(
    protocol: Protocol,
    device: &Device,
    mut read: impl FnMut(u16, u16) -> Result<Vec<u8>, String>,
) -> Result<PollResult, String> {
    let order = if protocol == Protocol::Modbus {
        ["INFO", "EPROM", "SRAM", "RONLY", "DEFAULT"]
    } else {
        ["EPROM1", "SRAM1", "EPROM", "SRAM", "DEFAULT"]
    };
    let ranges = spans(&device.profile)?;
    if let Some((region, _, _)) = ranges
        .iter()
        .find(|(region, _, _)| !order.contains(&region.as_str()))
    {
        return Err(format!("Unknown parameter region: {region}"));
    }
    let mut regions = BTreeMap::new();
    let mut result = PollResult {
        values: vec![],
        any_success: false,
        failures: vec![],
    };
    for region in order {
        let Some((_, address, count)) = ranges.iter().find(|(name, _, _)| name == region) else {
            continue;
        };
        match read(*address, *count) {
            Ok(data) => {
                regions.insert(region.to_string(), (*address, data));
                result.any_success |= protocol == Protocol::Modbus || region != "DEFAULT";
            }
            Err(error) => result.failures.push((region.to_string(), error)),
        }
    }
    result.values = decode_regions(protocol, device, &regions)?;
    Ok(result)
}

fn save_regions(protocol: Protocol) -> &'static [&'static str] {
    match protocol {
        Protocol::Pwm => &["EPROM"],
        Protocol::Modbus => &["INFO", "EPROM", "DEFAULT"],
        Protocol::ScServo => &["EPROM", "DEFAULT", "EPROM1"],
    }
}

pub fn save(bus: &mut Bus, device: &Device) -> Result<ParameterFile, String> {
    let mut segments = vec![];
    for &region in save_regions(bus.protocol) {
        if let Some((address, count)) = device.profile.region_span(region) {
            let data = read_range(bus, device.id, address, count)?;
            let values = if bus.protocol == Protocol::Modbus {
                data.chunks_exact(2)
                    .map(|b| u16::from_le_bytes([b[0], b[1]]))
                    .collect()
            } else {
                data.into_iter().map(u16::from).collect()
            };
            segments.push(Segment { address, values });
        } else if region != "EPROM1" {
            segments.push(Segment {
                address: 0,
                values: vec![],
            });
        }
    }
    let file = ParameterFile {
        kind: match bus.protocol {
            Protocol::Pwm => ParameterKind::Dat,
            Protocol::ScServo => ParameterKind::Xdat,
            Protocol::Modbus => ParameterKind::Mdat,
        },
        segments,
    };
    file.encode()?;
    Ok(file)
}

#[derive(Debug, Clone, PartialEq, Eq)]
enum Operation {
    Write {
        address: u16,
        data: Vec<u8>,
        bulk: bool,
    },
    Settings(u32, u8),
    Response(bool),
    Id(u8),
    Command(u8),
}
fn write(address: u16, raw: u16, protocol: Protocol) -> Operation {
    Operation::Write {
        address,
        data: if protocol == Protocol::Modbus {
            raw.to_le_bytes().to_vec()
        } else {
            vec![raw as u8]
        },
        bulk: false,
    }
}
fn bulk(
    address: u16,
    data: &[u8],
    protocol: Protocol,
    operations: &mut Vec<Operation>,
) -> Result<(), String> {
    let size = unit(protocol);
    let maximum = if protocol == Protocol::Modbus {
        54
    } else {
        252
    };
    for (index, chunk) in data.chunks(maximum).enumerate() {
        let next = usize::from(address) + index * maximum / size;
        let next = u16::try_from(next).map_err(|_| "Write address overflow")?;
        operations.push(Operation::Write {
            address: next,
            data: chunk.to_vec(),
            bulk: protocol == Protocol::Modbus,
        });
    }
    Ok(())
}
fn unlock(operations: &mut Vec<Operation>, protocol: Protocol, device: &Device, factory: bool) {
    if protocol != Protocol::Modbus {
        if let Some(torque) = named(&device.profile, &["Torque Enable", "扭矩开关"]) {
            operations.push(write(torque.address, 0, protocol));
        }
    }
    if let Some(lock) = lock_address(protocol, device) {
        operations.push(write(
            lock,
            if factory && protocol == Protocol::Modbus {
                128
            } else {
                0
            },
            protocol,
        ));
    }
}
fn relock(operations: &mut Vec<Operation>, protocol: Protocol, device: &Device) {
    if let Some(lock) = lock_address(protocol, device) {
        operations.push(write(lock, 1, protocol));
    }
}
fn segment_bytes(segment: &Segment, protocol: Protocol) -> Vec<u8> {
    if protocol == Protocol::Modbus {
        segment
            .values
            .iter()
            .flat_map(|v| v.to_le_bytes())
            .collect()
    } else {
        segment.values.iter().map(|v| *v as u8).collect()
    }
}

fn validate_identity(
    protocol: Protocol,
    device: &Device,
    file: &ParameterFile,
) -> Result<(), String> {
    let identity = if protocol == Protocol::Pwm {
        let v = &file.segments[0].values;
        if v.len() < 4 {
            return Err("PWM parameter file has no complete identity".into());
        }
        [
            v[2] as u8,
            v[1] as u8,
            device.endian,
            v[0] as u8,
            device.identity[4],
        ]
    } else {
        file.identity(device.endian)?
            .ok_or("Parameter file has no identity")?
    };
    let p = &device.profile;
    if u16::from(identity[0]) != p.major
        || !(p.minor_start..=p.minor_end).contains(&u16::from(identity[1]))
        || identity[2] != device.endian
        || identity[3..5] != device.identity[3..5]
    {
        let marker = if protocol == Protocol::Pwm {
            ""
        } else {
            "FD_PARAMETER_MISMATCH: "
        };
        return Err(format!(
            "{marker}Parameter identity {identity:?} does not match device {:?}",
            device.identity
        ));
    }
    Ok(())
}

fn import_plan(
    protocol: Protocol,
    device: &Device,
    file: &ParameterFile,
) -> Result<Vec<Operation>, String> {
    file.encode()?;
    let expected = match protocol {
        Protocol::Pwm => ParameterKind::Dat,
        Protocol::Modbus => ParameterKind::Mdat,
        Protocol::ScServo => ParameterKind::Xdat,
    };
    if file.kind != expected {
        return Err("Parameter format does not match the selected protocol".into());
    }
    validate_identity(protocol, device, file)?;
    let regions = save_regions(protocol);
    let mut operations = vec![];
    for (index, segment) in file.segments.iter().enumerate() {
        let region = regions[index];
        let span = device.profile.region_span(region);
        if segment.values.is_empty() {
            if span.is_some() {
                return Err(format!("Missing {region} parameter data"));
            }
            continue;
        }
        let (start, count) = span.ok_or_else(|| format!("Device has no {region} region"))?;
        if segment.address != start || segment.values.len() != usize::from(count) {
            return Err(format!(
                "{region} segment does not match the selected device's complete memory range"
            ));
        }
        let mut adjusted = segment.clone();
        let id_register = named(&device.profile, &["ID"]).filter(|r| r.region == region);
        if let Some(id) = id_register {
            adjusted.values[usize::from(id.address - start)] = u16::from(device.id);
        }
        let baud = named(&device.profile, &["baud rate", "波特率"])
            .filter(|r| r.region == region)
            .map(|r| baud_settings(adjusted.values[usize::from(r.address - start)], protocol))
            .transpose()?;
        let response = named(
            &device.profile,
            &["Ack Level", "Status Return Level", "应答状态级别"],
        )
        .filter(|r| r.region == region)
        .map(|r| adjusted.values[usize::from(r.address - start)] != 0);
        unlock(
            &mut operations,
            protocol,
            device,
            matches!(region, "INFO" | "DEFAULT"),
        );
        if let Some(enabled) = response {
            operations.push(Operation::Response(enabled));
        }
        bulk(
            start,
            &segment_bytes(&adjusted, protocol),
            protocol,
            &mut operations,
        )?;
        if let Some((baud, parity)) = baud {
            operations.push(Operation::Settings(baud, parity));
        }
        relock(&mut operations, protocol, device);
    }
    if protocol == Protocol::Modbus {
        operations.extend([
            write(133, 64, protocol),
            write(134, 16, protocol),
            Operation::Command(65),
        ]);
    } else if protocol == Protocol::ScServo {
        unlock(&mut operations, protocol, device, false);
        operations.extend([Operation::Command(9), Operation::Command(8)]);
    }
    Ok(operations)
}

/// Validate without touching the bus, so the editor can retain a rejected draft.
/// The worker still constructs and validates its own plan before performing writes.
pub fn validate_write(
    protocol: Protocol,
    device: &Device,
    address: u16,
    value: i32,
    allow_defaults: bool,
) -> Result<(), String> {
    write_plan(protocol, device, address, value, allow_defaults).map(|_| ())
}

fn write_plan(
    protocol: Protocol,
    device: &Device,
    address: u16,
    value: i32,
    allow_defaults: bool,
) -> Result<Vec<Operation>, String> {
    let r = device
        .profile
        .register(address)
        .ok_or("Address is not in the selected device profile")?;
    if !(r.writable() || (allow_defaults && r.default_only())) {
        return Err(if r.default_only() {
            "Factory/default-only registers require the restricted-edit switch"
        } else {
            "Register is read-only"
        }
        .into());
    }
    let data = r.encode_bytes(value, protocol, wire_endian(protocol, device))?;
    let is_id = r.name.eq_ignore_ascii_case("ID");
    if is_id
        && (value < if protocol == Protocol::Modbus { 1 } else { 0 }
            || value
                > if protocol == Protocol::Modbus {
                    247
                } else {
                    253
                })
    {
        return Err("Invalid device ID".into());
    }
    let settings = if r.name.eq_ignore_ascii_case("baud rate") || r.name == "波特率" {
        Some(baud_settings(value as u16, protocol)?)
    } else {
        None
    };
    let persistent = matches!(r.region.as_str(), "EPROM" | "EPROM1" | "DEFAULT" | "INFO");
    let mut operations = vec![];
    if persistent {
        unlock(
            &mut operations,
            protocol,
            device,
            matches!(r.region.as_str(), "INFO" | "DEFAULT"),
        );
    } else if protocol != Protocol::Modbus {
        if let Some(torque) = named(&device.profile, &["Torque Enable", "扭矩开关"]) {
            operations.push(write(torque.address, 0, protocol));
        }
    }
    if r.name.eq_ignore_ascii_case("Ack Level")
        || r.name.eq_ignore_ascii_case("Status Return Level")
        || r.name == "应答状态级别"
    {
        operations.push(Operation::Response(value != 0));
    }
    operations.push(Operation::Write {
        address,
        data,
        bulk: false,
    });
    if is_id {
        operations.push(Operation::Id(value as u8));
    }
    if let Some((baud, parity)) = settings {
        operations.push(Operation::Settings(baud, parity));
    }
    if persistent {
        relock(&mut operations, protocol, device);
    }
    Ok(operations)
}

fn verify_device(bus: &mut Bus, device: &Device) -> Result<(), String> {
    let identity = match bus.protocol {
        Protocol::Pwm => {
            let v = read_range(bus, device.id, 0, 4)?;
            [v[2], v[1], device.endian, v[0], device.identity[4]]
        }
        Protocol::ScServo => {
            let v = read_range(bus, device.id, 0, 5)?;
            [v[0], v[1], v[2], v[3], v[4]]
        }
        Protocol::Modbus => {
            let v = read_range(bus, device.id, 0, 4)?;
            let a = u16::from_le_bytes([v[0], v[1]]);
            let b = u16::from_le_bytes([v[2], v[3]]);
            [
                (a / 100) as u8,
                (a % 100) as u8,
                device.endian,
                (b / 100) as u8,
                (b % 100) as u8,
            ]
        }
    };
    if identity != device.identity {
        return Err(
            "Connected device identity changed; search and select the device again before writing"
                .into(),
        );
    }
    Ok(())
}
fn execute(bus: &mut Bus, device: &Device, operations: &[Operation]) -> Result<(), String> {
    let mut id = device.id;
    let original_timeout = bus.timeout_ms();
    bus.set_timeout(500)?;
    let mut result = Ok(());
    for operation in operations {
        let action = match operation {
            Operation::Write {
                address,
                data,
                bulk,
            } => {
                if *bulk {
                    bus.write_registers(id, *address, data)
                } else {
                    bus.write(id, *address, data, WriteMode::Normal)
                }
            }
            Operation::Settings(baud, parity) => {
                bus.set_baud(*baud).and_then(|_| bus.set_parity(*parity))
            }
            Operation::Response(enabled) => {
                bus.set_response_level(*enabled);
                Ok(())
            }
            Operation::Id(new) => {
                id = *new;
                Ok(())
            }
            Operation::Command(code) => bus.command(id, *code),
        };
        if let Err(error) = action {
            result=Err(format!("Parameter operation failed: {error}. Device parameters may be partly changed; read them again."));
            break;
        }
        if matches!(operation, Operation::Write { .. }) {
            thread::sleep(Duration::from_millis(100));
        }
    }
    if result.is_err() {
        if let Some(lock) = lock_address(bus.protocol, device) {
            let bytes = if bus.protocol == Protocol::Modbus {
                vec![1, 0]
            } else {
                vec![1]
            };
            if let Err(cleanup) = bus.write(id, lock, &bytes, WriteMode::Normal) {
                result = Err(format!(
                    "{} Re-lock also failed: {cleanup}",
                    result.unwrap_err()
                ));
            }
        }
    }
    let restore = bus.set_timeout(original_timeout);
    match (result, restore) {
        (Err(error), _) => Err(error),
        (Ok(()), Err(error)) => Err(format!(
            "Parameters written, but timeout restoration failed: {error}"
        )),
        _ => Ok(()),
    }
}

pub fn apply(bus: &mut Bus, device: &Device, file: &ParameterFile) -> Result<(), String> {
    let operations = import_plan(bus.protocol, device, file)?;
    verify_device(bus, device)?;
    execute(bus, device, &operations)
}

/// FD 0x4054C0 checks cached rows, excluding the selected row, without bus I/O.
pub fn check_id_collision(
    protocol: Protocol,
    device: &Device,
    address: u16,
    value: i32,
    devices: &[Device],
    selected_index: Option<usize>,
) -> Result<(), String> {
    let is_id = if protocol == Protocol::Modbus {
        address == 10
    } else {
        named(&device.profile, &["ID"]).is_some_and(|register| register.address == address)
    };
    if is_id
        && devices
            .iter()
            .enumerate()
            .any(|(index, other)| Some(index) != selected_index && other.id == value as u8)
    {
        return Err("FD_DUPLICATE_ID: The current ID servo already exists in the bus".into());
    }
    Ok(())
}

pub fn write_value(bus: &mut Bus, device: &Device, address: u16, value: i32) -> Result<(), String> {
    write_value_with_defaults(bus, device, address, value, false)
}

pub fn write_value_with_defaults(
    bus: &mut Bus,
    device: &Device,
    address: u16,
    value: i32,
    allow_defaults: bool,
) -> Result<(), String> {
    let operations = write_plan(bus.protocol, device, address, value, allow_defaults)?;
    verify_device(bus, device)?;
    execute(bus, device, &operations)
}

/// Call only after write_value succeeds, then re-identify the device at the returned ID.
pub fn changed_id(device: &Device, address: u16, value: i32) -> Option<u8> {
    device
        .profile
        .register(address)
        .filter(|r| r.name.eq_ignore_ascii_case("ID"))
        .and_then(|_| u8::try_from(value).ok())
        .filter(|id| *id <= 253)
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::catalog::Catalog;
    fn device(protocol: Protocol) -> Device {
        let (major, minor, model, endian) = match protocol {
            Protocol::ScServo => (3, 0, 9, 0),
            Protocol::Modbus => (20, 0, 20, 1),
            Protocol::Pwm => (25, 0, 49, 1),
        };
        let c = Catalog::embedded(protocol, false).unwrap();
        Device {
            id: 1,
            identity: [major, minor, endian, model, 0],
            endian,
            name: "Test device".into(),
            profile: c
                .profile_for_endian(major.into(), minor.into(), endian)
                .unwrap()
                .clone(),
            debug: c
                .debug_profile_for_endian(major.into(), minor.into(), endian)
                .unwrap()
                .clone(),
        }
    }
    #[test]
    fn collision_uses_cached_ids_excluding_only_the_selected_row() {
        for protocol in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
            let current = device(protocol);
            let mut other = current.clone();
            other.id = 2;
            let address = named(&current.profile, &["ID"]).unwrap().address;
            let rows = [current.clone(), other];
            let error =
                check_id_collision(protocol, &current, address, 2, &rows, Some(0)).unwrap_err();
            assert!(error.contains("FD_DUPLICATE_ID"));
            assert!(check_id_collision(protocol, &current, address, 3, &rows, Some(0)).is_ok());
            assert!(check_id_collision(protocol, &current, address, 1, &rows, Some(0)).is_ok());
            assert!(check_id_collision(protocol, &current, address, 2, &[], None).is_ok());
            assert!(check_id_collision(protocol, &current, address, 1, &rows, None).is_err());
            let same_ids = [current.clone(), current.clone()];
            for index in [0, 1] {
                assert!(
                    check_id_collision(protocol, &current, address, 1, &same_ids, Some(index))
                        .is_err()
                );
            }
        }
    }
    #[test]
    fn collision_does_not_filter_cached_devices_by_protocol_or_identity() {
        for protocol in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
            let current = device(protocol);
            let mut other = device(if protocol == Protocol::Pwm {
                Protocol::Modbus
            } else {
                Protocol::Pwm
            });
            other.id = 2;
            let address = named(&current.profile, &["ID"]).unwrap().address;
            assert!(check_id_collision(
                protocol,
                &current,
                address,
                2,
                &[current.clone(), other],
                Some(0)
            )
            .is_err());
        }
    }
    #[test]
    fn collision_uses_modbus_address_ten_and_sc_pwm_configured_id_address() {
        for protocol in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
            let mut current = device(protocol);
            current
                .profile
                .registers
                .iter_mut()
                .find(|r| r.name.eq_ignore_ascii_case("ID"))
                .unwrap()
                .address = 42;
            let rows = [current.clone()];
            let address = if protocol == Protocol::Modbus { 10 } else { 42 };
            assert!(check_id_collision(protocol, &current, address, 1, &rows, None).is_err());
            assert!(check_id_collision(
                protocol,
                &current,
                if protocol == Protocol::Modbus { 42 } else { 10 },
                1,
                &rows,
                None
            )
            .is_ok());
            current
                .profile
                .registers
                .iter_mut()
                .find(|r| r.name.eq_ignore_ascii_case("ID"))
                .unwrap()
                .name = "Renamed".into();
            assert_eq!(
                check_id_collision(protocol, &current, address, 1, &rows, None).is_err(),
                protocol == Protocol::Modbus
            );
        }
    }
    #[test]
    fn collision_low_byte_comparison_does_not_replace_write_validation() {
        let current = device(Protocol::ScServo);
        let address = named(&current.profile, &["ID"]).unwrap().address;
        assert!(check_id_collision(
            Protocol::ScServo,
            &current,
            address,
            257,
            std::slice::from_ref(&current),
            None
        )
        .is_err());
        assert!(write_plan(Protocol::ScServo, &current, address, 257, false).is_err());
    }
    #[test]
    fn parameter_mismatch_marker_only_classifies_complete_sc_modbus_identities() {
        for protocol in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
            let current = device(protocol);
            let mut wrong = fixture(&current, protocol);
            let model_index = if protocol == Protocol::ScServo {
                3
            } else if protocol == Protocol::Modbus {
                1
            } else {
                0
            };
            wrong.segments[0].values[model_index] += 1;
            let error = import_plan(protocol, &current, &wrong).unwrap_err();
            assert_eq!(
                error.starts_with("FD_PARAMETER_MISMATCH:"),
                protocol != Protocol::Pwm
            );
            assert!(error.contains("does not match device"));
            let mut truncated = fixture(&current, protocol);
            truncated.segments[0].values.truncate(1);
            assert!(!import_plan(protocol, &current, &truncated)
                .unwrap_err()
                .contains("FD_PARAMETER_MISMATCH"));
            let wrong_format = fixture(&device(Protocol::Pwm), Protocol::Pwm);
            if protocol != Protocol::Pwm {
                assert!(!import_plan(protocol, &current, &wrong_format)
                    .unwrap_err()
                    .contains("FD_PARAMETER_MISMATCH"));
            }
        }
    }
    #[test]
    fn collision_matches_original_machine_code_cases() {
        let cases: serde_json::Value = serde_json::from_str(include_str!(
            "../evidence/parameters-check/id-collision-cases.json"
        ))
        .unwrap();
        let cases = cases.as_array().unwrap();
        assert_eq!(cases.len(), 535);
        for protocol in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
            let current = device(protocol);
            let address = named(&current.profile, &["ID"]).unwrap().address;
            for case in cases {
                let rows: Vec<_> = case["ids"]
                    .as_array()
                    .unwrap()
                    .iter()
                    .map(|id| {
                        let mut row = current.clone();
                        row.id = id.as_u64().unwrap() as u8;
                        row
                    })
                    .collect();
                let selected = usize::try_from(case["selected_index"].as_i64().unwrap()).ok();
                let actual = check_id_collision(
                    protocol,
                    &current,
                    address,
                    case["value"].as_i64().unwrap() as i32,
                    &rows,
                    selected,
                )
                .is_err();
                assert_eq!(
                    actual,
                    case["collision"].as_bool().unwrap(),
                    "protocol {protocol:?}, case {case}"
                );
            }
        }
    }
    fn fixture(device: &Device, protocol: Protocol) -> ParameterFile {
        let mut segments = vec![];
        for &region in save_regions(protocol) {
            match device.profile.region_span(region) {
                Some((address, count)) => segments.push(Segment {
                    address,
                    values: vec![0; count.into()],
                }),
                None if region != "EPROM1" => segments.push(Segment {
                    address: 0,
                    values: vec![],
                }),
                _ => {}
            }
        }
        match protocol {
            Protocol::ScServo => {
                segments[0].values[..5].copy_from_slice(&device.identity.map(u16::from))
            }
            Protocol::Modbus => {
                segments[0].values[0] = 2000;
                segments[0].values[1] = 2000;
            }
            Protocol::Pwm => {
                segments[0].values[0] = 49;
                segments[0].values[1] = 0;
                segments[0].values[2] = 25;
            }
        }
        ParameterFile {
            kind: match protocol {
                Protocol::ScServo => ParameterKind::Xdat,
                Protocol::Modbus => ParameterKind::Mdat,
                Protocol::Pwm => ParameterKind::Dat,
            },
            segments,
        }
    }
    #[test]
    fn desktop_language_keeps_parameter_writes_and_import_operations_identical() {
        for protocol in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
            let baseline = Catalog::desktop(protocol, false).unwrap();
            let translated = Catalog::desktop(protocol, true).unwrap();
            for (zh, en) in baseline.profiles.iter().zip(&translated.profiles) {
                for names in [
                    &["Lock", "EPROM Lock Sign", "锁标志"][..],
                    &["Ack Level", "Status Return Level", "应答状态级别"][..],
                    &["Torque Enable", "扭矩开关"][..],
                ] {
                    assert_eq!(
                        named(zh, names).map(|r| r.address),
                        named(en, names).map(|r| r.address)
                    );
                }
            }
            let zh = device(protocol);
            let mut en = zh.clone();
            en.profile = translated
                .profile_for_endian(
                    u16::from(zh.identity[0]),
                    u16::from(zh.identity[1]),
                    zh.endian,
                )
                .unwrap()
                .clone();
            let file = fixture(&zh, protocol);
            assert_eq!(
                import_plan(protocol, &zh, &file).unwrap(),
                import_plan(protocol, &en, &file).unwrap()
            );
            for register in &zh.profile.registers {
                let value = register.default.unwrap_or(0);
                let first = write_plan(protocol, &zh, register.address, value, true);
                let second = write_plan(protocol, &en, register.address, value, true);
                assert_eq!(first.is_ok(), second.is_ok());
                if let (Ok(first), Ok(second)) = (first, second) {
                    assert_eq!(first, second, "{protocol:?} address {}", register.address);
                }
            }
        }
    }
    #[test]
    fn plans_all_protocols_without_hardware() {
        for p in [Protocol::ScServo, Protocol::Modbus, Protocol::Pwm] {
            let d = device(p);
            let f = fixture(&d, p);
            let plan = import_plan(p, &d, &f).unwrap();
            assert!(!plan.is_empty());
            for op in plan {
                if let Operation::Write { data, .. } = op {
                    assert!(data.len() <= if p == Protocol::Modbus { 54 } else { 252 });
                }
            }
        }
    }
    #[test]
    fn invalid_last_segment_cannot_produce_a_write_plan() {
        let d = device(Protocol::ScServo);
        let mut f = fixture(&d, Protocol::ScServo);
        f.segments.last_mut().unwrap().address += 1;
        assert!(import_plan(Protocol::ScServo, &d, &f).is_err());
        let mut f = fixture(&d, Protocol::ScServo);
        f.segments[0].values[3] = 10;
        assert!(import_plan(Protocol::ScServo, &d, &f).is_err());
    }
    #[test]
    fn import_preserves_device_id_and_modbus_factory_unlock() {
        let d = device(Protocol::Modbus);
        let mut f = fixture(&d, Protocol::Modbus);
        f.segments[1].values[0] = 8;
        let plan = import_plan(Protocol::Modbus, &d, &f).unwrap();
        assert_eq!(plan[0], write(133, 128, Protocol::Modbus));
        assert!(plan.iter().any(
            |op| matches!(op,Operation::Write{address:10,data,bulk:true} if data[..2]==[1,0])
        ));
        assert_eq!(plan.last(), Some(&Operation::Command(65)));
    }
    #[test]
    fn single_writes_enforce_permissions_limits_and_new_id_for_relock() {
        let d = device(Protocol::ScServo);
        assert!(write_plan(Protocol::ScServo, &d, 0, 1, false).is_err());
        assert!(write_plan(Protocol::ScServo, &d, 3, 1, false).is_err());
        assert!(write_plan(Protocol::ScServo, &d, 5, 254, false).is_err());
        let plan = write_plan(Protocol::ScServo, &d, 5, 2, false).unwrap();
        let id = plan.iter().position(|op| *op == Operation::Id(2)).unwrap();
        assert!(id < plan.len() - 1);
        assert_eq!(plan.last(), Some(&write(55, 1, Protocol::ScServo)));
    }
    #[test]
    fn actual_baud_tables_and_little_endian_modbus() {
        assert_eq!(baud_settings(4, Protocol::ScServo).unwrap(), (115200, 0));
        assert_eq!(baud_settings(0x22, Protocol::Modbus).unwrap(), (115200, 2));
        assert!(baud_settings(12, Protocol::Modbus).is_err());
        let d = device(Protocol::Modbus);
        let plan = write_plan(Protocol::Modbus, &d, 12, 500, false).unwrap();
        assert!(plan
            .iter()
            .any(|op| matches!(op,Operation::Write{address:12,data,..} if data==&[244,1])));
    }

    #[test]
    fn default_switch_does_not_bypass_read_only_or_range_checks() {
        let d = device(Protocol::ScServo);
        assert!(write_plan(Protocol::ScServo, &d, 4, 9, false).is_err());
        assert!(write_plan(Protocol::ScServo, &d, 4, 9, true).is_ok());
        assert!(write_plan(Protocol::ScServo, &d, 0, 1, true).is_err());
        let d = device(Protocol::Modbus);
        assert!(write_plan(Protocol::Modbus, &d, 384, 3, false).is_err());
        let plan = write_plan(Protocol::Modbus, &d, 384, 3, true).unwrap();
        assert_eq!(plan.first(), Some(&write(133, 128, Protocol::Modbus)));
        assert_eq!(changed_id(&d, 10, 7), Some(7));
        assert_eq!(changed_id(&d, 11, 7), None);
    }
    fn poll_device(protocol: Protocol) -> Device {
        let mut d = device(protocol);
        let names = if protocol == Protocol::Modbus {
            ["INFO", "EPROM", "SRAM", "RONLY", "DEFAULT"]
        } else {
            ["EPROM1", "SRAM1", "EPROM", "SRAM", "DEFAULT"]
        };
        d.profile.registers = names
            .iter()
            .enumerate()
            .map(|(index, name)| Register {
                address: (index * 10) as u16,
                name: name.to_string(),
                width: 1,
                default: None,
                sign_bit: -1,
                region: name.to_string(),
                access: "rw".into(),
                min: None,
                max: None,
            })
            .rev()
            .collect();
        d
    }
    #[test]
    fn poll_uses_original_order_and_continues_failed_regions_for_all_protocols() {
        for protocol in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
            let d = poll_device(protocol);
            let mut calls = vec![];
            let result = poll_with(protocol, &d, |address, count| {
                calls.push((address, count));
                if address == 10 {
                    Err("timeout".into())
                } else {
                    Ok(vec![1; count as usize * unit(protocol)])
                }
            })
            .unwrap();
            assert_eq!(calls, [(0, 1), (10, 1), (20, 1), (30, 1), (40, 1)]);
            assert!(result.any_success);
            assert_eq!(result.failures.len(), 1);
            assert_eq!(
                result
                    .values
                    .iter()
                    .map(|&(address, _)| address)
                    .collect::<Vec<_>>(),
                [40, 30, 20, 0]
            );
        }
    }
    #[test]
    fn default_only_gate_differs_between_sc_pwm_and_modbus() {
        for protocol in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
            let d = poll_device(protocol);
            let result = poll_with(protocol, &d, |address, _| {
                if address == 40 {
                    Ok(if protocol == Protocol::Modbus {
                        vec![0x34, 0x12]
                    } else {
                        vec![42]
                    })
                } else {
                    Err("timeout".into())
                }
            })
            .unwrap();
            assert_eq!(result.any_success, protocol == Protocol::Modbus);
            assert_eq!(result.failures.len(), 4);
            assert_eq!(
                result.values,
                [(
                    40,
                    if protocol == Protocol::Modbus {
                        0x1234
                    } else {
                        42
                    }
                )]
            );
        }
    }
    #[test]
    fn poll_all_failures_do_not_invent_first_read_values() {
        let d = poll_device(Protocol::ScServo);
        let result = poll_with(Protocol::ScServo, &d, |_, _| Err("timeout".into())).unwrap();
        assert!(!result.any_success);
        assert!(result.values.is_empty());
        assert_eq!(result.failures.len(), 5);
    }
}
