//! Original GBK setup tables. Row order and language-specific coverage are preserved.
use crate::protocol::Protocol;

#[derive(Debug, Clone)]
pub struct Catalog {
    pub models: Vec<Model>,
    pub profiles: Vec<Profile>,
    pub debug: Vec<DebugProfile>,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Model {
    pub major: u16,
    pub minor_start: u16,
    pub minor_end: u16,
    pub endian: u8,
    pub name: String,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Profile {
    pub major: u16,
    pub minor_start: u16,
    pub minor_end: u16,
    /// 0: little endian, 1: big endian, 255: match either device byte order.
    pub endian: u8,
    pub registers: Vec<Register>,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Register {
    pub address: u16,
    pub name: String,
    /// Bytes for SCServo/PWM; 16-bit register count for Modbus.
    pub width: u8,
    pub default: Option<i32>,
    /// -1: no direction bit; -2: two's complement; >= 0: sign/magnitude bit.
    pub sign_bit: i8,
    pub region: String,
    pub access: String,
    /// A configuration value of -1 means no configured limit.
    pub min: Option<i32>,
    pub max: Option<i32>,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct DebugProfile {
    pub major: u16,
    pub minor_start: u16,
    pub minor_end: u16,
    pub endian: u8,
    pub feedback_start: u16,
    pub feedback_end: u16,
    pub control_start: u16,
    pub position_scale: u16,
    pub speed_scale: u16,
    pub target_position: u16,
    pub torque_switch: u16,
    pub reserved: [u16; 2],
}

fn version_matches(major: u16, start: u16, end: u16, wanted_major: u16, minor: u16) -> bool {
    major == wanted_major && (start..=end).contains(&minor)
}

fn endian_matches(configured: u8, device: u8) -> bool {
    configured == 255 || configured == device
}

fn number<T: std::str::FromStr>(text: &str, line: usize, field: &str) -> Result<T, String> {
    text.parse()
        .map_err(|_| format!("Configuration line {line}: invalid {field}: {text:?}"))
}

fn optional_number(text: &str, line: usize, field: &str) -> Result<Option<i32>, String> {
    if text.is_empty() {
        Ok(None)
    } else {
        number(text, line, field).map(Some)
    }
}

fn header(fields: &[&str], line: usize) -> Result<(u16, u16, u16, u8), String> {
    let major = number(fields[0], line, "major version")?;
    let start = number(fields[1], line, "first minor version")?;
    let end = number(fields[2], line, "last minor version")?;
    let endian = number(fields[3], line, "byte order")?;
    if start > end || ![0, 1, 255].contains(&endian) {
        return Err(format!(
            "Configuration line {line}: invalid version range or byte order"
        ));
    }
    Ok((major, start, end, endian))
}

impl Catalog {
    /// Display language must not remove devices or change register addresses and limits.
    pub fn desktop(protocol: Protocol, english: bool) -> Result<Self, String> {
        let mut catalog = Self::embedded(protocol, false)?;
        if english {
            let labels = Self::embedded(protocol, true)?;
            let fallback: std::collections::BTreeMap<String, String> =
                serde_json::from_str(include_str!("../assets/register-labels-en.json"))
                    .map_err(|error| error.to_string())?;
            for model in &mut catalog.models {
                if let Some(label) = labels.models.iter().find(|m| {
                    m.major == model.major
                        && m.minor_start == model.minor_start
                        && m.minor_end == model.minor_end
                        && m.endian == model.endian
                }) {
                    model.name.clone_from(&label.name);
                }
            }
            for profile in &mut catalog.profiles {
                for register in &mut profile.registers {
                    if let Some(label) = labels
                        .profiles
                        .iter()
                        .filter(|p| {
                            p.major == profile.major
                                && p.minor_start <= profile.minor_start
                                && p.minor_end >= profile.minor_end
                                && (p.endian == 255
                                    || profile.endian == 255
                                    || p.endian == profile.endian)
                        })
                        .find_map(|p| {
                            p.registers.iter().find(|r| {
                                r.address == register.address && r.width == register.width
                            })
                        })
                    {
                        register.name.clone_from(&label.name);
                    } else if let Some(label) = fallback.get(&register.name) {
                        register.name.clone_from(label);
                    }
                }
            }
        }
        Ok(catalog)
    }

    pub fn embedded(protocol: Protocol, english: bool) -> Result<Self, String> {
        let bytes: &[u8] = match (protocol, english) {
            (Protocol::ScServo, false) => include_bytes!("../assets/setup.log"),
            (Protocol::ScServo, true) => include_bytes!("../assets/setup_en.log"),
            (Protocol::Modbus, false) => include_bytes!("../assets/setup_modbus.log"),
            (Protocol::Modbus, true) => include_bytes!("../assets/setup_modbus_en.log"),
            (Protocol::Pwm, false) => include_bytes!("../assets/setup_pwm.log"),
            (Protocol::Pwm, true) => include_bytes!("../assets/setup_pwm_en.log"),
        };
        Self::parse_gbk(bytes)
    }

    pub fn parse_gbk(bytes: &[u8]) -> Result<Self, String> {
        if bytes.len() > 1024 * 1024 {
            return Err("Configuration exceeds 1 MiB".into());
        }
        let (text, _, errors) = encoding_rs::GBK.decode(bytes);
        if errors {
            return Err("Configuration contains invalid GBK text".into());
        }
        Self::parse(&text)
    }

    pub fn parse(text: &str) -> Result<Self, String> {
        let mut catalog = Self {
            models: vec![],
            profiles: vec![],
            debug: vec![],
        };
        let mut section = "";
        let mut profile: Option<Profile> = None;
        let mut terminated = false;
        for (index, raw) in text.lines().enumerate() {
            let line = index + 1;
            let row = raw.trim().trim_start_matches('\u{feff}');
            if row.is_empty() {
                continue;
            }
            if row.starts_with('[') {
                match row {
                    "[调试]" | "[型号]" | "[内存]" => {
                        if !section.is_empty() {
                            return Err(format!("Configuration line {line}: nested section"));
                        }
                        section = row;
                        terminated = false;
                    }
                    "[调试结束]" | "[型号结束]" | "[内存结束]" => {
                        let expected = match section {
                            "[调试]" => "[调试结束]",
                            "[型号]" => "[型号结束]",
                            "[内存]" => "[内存结束]",
                            _ => "",
                        };
                        if row != expected {
                            return Err(format!(
                                "Configuration line {line}: unexpected section end"
                            ));
                        }
                        if section == "[内存]" {
                            catalog.profiles.push(profile.take().ok_or_else(|| {
                                format!("Configuration line {line}: missing profile header")
                            })?);
                        }
                        section = "";
                    }
                    _ => return Err(format!("Configuration line {line}: unknown section {row}")),
                }
                continue;
            }
            if section.is_empty() || terminated {
                continue;
            }
            let fields: Vec<_> = row.split(',').map(str::trim).collect();
            if fields[0] == "NULL" {
                terminated = true;
                continue;
            }
            match section {
                "[型号]" => {
                    if fields.len() != 5 {
                        return Err(format!("Configuration line {line}: model needs 5 fields"));
                    }
                    let (major, minor_start, minor_end, endian) = header(&fields, line)?;
                    catalog.models.push(Model {
                        major,
                        minor_start,
                        minor_end,
                        endian,
                        name: fields[4].into(),
                    });
                }
                "[调试]" => {
                    if fields.len() != 13 {
                        return Err(format!(
                            "Configuration line {line}: debug profile needs 13 fields"
                        ));
                    }
                    let (major, minor_start, minor_end, endian) = header(&fields, line)?;
                    let numbers = fields[4..]
                        .iter()
                        .map(|value| number(value, line, "debug value"))
                        .collect::<Result<Vec<u16>, _>>()?;
                    if numbers[0] > numbers[1] {
                        return Err(format!(
                            "Configuration line {line}: reversed feedback range"
                        ));
                    }
                    catalog.debug.push(DebugProfile {
                        major,
                        minor_start,
                        minor_end,
                        endian,
                        feedback_start: numbers[0],
                        feedback_end: numbers[1],
                        control_start: numbers[2],
                        position_scale: numbers[3],
                        speed_scale: numbers[4],
                        target_position: numbers[5],
                        torque_switch: numbers[6],
                        reserved: [numbers[7], numbers[8]],
                    });
                }
                "[内存]" if profile.is_none() => {
                    if fields.len() != 4 {
                        return Err(format!(
                            "Configuration line {line}: memory profile needs 4 header fields"
                        ));
                    }
                    let (major, minor_start, minor_end, endian) = header(&fields, line)?;
                    profile = Some(Profile {
                        major,
                        minor_start,
                        minor_end,
                        endian,
                        registers: vec![],
                    });
                }
                "[内存]" => {
                    if fields.len() != 9 {
                        return Err(format!(
                            "Configuration line {line}: register needs 9 fields"
                        ));
                    }
                    let width = number(fields[2], line, "width")?;
                    let sign_bit = number(fields[4], line, "direction bit")?;
                    if !(1..=2).contains(&width) || !(-2..=15).contains(&sign_bit) {
                        return Err(format!(
                            "Configuration line {line}: unsupported register width or sign bit"
                        ));
                    }
                    let min = optional_number(fields[7], line, "minimum")?.filter(|v| *v != -1);
                    let max = optional_number(fields[8], line, "maximum")?.filter(|v| *v != -1);
                    if min.zip(max).is_some_and(|(a, b)| a > b) {
                        return Err(format!("Configuration line {line}: reversed value limits"));
                    }
                    profile.as_mut().unwrap().registers.push(Register {
                        address: number(fields[0], line, "address")?,
                        name: fields[1].into(),
                        width,
                        default: optional_number(fields[3], line, "default")?,
                        sign_bit,
                        region: fields[5].into(),
                        access: fields[6].into(),
                        min,
                        max,
                    });
                }
                _ => unreachable!(),
            }
        }
        if !section.is_empty() {
            return Err("Configuration ends before its section terminator".into());
        }
        if catalog.profiles.is_empty() {
            return Err("Configuration has no memory profiles".into());
        }
        Ok(catalog)
    }

    /// Without device byte order, select the first matching source row.
    pub fn profile(&self, major: u16, minor: u16) -> Option<&Profile> {
        self.profiles
            .iter()
            .find(|p| version_matches(p.major, p.minor_start, p.minor_end, major, minor))
    }

    pub fn profile_for_endian(&self, major: u16, minor: u16, endian: u8) -> Option<&Profile> {
        self.profiles.iter().find(|p| {
            version_matches(p.major, p.minor_start, p.minor_end, major, minor)
                && endian_matches(p.endian, endian)
        })
    }

    pub fn model_name(&self, major: u16, minor: u16) -> Option<&str> {
        self.models
            .iter()
            .find(|m| version_matches(m.major, m.minor_start, m.minor_end, major, minor))
            .map(|m| m.name.as_str())
    }

    pub fn model_for_endian(&self, major: u16, minor: u16, endian: u8) -> Option<&Model> {
        self.models.iter().find(|m| {
            version_matches(m.major, m.minor_start, m.minor_end, major, minor)
                && endian_matches(m.endian, endian)
        })
    }

    pub fn debug_profile(&self, major: u16, minor: u16) -> Option<&DebugProfile> {
        self.debug
            .iter()
            .find(|p| version_matches(p.major, p.minor_start, p.minor_end, major, minor))
    }

    pub fn debug_profile_for_endian(
        &self,
        major: u16,
        minor: u16,
        endian: u8,
    ) -> Option<&DebugProfile> {
        self.debug.iter().find(|p| {
            version_matches(p.major, p.minor_start, p.minor_end, major, minor) && p.endian == endian
        })
    }
}

impl Profile {
    pub fn register(&self, address: u16) -> Option<&Register> {
        self.registers.iter().find(|r| r.address == address)
    }

    /// Address range includes unnamed/reserved gaps, as in the original file export.
    pub fn region_span(&self, region: &str) -> Option<(u16, u16)> {
        let rows: Vec<_> = self
            .registers
            .iter()
            .filter(|r| r.region == region)
            .collect();
        let start = rows.first()?.address;
        let last = rows.last()?;
        let end = last.address.checked_add(u16::from(last.width))?;
        Some((start, end.checked_sub(start)?))
    }
}

impl Register {
    pub fn writable(&self) -> bool {
        matches!(self.access.as_str(), "rw" | "读写")
    }
    pub fn default_only(&self) -> bool {
        matches!(self.access.as_str(), "d" | "默认")
    }

    pub fn decode_value(&self, raw: u16, protocol: Protocol) -> i32 {
        if protocol == Protocol::Modbus {
            return if self.sign_bit == -2 {
                i32::from(raw as i16)
            } else {
                i32::from(raw)
            };
        }
        let raw = if self.width == 1 { raw & 0xff } else { raw };
        match self.sign_bit {
            -2 if self.width == 1 => i32::from(raw as u8 as i8),
            bit if bit >= 0 && raw & (1u16 << bit) != 0 => {
                i32::from((-(i32::from(raw & !(1u16 << bit)))) as i16)
            }
            _ if self.width == 2 => i32::from(raw as i16),
            _ => i32::from(raw),
        }
    }

    pub fn encode_value(&self, value: i32, protocol: Protocol) -> Result<u16, String> {
        if self.min.is_some_and(|min| value < min) || self.max.is_some_and(|max| value > max) {
            return Err(format!(
                "{}: value {value} is outside configured limits {:?}..{:?}",
                self.name, self.min, self.max
            ));
        }
        let bits = if protocol == Protocol::Modbus {
            16
        } else {
            u32::from(self.width) * 8
        };
        let max = (1i32 << bits) - 1;
        let minimum = -(1i32 << (bits - 1));
        if value < minimum || value > max {
            return Err(format!("{}: value does not fit {bits} bits", self.name));
        }
        if protocol != Protocol::Modbus && self.sign_bit >= 0 {
            let magnitude = value.unsigned_abs();
            let mask = 1u32 << self.sign_bit;
            if magnitude & mask != 0 {
                return Err(format!(
                    "{}: magnitude overlaps its direction bit",
                    self.name
                ));
            }
            Ok((magnitude | if value < 0 { mask } else { 0 }) as u16)
        } else {
            Ok((value as u32 & max as u32) as u16)
        }
    }

    pub fn decode_bytes(
        &self,
        bytes: &[u8],
        protocol: Protocol,
        endian: u8,
    ) -> Result<i32, String> {
        let width = if protocol == Protocol::Modbus {
            2
        } else {
            usize::from(self.width)
        };
        if bytes.len() != width {
            return Err(format!(
                "{}: expected {width} bytes, received {}",
                self.name,
                bytes.len()
            ));
        }
        let raw = if width == 1 {
            u16::from(bytes[0])
        } else {
            match endian {
                0 => u16::from_le_bytes([bytes[0], bytes[1]]),
                1 => u16::from_be_bytes([bytes[0], bytes[1]]),
                _ => return Err("A concrete device byte order is required".into()),
            }
        };
        Ok(self.decode_value(raw, protocol))
    }

    pub fn encode_bytes(
        &self,
        value: i32,
        protocol: Protocol,
        endian: u8,
    ) -> Result<Vec<u8>, String> {
        let raw = self.encode_value(value, protocol)?;
        if protocol != Protocol::Modbus && self.width == 1 {
            return Ok(vec![raw as u8]);
        }
        match endian {
            0 => Ok(raw.to_le_bytes().to_vec()),
            1 => Ok(raw.to_be_bytes().to_vec()),
            _ => Err("A concrete device byte order is required".into()),
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn desktop_language_preserves_every_model_and_register_constraint() {
        for protocol in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
            let original = Catalog::embedded(protocol, false).unwrap();
            let mut english = Catalog::desktop(protocol, true).unwrap();
            for profile in &english.profiles {
                for register in &profile.registers {
                    assert!(
                        register.name.is_ascii(),
                        "Untranslated register: {}",
                        register.name
                    );
                }
            }
            for (model, baseline) in english.models.iter_mut().zip(&original.models) {
                model.name.clone_from(&baseline.name);
            }
            assert_eq!(english.models, original.models);
            assert_eq!(english.debug, original.debug);
            for (translated, baseline) in english.profiles.iter_mut().zip(&original.profiles) {
                for (register, reference) in
                    translated.registers.iter_mut().zip(&baseline.registers)
                {
                    register.name.clone_from(&reference.name);
                }
            }
            assert_eq!(english.profiles, original.profiles);
        }
    }

    #[test]
    fn all_six_original_tables_are_complete() {
        for (protocol, english, models, profiles, registers) in [
            (Protocol::ScServo, false, 77, 6, 321),
            (Protocol::ScServo, true, 75, 6, 309),
            (Protocol::Modbus, false, 17, 4, 218),
            (Protocol::Modbus, true, 9, 2, 81),
            (Protocol::Pwm, false, 12, 7, 334),
            (Protocol::Pwm, true, 5, 2, 30),
        ] {
            let catalog = Catalog::embedded(protocol, english).unwrap();
            assert_eq!(catalog.models.len(), models);
            assert_eq!(catalog.profiles.len(), profiles);
            assert_eq!(
                catalog
                    .profiles
                    .iter()
                    .map(|p| p.registers.len())
                    .sum::<usize>(),
                registers
            );
        }
    }

    #[test]
    fn byte_order_disambiguates_overlapping_firmware() {
        let catalog = Catalog::embedded(Protocol::ScServo, false).unwrap();
        assert_eq!(catalog.model_name(9, 3), Some("STS3215"));
        assert_eq!(catalog.profile_for_endian(3, 20, 0).unwrap().endian, 0);
        assert_eq!(catalog.profile_for_endian(3, 20, 1).unwrap().endian, 1);
        assert_eq!(
            catalog
                .debug_profile_for_endian(3, 20, 1)
                .unwrap()
                .position_scale,
            4
        );
        assert!(catalog.profile(3, 60).is_none());
        let modbus = Catalog::embedded(Protocol::Modbus, false).unwrap();
        assert_eq!(modbus.profile_for_endian(20, 0, 1).unwrap().endian, 255);
    }

    #[test]
    fn signed_values_and_original_display_conversion() {
        let catalog = Catalog::embedded(Protocol::ScServo, false).unwrap();
        let register = catalog
            .profile_for_endian(3, 0, 0)
            .unwrap()
            .register(42)
            .unwrap();
        assert_eq!(
            register
                .decode_bytes(&[0x7b, 0x80], Protocol::ScServo, 0)
                .unwrap(),
            -123
        );
        assert_eq!(
            register.encode_bytes(-123, Protocol::ScServo, 1).unwrap(),
            [0x80, 0x7b]
        );
        assert!(register.encode_value(32767, Protocol::ScServo).is_err());
        let modbus = Catalog::embedded(Protocol::Modbus, false).unwrap();
        let register = modbus.profile(20, 0).unwrap().register(257).unwrap();
        assert_eq!(
            register
                .decode_bytes(&[0xff, 0x85], Protocol::Modbus, 1)
                .unwrap(),
            -123
        );
        let pwm = Catalog::embedded(Protocol::Pwm, false).unwrap();
        let register = pwm.profile(25, 0).unwrap().register(142).unwrap();
        assert_eq!(
            register.decode_bytes(&[0xff], Protocol::Pwm, 1).unwrap(),
            -1
        );
        assert_eq!(
            register.encode_bytes(-127, Protocol::Pwm, 1).unwrap(),
            [0x81]
        );
    }

    #[test]
    fn bad_configuration_never_becomes_a_partial_catalog() {
        assert!(Catalog::parse("[内存]\n3,0,39,0\n0,ID,2,0,-1,EPROM,rw,0,253").is_err());
        assert!(Catalog::parse_gbk(&[0x81]).is_err());
    }
}
