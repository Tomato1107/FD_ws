use crate::{catalog::Catalog, firmware, formats, protocol::Protocol};
use serde::{Deserialize, Serialize};
use serde_json::{Map, Value};
use std::path::{Path, PathBuf};
#[derive(Clone, Copy, Debug, PartialEq, Eq, Serialize, Deserialize)]
pub enum Source {
    Cached,
    Local,
}
#[derive(Clone)]
pub struct Catalogs {
    pub sc: Catalog,
    pub pwm: Catalog,
    pub modbus: Catalog,
}
impl Catalogs {
    pub fn get(&self, p: Protocol) -> &Catalog {
        match p {
            Protocol::ScServo => &self.sc,
            Protocol::Pwm => &self.pwm,
            Protocol::Modbus => &self.modbus,
        }
    }
}
pub fn directory() -> Result<PathBuf, String> {
    crate::platform::cache_directory()
}
fn dates_path() -> Result<PathBuf, String> {
    Ok(crate::platform::config_directory()?.join("catalog-dates.json"))
}
fn read_date(name: &str) -> Option<String> {
    let path = dates_path().ok()?;
    read_date_at(&path, name).ok().flatten()
}
fn write_date(name: &str, date: &str) -> Result<(), String> {
    write_date_at(&dates_path()?, name, date)
}
fn read_date_at(path: &Path, name: &str) -> Result<Option<String>, String> {
    let Some(bytes) = crate::platform::read_private(path, 65536)? else {
        return Ok(None);
    };
    let dates: std::collections::BTreeMap<String, String> = serde_json::from_slice(&bytes)
        .map_err(|error| format!("Invalid catalog dates: {error}"))?;
    Ok(dates.get(name).cloned())
}
fn write_date_at(path: &Path, name: &str, date: &str) -> Result<(), String> {
    let mut dates: std::collections::BTreeMap<String, String> =
        match crate::platform::read_private(path, 65536)? {
            Some(bytes) => serde_json::from_slice(&bytes)
                .map_err(|error| format!("Invalid catalog dates: {error}"))?,
            None => std::collections::BTreeMap::new(),
        };
    dates.insert(name.to_string(), date.to_string());
    let bytes = serde_json::to_vec(&dates).map_err(|error| error.to_string())?;
    if bytes.len() > 65536 {
        return Err("Catalog dates exceed 65536 bytes".into());
    }
    crate::platform::atomic_write(path, &bytes)
}
fn local_bytes(path: &Path) -> Result<Vec<u8>, String> {
    use std::io::Read;
    use std::os::unix::fs::OpenOptionsExt;
    let file = std::fs::OpenOptions::new()
        .read(true)
        .custom_flags(libc::O_NOFOLLOW | libc::O_NONBLOCK | libc::O_CLOEXEC)
        .open(path)
        .map_err(|error| format!("{}: {error}", path.display()))?;
    let metadata = file.metadata().map_err(|error| error.to_string())?;
    if !metadata.is_file() || metadata.len() > 1024 * 1024 {
        return Err(format!(
            "Catalog must be a regular file of at most 1 MiB: {}",
            path.display()
        ));
    }
    let mut bytes = Vec::new();
    file.take(1024 * 1024 + 1)
        .read_to_end(&mut bytes)
        .map_err(|error| error.to_string())?;
    if bytes.len() > 1024 * 1024 {
        return Err("Configuration exceeds 1 MiB".into());
    }
    Ok(bytes)
}
pub fn filename(p: Protocol, english: bool) -> String {
    format!(
        "{}{}.log",
        match p {
            Protocol::ScServo => "setup",
            Protocol::Pwm => "setup_pwm",
            Protocol::Modbus => "setup_modbus",
        },
        if english { "_en" } else { "" }
    )
}
pub fn load(p: Protocol, english: bool, source: Source) -> Result<Catalog, String> {
    let base = load_raw(p, false, source)?;
    if !english {
        return Ok(base);
    }
    // A missing translation must not hide devices or change write permissions.
    let labels = load_raw(p, true, source)?;
    base.translated(&labels)
}
fn load_raw(p: Protocol, english: bool, source: Source) -> Result<Catalog, String> {
    let name = filename(p, english);
    let (path, bytes) = match source {
        Source::Cached => {
            let path = directory()?.join(name);
            let Some(bytes) = crate::platform::read_private(&path, 1024 * 1024)? else {
                return Catalog::desktop(p, english);
            };
            (path, bytes)
        }
        Source::Local => {
            let mut path = std::env::current_dir()
                .map_err(|error| error.to_string())?
                .join(name);
            if !path.try_exists().map_err(|error| error.to_string())? {
                if english {
                    return Catalog::embedded(p, true);
                }
                path.set_file_name(filename(p, true));
            }
            let bytes = local_bytes(&path)?;
            (path, bytes)
        }
    };
    Catalog::parse_gbk(&bytes).map_err(|error| format!("{}: {error}", path.display()))
}
pub fn all(english: bool, source: Source) -> Result<Catalogs, String> {
    Ok(Catalogs {
        sc: load(Protocol::ScServo, english, source)?,
        pwm: load(Protocol::Pwm, english, source)?,
        modbus: load(Protocol::Modbus, english, source)?,
    })
}
fn store(path: &Path, bytes: &[u8]) -> Result<(), String> {
    Catalog::parse_gbk(bytes)?;
    if let Some(previous) = crate::platform::read_private(path, 1024 * 1024)? {
        crate::platform::atomic_write(&path.with_extension("previous"), &previous)?;
    }
    crate::platform::atomic_write(path, bytes)
}
pub fn import(folder: &Path, _english: bool) -> Result<String, String> {
    import_into(folder, &directory()?)
}
fn import_into(folder: &Path, cache: &Path) -> Result<String, String> {
    // Validate every file before replacing any cache. Imports carry schema in both languages.
    let mut files = vec![];
    for p in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
        let canonical = filename(p, false);
        let translation = filename(p, true);
        let mut path = folder.join(&canonical);
        if !path.try_exists().map_err(|e| e.to_string())? {
            path = folder.join(&translation);
        }
        let bytes = local_bytes(&path)?;
        Catalog::parse_gbk(&bytes)?;
        files.push((canonical, bytes));
        let path = folder.join(&translation);
        if path.try_exists().map_err(|e| e.to_string())? {
            let bytes = local_bytes(&path)?;
            Catalog::parse_gbk(&bytes)?;
            files.push((translation, bytes));
        }
    }
    for (name, bytes) in files {
        store(&cache.join(name), &bytes)?;
    }
    Ok("三个协议的离线配置已导入 / Imported all three offline catalogs".into())
}
fn metadata(response: &[u8]) -> Result<Option<Map<String, Value>>, String> {
    if response.len() > 51200 * 3 + 65536 {
        return Err("Online response exceeds the configured size limit".into());
    }
    let mut outer: Value = serde_json::from_slice(response).map_err(|e| e.to_string())?;
    let data = outer
        .get_mut("data")
        .ok_or("Online response has no data field")?
        .take();
    let data = match data {
        Value::Null => return Ok(None),
        Value::String(text) if text.trim().is_empty() || text.trim() == "null" => return Ok(None),
        Value::String(text) => serde_json::from_str(&text).map_err(|e| e.to_string())?,
        data => data,
    };
    match data {
        Value::Object(object) => Ok(Some(object)),
        _ => Err("Online response data must be an object".into()),
    }
}
fn date(data: &Map<String, Value>) -> Result<String, String> {
    match data.get("createdDate") {
        None | Some(Value::Null) => Ok(String::new()),
        Some(Value::String(text)) if !text.contains('\0') => Ok(text.clone()),
        Some(Value::Number(number)) => Ok(number.to_string()),
        _ => Err("Configuration date must be text or a number without NUL".into()),
    }
}
pub fn update(english: bool, report: impl FnMut(String)) -> Result<String, String> {
    update_with(
        english,
        &directory()?,
        firmware::fetch_online,
        read_date,
        write_date,
        report,
    )
}
fn update_with(
    english: bool,
    folder: &Path,
    mut fetch: impl FnMut(&str) -> Result<Vec<u8>, String>,
    mut read_date: impl FnMut(&str) -> Option<String>,
    mut write_date: impl FnMut(&str, &str) -> Result<(), String>,
    mut report: impl FnMut(String),
) -> Result<String, String> {
    let mut successes = 0;
    let mut failures = vec![];
    let languages = if english {
        vec![false, true]
    } else {
        vec![false]
    };
    let total = languages.len() * 3;
    for (p, language) in languages.into_iter().flat_map(|language| {
        [Protocol::Modbus, Protocol::Pwm, Protocol::ScServo].map(|p| (p, language))
    }) {
        let name = filename(p, language);
        let result: Result<String, String> = (|| {
            let response = fetch(&name)?;
            if response.is_empty() {
                return Err("Empty online response".into());
            }
            if crate::platform::read_private(&folder.join(&name), 1024 * 1024)?.is_some() {
                let Some(data) = metadata(&response)? else {
                    return Ok("缓存保留 / Cache retained".into());
                };
                if read_date(&name).as_deref() == Some(date(&data)?.as_str()) {
                    return Ok("缓存日期一致 / Cache date matches".into());
                }
            }
            let mut data =
                metadata(&fetch(&name)?)?.ok_or("服务器未返回配置 / No server catalog")?;
            let date = date(&data)?;
            // Cache dates use exact server text; firmware timestamps use integers.
            data.remove("createdDate");
            let file = formats::parse_online_response(
                &serde_json::json!({"data": data}).to_string(),
                51200,
            )?
            .ok_or("No server catalog")?;
            store(&folder.join(&file.filename), &file.data)?;
            let mut message = "已更新 / Updated".to_string();
            if let Err(error) = write_date(&name, &date) {
                message.push_str(&format!("; 日期未保存 / Date not saved: {error}"));
            }
            Ok(message)
        })();
        match result {
            Ok(s) => {
                successes += 1;
                report(format!("{name}: {s}"));
            }
            Err(e) => {
                report(format!("{name}: {e}"));
                failures.push(format!("{name}: {e}"));
            }
        }
    }
    let summary = format!(
        "{successes}/{total} 配置更新检查完成 / Catalog checks complete{}",
        if failures.is_empty() {
            String::new()
        } else {
            format!("; {}", failures.join("; "))
        }
    );
    if successes > 0 {
        Ok(summary)
    } else {
        Err(summary)
    }
}
#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn names_match_six_original_files() {
        assert_eq!(filename(Protocol::ScServo, false), "setup.log");
        assert_eq!(filename(Protocol::Pwm, true), "setup_pwm_en.log");
        assert_eq!(filename(Protocol::Modbus, true), "setup_modbus_en.log");
    }
    struct TestFolder(PathBuf);
    impl TestFolder {
        fn new() -> Self {
            use std::os::unix::fs::DirBuilderExt;
            let folder = std::env::temp_dir().join(format!(
                "fd-cache-test-{}-{}",
                std::process::id(),
                std::time::SystemTime::now()
                    .duration_since(std::time::UNIX_EPOCH)
                    .unwrap()
                    .as_nanos()
            ));
            std::fs::DirBuilder::new()
                .mode(0o700)
                .create(&folder)
                .unwrap();
            Self(folder)
        }
    }
    impl Drop for TestFolder {
        fn drop(&mut self) {
            let _ = std::fs::remove_dir_all(&self.0);
        }
    }
    fn catalog() -> &'static [u8] {
        include_bytes!("../assets/setup.log")
    }
    fn envelope(name: &str, date: &str, bytes: &[u8]) -> Vec<u8> {
        use base64::Engine;
        serde_json::to_vec(
            &serde_json::json!({"data":{"filename":name,"createdDate":date,
            "wenjian":base64::engine::general_purpose::STANDARD.encode(bytes)}}),
        )
        .unwrap()
    }
    #[test]
    fn requests_twice_uses_returned_name_preserves_date_text_and_partial_success() {
        let folder = TestFolder::new();
        let mut calls = vec![];
        let mut dates = vec![];
        let result = update_with(
            false,
            &folder.0,
            |name| {
                calls.push(name.to_string());
                match calls.len() {
                    1 => Ok(b"ignored when file missing".to_vec()),
                    2 => Ok(envelope("renamed.log", "000123", catalog())),
                    _ => Err("offline".into()),
                }
            },
            |_| None,
            |name, date| {
                dates.push((name.to_string(), date.to_string()));
                Ok(())
            },
            |_| {},
        )
        .unwrap();
        assert!(result.starts_with("1/3"));
        assert_eq!(
            calls,
            [
                "setup_modbus.log",
                "setup_modbus.log",
                "setup_pwm.log",
                "setup.log"
            ]
        );
        assert_eq!(dates, [("setup_modbus.log".into(), "000123".into())]);
        assert_eq!(
            std::fs::read(folder.0.join("renamed.log")).unwrap(),
            catalog()
        );
        assert!(!folder.0.join("setup_modbus.log").exists());
    }
    #[test]
    fn matching_date_accepts_metadata_without_file_and_needs_one_get() {
        let folder = TestFolder::new();
        std::fs::write(folder.0.join("setup_modbus.log"), catalog()).unwrap();
        let mut calls = 0;
        let result = update_with(
            false,
            &folder.0,
            |_| {
                calls += 1;
                if calls == 1 {
                    Ok(br#"{"data":"{\"createdDate\":\"000123\"}"}"#.to_vec())
                } else {
                    Err("offline".into())
                }
            },
            |_| Some("000123".into()),
            |_, _| panic!("date write"),
            |_| {},
        )
        .unwrap();
        assert!(result.starts_with("1/3"));
        assert_eq!(calls, 3);
    }
    #[test]
    fn null_retains_cache_and_retries_missing_file() {
        let folder = TestFolder::new();
        std::fs::write(folder.0.join("setup_modbus.log"), catalog()).unwrap();
        let mut calls = vec![];
        let result = update_with(
            false,
            &folder.0,
            |name| {
                calls.push(name.to_string());
                Ok(br#"{"data":null}"#.to_vec())
            },
            |_| panic!("date read"),
            |_, _| panic!("date write"),
            |_| {},
        )
        .unwrap();
        assert!(result.starts_with("1/3"));
        assert_eq!(
            calls,
            [
                "setup_modbus.log",
                "setup_pwm.log",
                "setup_pwm.log",
                "setup.log",
                "setup.log"
            ]
        );
    }
    #[test]
    fn empty_response_does_not_retry_and_all_failures_are_error() {
        let folder = TestFolder::new();
        let mut calls = 0;
        let result = update_with(
            false,
            &folder.0,
            |_| {
                calls += 1;
                Ok(vec![])
            },
            |_| panic!("date read"),
            |_, _| panic!("date write"),
            |_| {},
        );
        assert!(result.unwrap_err().starts_with("0/3"));
        assert_eq!(calls, 3);
    }
    #[test]
    fn failed_date_write_does_not_fail_stored_catalog() {
        let folder = TestFolder::new();
        let path = folder.0.join("setup_modbus.log");
        std::fs::write(&path, catalog()).unwrap();
        let mut calls = 0;
        let mut logs = vec![];
        let result = update_with(
            false,
            &folder.0,
            |_| {
                calls += 1;
                match calls {
                    1 => Ok(br#"{"data":{"createdDate":"new"}}"#.to_vec()),
                    2 => Ok(envelope("setup_modbus.log", "new", catalog())),
                    _ => Err("offline".into()),
                }
            },
            |_| Some("old".into()),
            |_, _| Err("date storage denied".into()),
            |line| logs.push(line),
        )
        .unwrap();
        assert!(result.starts_with("1/3"));
        assert_eq!(
            std::fs::read(path.with_extension("previous")).unwrap(),
            catalog()
        );
        assert!(logs.iter().any(|line| line.contains("Date not saved")));
    }
    #[test]
    fn invalid_payload_and_path_cannot_replace_existing_cache_or_date() {
        let folder = TestFolder::new();
        let path = folder.0.join("setup_modbus.log");
        std::fs::write(&path, catalog()).unwrap();
        for response in [
            envelope("setup_modbus.log", "new", b"invalid"),
            envelope("../escape.log", "new", catalog()),
        ] {
            let mut calls = 0;
            let result = update_with(
                false,
                &folder.0,
                |_| {
                    calls += 1;
                    match calls {
                        1 => Ok(br#"{"data":{"createdDate":"new"}}"#.to_vec()),
                        2 => Ok(response.clone()),
                        _ => Err("offline".into()),
                    }
                },
                |_| None,
                |_, _| panic!("date write"),
                |_| {},
            );
            assert!(result.is_err());
            assert_eq!(std::fs::read(&path).unwrap(), catalog());
        }
    }
    #[test]
    fn linux_dates_persist_exact_text_without_losing_other_catalogs() {
        let folder = TestFolder::new();
        let path = folder.0.join("catalog-dates.json");
        assert_eq!(read_date_at(&path, "setup.log").unwrap(), None);
        write_date_at(&path, "setup.log", "000123").unwrap();
        write_date_at(&path, "setup_pwm.log", "2026-12-05T00:00:00Z").unwrap();
        assert_eq!(
            read_date_at(&path, "setup.log").unwrap().as_deref(),
            Some("000123")
        );
        assert_eq!(
            read_date_at(&path, "setup_pwm.log").unwrap().as_deref(),
            Some("2026-12-05T00:00:00Z")
        );
        let old = std::fs::read(&path).unwrap();
        assert!(write_date_at(&path, "setup.log", &"x".repeat(65536)).is_err());
        assert_eq!(std::fs::read(path).unwrap(), old);
    }
    #[test]
    fn linux_catalog_io_refuses_symlinks_and_preserves_their_targets() {
        use std::os::unix::fs::symlink;
        let folder = TestFolder::new();
        let target = folder.0.join("target.log");
        std::fs::write(&target, catalog()).unwrap();
        let linked = folder.0.join("linked.log");
        symlink(&target, &linked).unwrap();
        assert!(store(&linked, catalog()).is_err());
        assert!(local_bytes(&linked).is_err());
        assert_eq!(std::fs::read(&target).unwrap(), catalog());
        let path = folder.0.join("setup.log");
        std::fs::write(&path, catalog()).unwrap();
        symlink(&target, path.with_extension("previous")).unwrap();
        assert!(store(&path, catalog()).is_err());
        assert_eq!(std::fs::read(path).unwrap(), catalog());
        assert_eq!(std::fs::read(target).unwrap(), catalog());
    }
    #[test]
    fn english_import_updates_canonical_schema_and_validates_before_replacement() {
        let source = TestFolder::new();
        let cache = TestFolder::new();
        for p in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
            std::fs::write(source.0.join(filename(p, true)), catalog()).unwrap();
        }
        import_into(&source.0, &cache.0).unwrap();
        for p in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
            assert_eq!(
                std::fs::read(cache.0.join(filename(p, false))).unwrap(),
                catalog()
            );
        }
        std::fs::write(source.0.join("setup_pwm_en.log"), b"invalid").unwrap();
        assert!(import_into(&source.0, &cache.0).is_err());
        assert!(!cache.0.join("setup.previous").exists());
        assert_eq!(std::fs::read(cache.0.join("setup.log")).unwrap(), catalog());
    }
    #[test]
    fn english_online_updates_schema_and_labels() {
        let folder = TestFolder::new();
        let mut calls = Vec::new();
        let result = update_with(
            true,
            &folder.0,
            |name| {
                calls.push(name.to_string());
                Ok(envelope(name, "new", catalog()))
            },
            |_| None,
            |_, _| Ok(()),
            |_| {},
        )
        .unwrap();
        assert!(result.starts_with("6/6"));
        assert_eq!(calls.len(), 12);
        for p in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
            for language in [false, true] {
                assert!(folder.0.join(filename(p, language)).exists());
            }
        }
    }
}
