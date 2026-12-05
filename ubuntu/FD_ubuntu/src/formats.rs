//! Parameter files and online envelopes reconstructed from FD 1.9.8.5.
use base64::Engine;
use serde_json::Value;

/// Read a user-selected regular file before parsing without allocating past its format limit.
pub fn read_file(path: &std::path::Path, maximum: usize) -> Result<Vec<u8>, String> {
    use std::{io::Read, os::unix::fs::OpenOptionsExt};
    let file = std::fs::OpenOptions::new()
        .read(true)
        .custom_flags(libc::O_NOFOLLOW | libc::O_NONBLOCK)
        .open(path)
        .map_err(|error| error.to_string())?;
    let metadata = file.metadata().map_err(|error| error.to_string())?;
    if !metadata.is_file() || metadata.len() > maximum as u64 {
        return Err(format!("Select a regular file of at most {maximum} bytes"));
    }
    let mut bytes = Vec::new();
    file.take(maximum as u64 + 1)
        .read_to_end(&mut bytes)
        .map_err(|error| error.to_string())?;
    if bytes.len() > maximum {
        return Err(format!("File exceeds {maximum} bytes"));
    }
    Ok(bytes)
}

/// The UI obtains overwrite confirmation before sending an export command.
pub fn write_file(path: &std::path::Path, bytes: &[u8]) -> Result<(), String> {
    use std::{io::Write, os::unix::fs::OpenOptionsExt};
    let mut file = std::fs::OpenOptions::new()
        .write(true)
        .create(true)
        .mode(0o600)
        .custom_flags(libc::O_NOFOLLOW | libc::O_NONBLOCK)
        .open(path)
        .map_err(|error| error.to_string())?;
    if !file
        .metadata()
        .map_err(|error| error.to_string())?
        .is_file()
    {
        return Err("Export path must be a regular file".into());
    }
    file.set_len(0)
        .and_then(|()| file.write_all(bytes))
        .and_then(|()| file.sync_all())
        .map_err(|error| error.to_string())
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct FirmwareImage {
    pub data: Vec<u8>,
    pub mode: crate::firmware::FirmwareMode,
    pub binary: bool,
    /// HEX records are rebased to their lowest 16-bit address before transfer.
    pub base_address: u16,
}

impl FirmwareImage {
    pub fn decode(
        extension: &str,
        bytes: &[u8],
        hex_mode: crate::firmware::FirmwareMode,
    ) -> Result<Self, String> {
        use crate::firmware::{FirmwareMode, MAX_FIRMWARE_SIZE};
        let extension = extension.trim_start_matches('.').to_ascii_lowercase();
        let mode = match extension.as_str() {
            "bin" => FirmwareMode::Bus,
            "fbin" => FirmwareMode::Pwm,
            "mbin" => FirmwareMode::Modbus,
            "xbin" => FirmwareMode::Open,
            "hex" => hex_mode,
            _ => return Err(format!("Unsupported firmware extension: {extension}")),
        };
        if extension == "hex" {
            if mode == FirmwareMode::Open {
                return Err("The original HEX transfer does not support open mode".into());
            }
            let (base_address, data) = decode_hex(bytes)?;
            Ok(Self {
                data,
                mode,
                binary: false,
                base_address,
            })
        } else {
            if bytes.is_empty() || bytes.len() > MAX_FIRMWARE_SIZE {
                return Err(format!(
                    "Binary firmware must contain 1 to {MAX_FIRMWARE_SIZE} bytes"
                ));
            }
            Ok(Self {
                data: bytes.to_vec(),
                mode,
                binary: true,
                base_address: 0,
            })
        }
    }
}

fn decode_hex(bytes: &[u8]) -> Result<(u16, Vec<u8>), String> {
    if bytes.len() > 1024 * 1024 {
        return Err("HEX file exceeds 1 MiB".into());
    }
    let text = std::str::from_utf8(bytes).map_err(|_| "HEX file is not ASCII text")?;
    let mut records: Vec<(u16, Vec<u8>)> = vec![];
    for (index, row) in text.lines().enumerate() {
        let line = index + 1;
        let hex = row
            .strip_prefix(':')
            .ok_or_else(|| format!("HEX line {line}: missing ':'"))?;
        if hex.len() < 10 || hex.len() % 2 != 0 || !hex.bytes().all(|b| b.is_ascii_hexdigit()) {
            return Err(format!("HEX line {line}: invalid record syntax"));
        }
        let decoded = (0..hex.len())
            .step_by(2)
            .map(|position| u8::from_str_radix(&hex[position..position + 2], 16).unwrap())
            .collect::<Vec<_>>();
        let count = usize::from(decoded[0]);
        if decoded.len() != count + 5 {
            return Err(format!("HEX line {line}: byte count does not match record"));
        }
        if decoded.iter().fold(0u8, |sum, b| sum.wrapping_add(*b)) != 0 {
            return Err(format!("HEX line {line}: checksum mismatch"));
        }
        let address = u16::from_be_bytes([decoded[1], decoded[2]]);
        let data = &decoded[4..4 + count];
        match decoded[3] {
            0 => {
                if count == 0 || count > 16 {
                    return Err(format!(
                        "HEX line {line}: original FD records must contain 1 to 16 data bytes"
                    ));
                }
                if usize::from(address) + count > 65536 {
                    return Err(format!(
                        "HEX line {line}: record crosses the 16-bit address space"
                    ));
                }
                records.push((address, data.to_vec()));
            }
            1 if count == 0 && address == 0 => {}
            2 | 4 if count == 2 && address == 0 && data == [0, 0] => {}
            2 | 4 => {
                return Err(format!(
                    "HEX line {line}: nonzero extended addresses are not supported by original FD"
                ))
            }
            3 | 5 if count == 4 && address == 0 => {}
            _ => {
                return Err(format!(
                    "HEX line {line}: unsupported record type or record length"
                ))
            }
        }
    }
    if records.is_empty() {
        return Err("HEX file has no data records".into());
    }
    records.sort_by_key(|(address, _)| *address);
    let base = records[0].0;
    let end = records
        .iter()
        .map(|(address, data)| usize::from(*address) + data.len())
        .max()
        .unwrap();
    let length = end - usize::from(base);
    if length > crate::firmware::MAX_FIRMWARE_SIZE {
        return Err("HEX image exceeds the original 16-bit transfer length".into());
    }
    let mut output = vec![0xff; length];
    // Stable address ordering also preserves the original last-write behavior for overlaps.
    for (address, data) in records {
        let offset = usize::from(address - base);
        output[offset..offset + data.len()].copy_from_slice(&data);
    }
    Ok((base, output))
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum ParameterKind {
    Dat,
    Xdat,
    Mdat,
}

impl ParameterKind {
    pub fn from_extension(extension: &str) -> Result<Self, String> {
        match extension
            .trim_start_matches('.')
            .to_ascii_lowercase()
            .as_str()
        {
            "dat" => Ok(Self::Dat),
            "xdat" => Ok(Self::Xdat),
            "mdat" => Ok(Self::Mdat),
            _ => Err(format!("Unsupported parameter extension: {extension}")),
        }
    }

    pub fn extension(self) -> &'static str {
        match self {
            Self::Dat => "dat",
            Self::Xdat => "xdat",
            Self::Mdat => "mdat",
        }
    }
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Segment {
    pub address: u16,
    /// Raw bytes for DAT/XDAT; raw 16-bit register values for MDAT.
    pub values: Vec<u16>,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct ParameterFile {
    pub kind: ParameterKind,
    /// DAT: EPROM. XDAT: EPROM, DEFAULT, optional EPROM1.
    /// MDAT: INFO, EPROM, DEFAULT. Order is significant.
    pub segments: Vec<Segment>,
}

impl ParameterFile {
    /// DAT has no address header. Supply the active profile's EPROM start address.
    pub fn decode(extension: &str, bytes: &[u8], dat_address: u16) -> Result<Self, String> {
        let kind = ParameterKind::from_extension(extension)?;
        if bytes.len() > 512 {
            return Err("Parameter file exceeds the original 512-byte file buffer".into());
        }
        if bytes.is_empty() {
            return Err("Parameter file is empty".into());
        }
        let mut segments = Vec::new();
        if kind == ParameterKind::Dat {
            segments.push(Segment {
                address: dat_address,
                values: bytes.iter().map(|&b| u16::from(b)).collect(),
            });
        } else {
            let unit = if kind == ParameterKind::Mdat { 2 } else { 1 };
            let mut cursor = 0;
            while cursor < bytes.len() {
                if segments.len() == 3 {
                    return Err("Parameter file contains more than three segments".into());
                }
                let header = bytes
                    .get(cursor..cursor + unit * 2)
                    .ok_or("Truncated parameter segment header")?;
                let (address, count) = if unit == 2 {
                    (
                        u16::from_le_bytes([header[0], header[1]]),
                        usize::from(u16::from_le_bytes([header[2], header[3]])),
                    )
                } else {
                    (u16::from(header[0]), usize::from(header[1]))
                };
                cursor += unit * 2;
                let payload = bytes
                    .get(cursor..cursor + count * unit)
                    .ok_or("Truncated parameter segment payload")?;
                let values = if unit == 2 {
                    payload
                        .chunks_exact(2)
                        .map(|pair| u16::from_le_bytes([pair[0], pair[1]]))
                        .collect()
                } else {
                    payload.iter().map(|&byte| u16::from(byte)).collect()
                };
                segments.push(Segment { address, values });
                cursor += count * unit;
            }
        }
        let result = Self { kind, segments };
        result.validate()?;
        Ok(result)
    }

    fn validate(&self) -> Result<(), String> {
        let count_ok = match self.kind {
            ParameterKind::Dat => self.segments.len() == 1,
            ParameterKind::Xdat => (2..=3).contains(&self.segments.len()),
            ParameterKind::Mdat => self.segments.len() == 3,
        };
        if !count_ok {
            return Err(format!(
                "Invalid segment count for {}",
                self.kind.extension()
            ));
        }
        for segment in &self.segments {
            let max_address = if self.kind == ParameterKind::Mdat {
                65536usize
            } else {
                256
            };
            let max_count = match self.kind {
                ParameterKind::Dat => 256,
                ParameterKind::Xdat => 255,
                ParameterKind::Mdat => 65535,
            };
            if usize::from(segment.address) >= max_address
                || segment.values.len() > max_count
                || usize::from(segment.address) + segment.values.len() > max_address
            {
                return Err("Parameter segment exceeds its address or length range".into());
            }
            if self.kind != ParameterKind::Mdat && segment.values.iter().any(|&value| value > 255) {
                return Err("Byte-oriented parameter file contains a value above 255".into());
            }
        }
        if self.segments[0].values.is_empty() {
            return Err("The first parameter segment is empty".into());
        }
        Ok(())
    }

    pub fn encode(&self) -> Result<Vec<u8>, String> {
        self.validate()?;
        let mut output = Vec::new();
        for segment in &self.segments {
            match self.kind {
                ParameterKind::Dat => {}
                ParameterKind::Xdat => {
                    output.extend([segment.address as u8, segment.values.len() as u8])
                }
                ParameterKind::Mdat => {
                    output.extend(segment.address.to_le_bytes());
                    output.extend((segment.values.len() as u16).to_le_bytes());
                }
            }
            for &value in &segment.values {
                if self.kind == ParameterKind::Mdat {
                    output.extend(value.to_le_bytes());
                } else {
                    output.push(value as u8);
                }
            }
        }
        if output.len() > 512 {
            return Err("Parameter file exceeds the original 512-byte file buffer".into());
        }
        Ok(output)
    }

    /// Device identity bytes used by the original parameter compatibility check.
    /// DAT does not carry a declared identity. MDAT stores versions as major*100+minor.
    pub fn identity(&self, device_endian: u8) -> Result<Option<[u8; 5]>, String> {
        self.validate()?;
        let values = &self.segments[0].values;
        match self.kind {
            ParameterKind::Dat => Ok(None),
            ParameterKind::Xdat => {
                if values.len() < 5 {
                    return Err("XDAT has no complete identity in its first segment".into());
                }
                Ok(Some([
                    values[0] as u8,
                    values[1] as u8,
                    values[2] as u8,
                    values[3] as u8,
                    values[4] as u8,
                ]))
            }
            ParameterKind::Mdat => {
                if values.len() < 2 || values[0] / 100 > 255 || values[1] / 100 > 255 {
                    return Err("MDAT has no valid identity in its first segment".into());
                }
                Ok(Some([
                    (values[0] / 100) as u8,
                    (values[0] % 100) as u8,
                    device_endian,
                    (values[1] / 100) as u8,
                    (values[1] % 100) as u8,
                ]))
            }
        }
    }
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct OnlineFile {
    pub filename: String,
    pub data: Vec<u8>,
    pub version: Option<String>,
    pub model: Option<String>,
    pub created_date_ms: Option<i64>,
}

fn text_field(
    object: &serde_json::Map<String, Value>,
    field: &str,
) -> Result<Option<String>, String> {
    match object.get(field) {
        None | Some(Value::Null) => Ok(None),
        Some(Value::String(text)) => Ok(Some(text.clone())),
        Some(Value::Number(number)) => Ok(Some(number.to_string())),
        _ => Err(format!(
            "Online response field {field} must be text or a number"
        )),
    }
}

/// Accept both an object and a JSON-encoded string in `data`.
/// Limits apply before decoding and before a caller can save or flash returned bytes.
pub fn parse_online_response(json: &str, max_bytes: usize) -> Result<Option<OnlineFile>, String> {
    let max_json = max_bytes.saturating_mul(3).saturating_add(65536);
    if json.len() > max_json {
        return Err("Online response exceeds the configured size limit".into());
    }
    let outer: Value = serde_json::from_str(json)
        .map_err(|error| format!("Invalid online response JSON: {error}"))?;
    let data = outer
        .get("data")
        .ok_or("Online response has no data field")?;
    let nested;
    let data = match data {
        Value::Null => return Ok(None),
        Value::String(text) if text.trim().is_empty() || text.trim() == "null" => return Ok(None),
        Value::String(text) => {
            nested = serde_json::from_str::<Value>(text)
                .map_err(|error| format!("Invalid data JSON: {error}"))?;
            &nested
        }
        value => value,
    };
    let object = data
        .as_object()
        .ok_or("Online response data must be an object")?;
    let filename = text_field(object, "filename")?.ok_or("Online response has no filename")?;
    if filename.is_empty()
        || filename == "."
        || filename == ".."
        || filename.chars().any(|c| {
            c.is_control() || matches!(c, '/' | '\\' | ':' | '*' | '?' | '"' | '<' | '>' | '|')
        })
        || filename.ends_with(['.', ' '])
    {
        return Err("Online response filename is not a safe basename".into());
    }
    let encoded = object
        .get("wenjian")
        .and_then(Value::as_str)
        .ok_or("Online response has no Base64 wenjian string")?;
    // The original decoder explicitly skips CR and LF between Base64 groups.
    let compact: Vec<u8> = encoded
        .bytes()
        .filter(|byte| *byte != b'\r' && *byte != b'\n')
        .collect();
    let max_encoded = max_bytes.div_ceil(3).saturating_mul(4);
    if compact.len() > max_encoded {
        return Err("Online file exceeds the configured size limit".into());
    }
    let bytes = base64::engine::general_purpose::STANDARD
        .decode(&compact)
        .map_err(|error| format!("Invalid online file Base64: {error}"))?;
    if bytes.len() > max_bytes {
        return Err("Online file exceeds the configured size limit".into());
    }
    let created_date_ms = text_field(object, "createdDate")?
        .map(|text| {
            text.parse::<i64>()
                .map_err(|_| "createdDate is not an integer timestamp in milliseconds".to_string())
        })
        .transpose()?;
    Ok(Some(OnlineFile {
        filename,
        data: bytes,
        version: text_field(object, "banben")?,
        model: text_field(object, "xinghao")?,
        created_date_ms,
    }))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn firmware_extensions_preserve_bytes_and_select_the_transfer_mode() {
        use crate::firmware::FirmwareMode;
        for (extension, mode) in [
            ("bin", FirmwareMode::Bus),
            ("fbin", FirmwareMode::Pwm),
            ("mbin", FirmwareMode::Modbus),
            ("xbin", FirmwareMode::Open),
        ] {
            let image =
                FirmwareImage::decode(extension, &[0, 255, 6, 4], FirmwareMode::Bus).unwrap();
            assert_eq!(image.data, [0, 255, 6, 4]);
            assert_eq!(image.mode, mode);
            assert!(image.binary);
        }
        assert!(FirmwareImage::decode("bin", &[0; 65536], FirmwareMode::Bus).is_err());
        assert!(FirmwareImage::decode("bin", &[], FirmwareMode::Bus).is_err());
    }

    #[test]
    fn hex_is_sorted_rebased_and_ff_padded() {
        let text = b":020010001122BB\r\n:020000000102FB\r\n:00000001FF\r\n";
        let image =
            FirmwareImage::decode("hex", text, crate::firmware::FirmwareMode::Modbus).unwrap();
        assert_eq!(image.data.len(), 18);
        assert_eq!(&image.data[..2], &[1, 2]);
        assert_eq!(&image.data[2..16], &[0xff; 14]);
        assert_eq!(&image.data[16..], &[0x11, 0x22]);
        assert!(!image.binary);
        let image = FirmwareImage::decode(
            "hex",
            b":020010001122BB\n",
            crate::firmware::FirmwareMode::Bus,
        )
        .unwrap();
        assert_eq!(image.base_address, 16);
        assert_eq!(image.data, [0x11, 0x22]);
    }

    #[test]
    fn hex_rejects_corruption_and_original_unsafe_cases() {
        for text in [
            ":020000000102FC",
            ":020000040001F9",
            ":00000001FF",
            ":0200000001FB",
            ":020000000x02FB",
        ] {
            assert!(
                FirmwareImage::decode("hex", text.as_bytes(), crate::firmware::FirmwareMode::Bus)
                    .is_err(),
                "{text}"
            );
        }
    }

    #[test]
    fn xdat_matches_original_save_layout() {
        // EPROM at 0, DEFAULT at 80, optional EPROM1 at 150.
        let bytes = [0, 6, 3, 40, 0, 9, 3, 1, 80, 2, 10, 20, 150, 1, 42];
        let file = ParameterFile::decode(".XDAT", &bytes, 0).unwrap();
        assert_eq!(
            file.segments[1],
            Segment {
                address: 80,
                values: vec![10, 20]
            }
        );
        assert_eq!(file.identity(0).unwrap(), Some([3, 40, 0, 9, 3]));
        assert_eq!(file.encode().unwrap(), bytes);
        for length in 0..bytes.len() {
            if length == 12 {
                continue;
            } // Two complete sections are also valid.
            assert!(
                ParameterFile::decode("xdat", &bytes[..length], 0).is_err(),
                "length={length}"
            );
        }
    }

    #[test]
    fn mdat_is_little_endian_even_for_big_endian_devices() {
        let bytes = [
            0, 0, 2, 0, 0xd1, 7, 0xed, 7, 10, 0, 2, 0, 1, 0, 0xf4, 1, 0x80, 1, 1, 0, 0xff, 0xff,
        ];
        let file = ParameterFile::decode("mdat", &bytes, 0).unwrap();
        assert_eq!(file.segments[0].values, [2001, 2029]);
        assert_eq!(
            file.segments[2],
            Segment {
                address: 384,
                values: vec![65535]
            }
        );
        assert_eq!(file.identity(1).unwrap(), Some([20, 1, 1, 20, 29]));
        assert_eq!(file.encode().unwrap(), bytes);
        for length in 0..bytes.len() {
            assert!(ParameterFile::decode("mdat", &bytes[..length], 0).is_err());
        }
    }

    #[test]
    fn dat_retains_raw_bytes_and_requires_external_address() {
        let file = ParameterFile::decode("dat", &[3, 40, 0, 9, 3, 1], 0).unwrap();
        assert_eq!(file.segments[0].values, [3, 40, 0, 9, 3, 1]);
        assert_eq!(file.encode().unwrap(), [3, 40, 0, 9, 3, 1]);
        assert_eq!(file.identity(0).unwrap(), None);
        assert!(ParameterFile::decode("dat", &[1, 2], 255).is_err());
        assert!(ParameterFile::decode("dat", &[0; 513], 0).is_err());
    }

    #[test]
    fn rejects_parameter_overflow_and_trailing_data() {
        assert!(ParameterFile::decode("xdat", &[255, 2, 1, 2, 0, 0], 0).is_err());
        let file = ParameterFile {
            kind: ParameterKind::Xdat,
            segments: vec![
                Segment {
                    address: 0,
                    values: vec![256],
                },
                Segment {
                    address: 80,
                    values: vec![],
                },
            ],
        };
        assert!(file.encode().is_err());
        assert!(ParameterFile::decode("json", b"{}", 0).is_err());
    }

    #[test]
    fn online_object_and_nested_json_have_identical_content() {
        let data = serde_json::json!({"filename":"servo.xdat", "wenjian":"AAED\r\nUAA=", "banben":"3.40", "xinghao":"9.3", "createdDate":1700000000000i64});
        let direct = serde_json::json!({"data":data}).to_string();
        let nested = serde_json::json!({"data":data.to_string()}).to_string();
        let a = parse_online_response(&direct, 512).unwrap().unwrap();
        let b = parse_online_response(&nested, 512).unwrap().unwrap();
        assert_eq!(a, b);
        assert_eq!(a.data, [0, 1, 3, 80, 0]);
        assert_eq!(a.created_date_ms, Some(1700000000000));
        assert!(parse_online_response(&direct, 4).is_err());
        assert_eq!(
            parse_online_response(r#"{"data":"null"}"#, 512).unwrap(),
            None
        );
    }

    #[test]
    fn online_invalid_content_cannot_become_a_file() {
        for (filename, content) in [
            ("../setup.log", "AA=="),
            ("x.dat", "@@@="),
            ("C:\\x.dat", "AA=="),
            ("x.dat ", "AA=="),
        ] {
            let json =
                serde_json::json!({"data":{"filename":filename,"wenjian":content}}).to_string();
            assert!(parse_online_response(&json, 512).is_err());
        }
    }
}
