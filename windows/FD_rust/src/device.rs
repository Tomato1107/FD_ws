//! Device operations traced to FD.exe 1.9.8.5 application handlers.
use crate::{
    catalog::{Catalog, DebugProfile, Profile},
    protocol::{Bus, Protocol, WriteMode},
};

#[derive(Clone, Debug)]
pub struct Device {
    pub id: u8,
    /// Firmware major, firmware minor, byte order, model major, model minor.
    pub identity: [u8; 5],
    pub endian: u8,
    pub name: String,
    pub profile: Profile,
    pub debug: DebugProfile,
}

#[derive(Clone, Debug)]
pub struct Feedback {
    /// Position, target, torque, speed, current, temperature, volts, moving flag.
    /// Missing bytes in the original configured range are NaN, never stale stack data.
    pub values: [f64; 8],
    pub status: u8,
    pub goal_speed: f64,
    /// Original CSV integer fields (voltage remains tenths of volts); absent for short replies.
    pub raw_csv: Option<[i16; 8]>,
}

#[derive(Clone, Debug)]
pub struct Motion {
    pub position: i32,
    pub acceleration: i32,
    pub speed: i32,
    pub torque: i32,
}

fn identity(protocol: Protocol, bytes: &[u8]) -> Result<[u8; 5], String> {
    match protocol {
        Protocol::ScServo if bytes.len() == 5 => Ok(bytes.try_into().unwrap()),
        Protocol::Pwm if bytes.len() == 4 => Ok([bytes[2], bytes[1], 255, bytes[0], 255]),
        Protocol::Modbus if bytes.len() == 8 => {
            let firmware = u16::from_le_bytes([bytes[0], bytes[1]]);
            let model = u16::from_le_bytes([bytes[2], bytes[3]]);
            if firmware / 100 > 255 || model / 100 > 255 {
                return Err("Device version does not fit the original identity format".into());
            }
            Ok([
                (firmware / 100) as u8,
                (firmware % 100) as u8,
                255,
                (model / 100) as u8,
                (model % 100) as u8,
            ])
        }
        _ => Err("Device identity response has the wrong length".into()),
    }
}

fn resolve(id: u8, mut identity: [u8; 5], catalog: &Catalog) -> Result<Device, String> {
    let model = catalog
        .models
        .iter()
        .find(|model| {
            model.major == u16::from(identity[3])
                && (identity[2] == 255
                    || (model.endian == identity[2]
                        && (model.minor_start..=model.minor_end).contains(&u16::from(identity[4]))))
        })
        .ok_or_else(|| {
            format!(
                "Unknown device model {}.{} / byte order {}",
                identity[3], identity[4], identity[2]
            )
        })?;
    if identity[2] == 255 {
        identity[2] = model.endian;
    }
    let endian = identity[2];
    if endian > 1 {
        return Err("Device byte order could not be established".into());
    }
    let profile = catalog
        .profile_for_endian(u16::from(identity[0]), u16::from(identity[1]), endian)
        .ok_or_else(|| {
            format!(
                "No memory profile for firmware {}.{} / byte order {endian}",
                identity[0], identity[1]
            )
        })?
        .clone();
    let debug = catalog
        .debug_profile_for_endian(u16::from(identity[0]), u16::from(identity[1]), endian)
        .ok_or_else(|| {
            format!(
                "No debug profile for firmware {}.{} / byte order {endian}",
                identity[0], identity[1]
            )
        })?
        .clone();
    if debug.position_scale == 0 {
        return Err("Device configuration has a zero position scale".into());
    }
    Ok(Device {
        id,
        identity,
        endian,
        name: model.name.clone(),
        profile,
        debug,
    })
}

pub fn identify(bus: &mut Bus, id: u8, catalog: &Catalog) -> Result<Device, String> {
    let protocol = bus.protocol;
    let bytes = bus.read(id, 0, if protocol == Protocol::ScServo { 5 } else { 4 })?;
    resolve(id, identity(protocol, &bytes)?, catalog)
}

/// 0x406C60: one SC read, then reinterpret unknown identity as PWM; only a failed
/// SC read falls through to Modbus. A successful identification selects bus.protocol.
pub fn identify_auto(bus: &mut Bus, id: u8, english: bool) -> Result<(Protocol, Device), String> {
    let sc = Catalog::embedded(Protocol::ScServo, english)?;
    let pwm = Catalog::embedded(Protocol::Pwm, english)?;
    let modbus = Catalog::embedded(Protocol::Modbus, english)?;
    identify_auto_with_catalogs(bus, id, &sc, &pwm, &modbus)
}
pub fn identify_auto_with_catalogs(
    bus: &mut Bus,
    id: u8,
    sc: &Catalog,
    pwm: &Catalog,
    modbus: &Catalog,
) -> Result<(Protocol, Device), String> {
    let previous = bus.protocol;
    bus.protocol = Protocol::ScServo;
    let result = (|| {
        match bus.read(id, 0, 9) {
            Ok(bytes) => {
                let sc_identity = identity(Protocol::ScServo, &bytes[..5])?;
                // Only an unknown model triggers PWM reinterpretation, not a missing debug profile.
                if sc.models.iter().any(|m| {
                    m.major == u16::from(sc_identity[3])
                        && (sc_identity[2] == 255
                            || (m.endian == sc_identity[2]
                                && (m.minor_start..=m.minor_end)
                                    .contains(&u16::from(sc_identity[4]))))
                }) {
                    resolve(id, sc_identity, &sc).map(|d| (Protocol::ScServo, d))
                } else {
                    Ok::<_, String>(pwm.clone())
                        .and_then(|c| resolve(id, identity(Protocol::Pwm, &bytes[..4])?, &c))
                        .map(|d| (Protocol::Pwm, d))
                }
            }
            Err(sc_error) => {
                if id > 247 {
                    Err(sc_error)
                } else {
                    bus.protocol = Protocol::Modbus;
                    bus.read(id, 0, 4)
                        .and_then(|bytes| {
                            let mut version = identity(Protocol::Modbus, &bytes)?;
                            version[2] = 1; // Original automatic scanner sets known Modbus byte order.
                            resolve(id, version, modbus)
                        })
                        .map(|d| (Protocol::Modbus, d))
                        .map_err(|e| format!("SCServo: {sc_error}; Modbus: {e}"))
                }
            }
        }
    })();
    bus.protocol = result.as_ref().map(|(p, _)| *p).unwrap_or(previous);
    result
}
fn signed_magnitude(value: u16, bit: u8) -> i16 {
    let mask = 1u16 << bit;
    if value & mask == 0 {
        value as i16
    } else {
        (-(i32::from(value & !mask))) as i16
    }
}

pub(crate) fn decode_feedback(
    protocol: Protocol,
    endian: u8,
    bytes: &[u8],
    packet_status: u8,
) -> Result<Feedback, String> {
    if endian > 1 {
        return Err("Device byte order is unknown".into());
    }
    let word = |offset: usize, sign: Option<u8>| -> f64 {
        let Some(pair) = bytes.get(offset..offset + 2) else {
            return f64::NAN;
        };
        let raw = if protocol == Protocol::Modbus || endian == 0 {
            u16::from_le_bytes([pair[0], pair[1]])
        } else {
            u16::from_be_bytes([pair[0], pair[1]])
        };
        f64::from(if let Some(bit) = sign {
            signed_magnitude(raw, bit)
        } else {
            raw as i16
        })
    };
    let byte = |offset: usize| -> f64 { bytes.get(offset).map_or(f64::NAN, |v| f64::from(*v)) };
    let unsigned_word = |offset: usize| -> f64 {
        bytes
            .get(offset..offset + 2)
            .map_or(f64::NAN, |p| f64::from(u16::from_le_bytes([p[0], p[1]])))
    };
    let (values, status) = match protocol {
        Protocol::ScServo => (
            [
                word(0, Some(15)),
                word(11, Some(15)),
                word(4, Some(10)),
                word(2, Some(15)),
                word(13, Some(15)),
                byte(7),
                byte(6) / 10.0,
                byte(10),
            ],
            packet_status,
        ),
        Protocol::Pwm => (
            [
                word(0, None),
                word(6, None),
                word(4, None),
                word(2, None),
                word(10, None),
                byte(8),
                byte(9) / 10.0,
                byte(12),
            ],
            packet_status,
        ),
        Protocol::Modbus => (
            [
                word(2, None),
                word(16, None),
                word(6, None),
                word(4, None),
                word(14, None),
                unsigned_word(10),
                unsigned_word(8) / 10.0,
                unsigned_word(12),
            ],
            bytes.first().copied().unwrap_or(0),
        ),
    };
    let goal_speed = match protocol {
        Protocol::ScServo => word(15, Some(15)),
        Protocol::Pwm => word(14, None),
        Protocol::Modbus => word(18, None),
    };
    let csv_status = match protocol {
        Protocol::ScServo => byte(9),
        Protocol::Pwm => byte(13),
        Protocol::Modbus => word(0, None),
    };
    let mut csv_values = values;
    csv_values[6] *= 10.0;
    csv_values[7] = csv_status;
    let raw_csv = if csv_values.iter().all(|v| v.is_finite()) {
        Some(csv_values.map(|v| v as i16))
    } else {
        None
    };
    Ok(Feedback {
        values,
        status,
        goal_speed,
        raw_csv,
    })
}

pub fn feedback(bus: &mut Bus, device: &Device) -> Result<Feedback, String> {
    let count = device
        .debug
        .feedback_end
        .checked_sub(device.debug.feedback_start)
        .and_then(|v| v.checked_add(1))
        .ok_or("Invalid configured feedback range")?;
    let count = count.min(if bus.protocol == Protocol::Modbus {
        29
    } else {
        17
    });
    let data = bus.read(device.id, device.debug.feedback_start, count)?;
    decode_feedback(bus.protocol, device.endian, &data, bus.last_status)
}

fn bounded(value: i32, min: i32, max: i32, field: &str) -> Result<i32, String> {
    if (min..=max).contains(&value) {
        Ok(value)
    } else {
        Err(format!("{field} must be in {min}..{max}"))
    }
}
fn magnitude(value: i32, bit: u8, field: &str) -> Result<u16, String> {
    let mask = 1u32 << bit;
    if value.unsigned_abs() >= mask {
        return Err(format!("{field} magnitude exceeds its {bit}-bit field"));
    }
    Ok((value.unsigned_abs() | if value < 0 { mask } else { 0 }) as u16)
}
fn word_bytes(value: u16, endian: u8) -> Result<[u8; 2], String> {
    match endian {
        0 => Ok(value.to_le_bytes()),
        1 => Ok(value.to_be_bytes()),
        _ => Err("Device byte order is unknown".into()),
    }
}

pub(crate) fn motion_payload(
    protocol: Protocol,
    device: &Device,
    motion: &Motion,
) -> Result<(u16, Vec<u8>), String> {
    let position = bounded(motion.position, -30719, 30719, "Position")?;
    match protocol {
        Protocol::Pwm => Ok((
            device.debug.target_position,
            word_bytes(position as u16, device.endian)?.to_vec(),
        )),
        Protocol::Modbus => {
            let speed = bounded(motion.speed, -32768, 32767, "Speed")?;
            let acceleration = bounded(motion.acceleration, 0, 65535, "Acceleration")?;
            // 0x413040 sends only position when either speed or acceleration is zero.
            let values = if speed == 0 || acceleration == 0 {
                vec![position as u16]
            } else {
                vec![position as u16, 1, acceleration as u16, speed as u16]
            };
            Ok((128, values.into_iter().flat_map(u16::to_le_bytes).collect()))
        }
        Protocol::ScServo => {
            let mut data = vec![bounded(motion.acceleration, 0, 255, "Acceleration")? as u8];
            // UI 0x402560 encodes torque at bit 10 even for later firmware profiles.
            for value in [
                magnitude(position, 15, "Position")?,
                magnitude(motion.torque, 10, "Torque")?,
                magnitude(motion.speed, 15, "Speed")?,
            ] {
                data.extend_from_slice(&word_bytes(value, device.endian)?);
            }
            Ok((device.debug.control_start, data))
        }
    }
}

fn compatible_mode(protocol: Protocol, mode: WriteMode) -> Result<(), String> {
    if protocol != Protocol::ScServo && mode != WriteMode::Normal {
        Err("The original supports synchronized/deferred motion only for SCServo devices".into())
    } else {
        Ok(())
    }
}

pub fn motion(
    bus: &mut Bus,
    device: &Device,
    value: &Motion,
    mode: WriteMode,
    ids: &[u8],
) -> Result<(), String> {
    compatible_mode(bus.protocol, mode)?;
    let (address, data) = motion_payload(bus.protocol, device, value)?;
    if mode == WriteMode::Sync {
        bus.sync_write(ids, address, &data)
    } else {
        bus.write(device.id, address, &data, mode)
    }
}

pub fn torque(
    bus: &mut Bus,
    device: &Device,
    on: bool,
    mode: WriteMode,
    ids: &[u8],
) -> Result<(), String> {
    compatible_mode(bus.protocol, mode)?;
    let (address, data) = if bus.protocol == Protocol::Modbus {
        (129, vec![u8::from(on), 0])
    } else {
        (device.debug.torque_switch, vec![u8::from(on)])
    };
    if mode == WriteMode::Sync {
        bus.sync_write(ids, address, &data)
    } else {
        bus.write(device.id, address, &data, mode)
    }
}

fn named_address(device: &Device, names: &[&str]) -> Option<u16> {
    device
        .profile
        .registers
        .iter()
        .find(|r| names.contains(&r.name.as_str()))
        .map(|r| r.address)
}

fn temporary_timeout(
    bus: &mut Bus,
    action: impl FnOnce(&mut Bus) -> Result<(), String>,
) -> Result<(), String> {
    let previous = bus.timeout_ms();
    bus.set_timeout(500)?;
    let result = action(bus);
    let restored = bus.set_timeout(previous);
    match (result, restored) {
        (Ok(()), Ok(())) => Ok(()),
        (Err(e), Ok(())) => Err(e),
        (Ok(()), Err(e)) => Err(format!(
            "Operation finished, but restoring serial timeout failed: {e}"
        )),
        (Err(e), Err(r)) => Err(format!("{e}; restoring serial timeout also failed: {r}")),
    }
}

fn unlock(bus: &mut Bus, device: &Device) -> Result<Option<u16>, String> {
    let torque = named_address(device, &["扭矩开关", "Torque Enable"]);
    let lock = named_address(device, &["锁标志", "Lock", "EPROM Lock Sign"]);
    if let Some(address) = torque {
        bus.write(device.id, address, &[0], WriteMode::Normal)?;
    }
    if let Some(address) = lock {
        bus.write(device.id, address, &[0], WriteMode::Normal)?;
    }
    Ok(torque)
}

pub fn calibrate(bus: &mut Bus, device: &Device) -> Result<(), String> {
    if bus.protocol == Protocol::Pwm {
        return Err("The original does not provide median calibration for PWM devices".into());
    }
    temporary_timeout(bus, |bus| {
        if bus.protocol == Protocol::Modbus {
            bus.write(device.id, 134, &[4, 0], WriteMode::Normal)
        } else {
            let torque = unlock(bus, device)?;
            bus.command(device.id, 11)?;
            if let Some(address) = torque {
                bus.write(device.id, address, &[128], WriteMode::Normal)?;
            }
            Ok(())
        }
    })
}

pub fn restore(bus: &mut Bus, device: &Device) -> Result<(), String> {
    temporary_timeout(bus, |bus| {
        if bus.protocol == Protocol::Modbus {
            bus.write(device.id, 133, &[64, 0], WriteMode::Normal)?;
            bus.write(device.id, 134, &[8, 0], WriteMode::Normal)
        } else {
            unlock(bus, device)?;
            bus.command(device.id, 6)
        }
    })
}

/// Parameter-page Ctrl+B: device-internal backup, separate from exporting a file.
pub fn backup(bus: &mut Bus, device: &Device) -> Result<(), String> {
    temporary_timeout(bus, |bus| {
        if bus.protocol == Protocol::Modbus {
            bus.write(device.id, 133, &[64, 0], WriteMode::Normal)?;
            bus.write(device.id, 134, &[16, 0], WriteMode::Normal)
        } else {
            unlock(bus, device)?;
            bus.command(device.id, 9)
        }
    })
}

#[cfg(test)]
mod tests {
    use super::*;
    fn servo(endian: u8) -> Device {
        resolve(
            1,
            [3, 20, endian, 9, if endian == 0 { 3 } else { 15 }],
            &Catalog::embedded(Protocol::ScServo, false).unwrap(),
        )
        .unwrap()
    }
    #[test]
    fn all_identity_formats_and_catalog_resolution() {
        assert_eq!(
            identity(Protocol::ScServo, &[3, 1, 0, 9, 3]).unwrap(),
            [3, 1, 0, 9, 3]
        );
        assert_eq!(
            identity(Protocol::Pwm, &[49, 3, 23, 1]).unwrap(),
            [23, 3, 255, 49, 255]
        );
        assert_eq!(
            identity(Protocol::Modbus, &[0xd0, 7, 0xd5, 7, 0, 0, 0, 0]).unwrap(),
            [20, 0, 255, 20, 5]
        );
        assert_eq!(servo(0).name, "STS3215");
        assert_eq!(servo(1).name, "SCS15-2");
        let pwm = Catalog::embedded(Protocol::Pwm, false).unwrap();
        assert_eq!(resolve(1, [23, 3, 255, 49, 255], &pwm).unwrap().endian, 1);
        assert!(resolve(
            1,
            [255, 0, 0, 9, 3],
            &Catalog::embedded(Protocol::ScServo, false).unwrap()
        )
        .is_err());
    }
    #[test]
    fn original_motion_packing_and_mode_rules() {
        let motion = Motion {
            position: -123,
            acceleration: 20,
            speed: -456,
            torque: -500,
        };
        assert_eq!(
            motion_payload(Protocol::ScServo, &servo(0), &motion).unwrap(),
            (41, vec![20, 123, 128, 244, 5, 200, 129])
        );
        assert_eq!(
            motion_payload(Protocol::ScServo, &servo(1), &motion).unwrap(),
            (41, vec![20, 128, 123, 5, 244, 129, 200])
        );
        assert_eq!(
            motion_payload(Protocol::Modbus, &servo(0), &motion).unwrap(),
            (128, vec![133, 255, 1, 0, 20, 0, 56, 254])
        );
        let stopped = Motion {
            acceleration: 0,
            ..motion.clone()
        };
        assert_eq!(
            motion_payload(Protocol::Modbus, &servo(0), &stopped)
                .unwrap()
                .1,
            [133, 255]
        );
        let invalid = Motion {
            torque: 1024,
            ..motion.clone()
        };
        assert!(motion_payload(Protocol::ScServo, &servo(0), &invalid).is_err());
        assert!(compatible_mode(Protocol::Pwm, WriteMode::Sync).is_err());
    }
    #[test]
    fn feedback_offsets_signs_and_voltage_units() {
        let sc = [
            123, 128, 200, 129, 244, 5, 120, 35, 0, 0x20, 1, 234, 128, 111, 128, 0, 0,
        ];
        assert_eq!(
            decode_feedback(Protocol::ScServo, 0, &sc, 0x20)
                .unwrap()
                .values,
            [-123.0, -234.0, -500.0, -456.0, -111.0, 35.0, 12.0, 1.0]
        );
        let mb = [
            0x20, 0, 133, 255, 56, 254, 12, 254, 120, 0, 35, 0, 1, 0, 145, 255, 22, 255, 0, 0,
        ];
        let feedback = decode_feedback(Protocol::Modbus, 1, &mb, 0).unwrap();
        assert_eq!(
            feedback.values,
            [-123.0, -234.0, -500.0, -456.0, -111.0, 35.0, 12.0, 1.0]
        );
        assert_eq!(feedback.status, 0x20);
        let short = decode_feedback(Protocol::Pwm, 1, &[0, 123, 1, 200, 0], 0).unwrap();
        assert_eq!(short.values[0], 123.0);
        assert_eq!(short.values[3], 456.0);
        assert!(short.values[2].is_nan());
        assert!(short.values[1].is_nan());
    }
    #[test]
    fn original_goal_speed_and_csv_do_not_use_display_voltage() {
        let bytes = [0, 1, 0, 2, 0, 3, 123, 34, 0, 0x28, 1, 0, 4, 0, 5, 0, 6];
        let f = decode_feedback(Protocol::ScServo, 1, &bytes, 0x20).unwrap();
        assert_eq!(f.goal_speed, 6.0);
        assert_eq!(f.values[6], 12.3);
        assert_eq!(f.status, 0x20);
        assert_eq!(f.raw_csv.unwrap(), [1, 4, 3, 2, 5, 34, 123, 0x28]);
        assert!(decode_feedback(Protocol::Pwm, 1, &bytes[..5], 0)
            .unwrap()
            .raw_csv
            .is_none());
    }
}
