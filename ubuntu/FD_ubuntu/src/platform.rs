//! Per-user Linux storage. Files never use the shared temporary catalog paths.
use std::{
    fs::{self, DirBuilder, File, OpenOptions, Permissions},
    io::{Read, Write},
    os::unix::fs::{DirBuilderExt, MetadataExt, OpenOptionsExt, PermissionsExt},
    path::{Component, Path, PathBuf},
    sync::atomic::{AtomicU64, Ordering},
};

const APPLICATION: &str = "fd-ubuntu";
static TEMPORARY_ID: AtomicU64 = AtomicU64::new(0);

fn uid() -> u32 {
    // SAFETY: geteuid has no arguments, memory access, or failure state.
    unsafe { libc::geteuid() }
}

fn absolute(path: &Path) -> Result<(), String> {
    if !path.is_absolute()
        || path
            .components()
            .any(|part| !matches!(part, Component::RootDir | Component::Normal(_)))
    {
        return Err(format!(
            "Storage path must be absolute without '..': {}",
            path.display()
        ));
    }
    Ok(())
}

fn storage_path(
    base: Option<PathBuf>,
    home: Option<PathBuf>,
    fallback: &str,
) -> Result<PathBuf, String> {
    let base = match base.filter(|path| !path.as_os_str().is_empty()) {
        Some(path) => path,
        None => home
            .filter(|path| !path.as_os_str().is_empty())
            .ok_or("HOME is missing; set HOME or an absolute XDG directory")?
            .join(fallback),
    };
    absolute(&base)?;
    Ok(base.join(APPLICATION))
}

fn directory(variable: &str, fallback: &str) -> Result<PathBuf, String> {
    let path = storage_path(
        std::env::var_os(variable).map(PathBuf::from),
        std::env::var_os("HOME").map(PathBuf::from),
        fallback,
    )?;
    private_directory(&path)?;
    Ok(path)
}

pub fn config_directory() -> Result<PathBuf, String> {
    directory("XDG_CONFIG_HOME", ".config")
}

pub fn cache_directory() -> Result<PathBuf, String> {
    directory("XDG_CACHE_HOME", ".cache")
}

fn open_directory(path: &Path) -> Result<File, String> {
    OpenOptions::new()
        .read(true)
        .custom_flags(libc::O_DIRECTORY | libc::O_NOFOLLOW | libc::O_CLOEXEC)
        .open(path)
        .map_err(|error| format!("Cannot open storage directory {}: {error}", path.display()))
}

fn private_directory(path: &Path) -> Result<File, String> {
    absolute(path)?;
    let current_uid = uid();
    let mut current = PathBuf::from("/");
    for part in path.components().skip(1) {
        current.push(part.as_os_str());
        match fs::symlink_metadata(&current) {
            Ok(_) => {}
            Err(error) if error.kind() == std::io::ErrorKind::NotFound => {
                match DirBuilder::new().mode(0o700).create(&current) {
                    Ok(()) => {}
                    Err(error) if error.kind() == std::io::ErrorKind::AlreadyExists => {}
                    Err(error) => {
                        return Err(format!("Cannot create {}: {error}", current.display()))
                    }
                }
            }
            Err(error) => return Err(format!("Cannot inspect {}: {error}", current.display())),
        }
        let file = open_directory(&current)?;
        let metadata = file.metadata().map_err(|error| error.to_string())?;
        let mode = metadata.permissions().mode();
        let sticky_root = metadata.uid() == 0 && mode & 0o1000 != 0;
        if metadata.uid() != 0 && metadata.uid() != current_uid {
            return Err(format!(
                "Storage directory has a different owner: {}",
                current.display()
            ));
        }
        if mode & 0o022 != 0 && !sticky_root {
            return Err(format!(
                "Storage directory is writable by other users: {}",
                current.display()
            ));
        }
    }
    let directory = open_directory(path)?;
    if directory
        .metadata()
        .map_err(|error| error.to_string())?
        .uid()
        != current_uid
    {
        return Err(format!(
            "Private storage must belong to the current user: {}",
            path.display()
        ));
    }
    directory
        .set_permissions(Permissions::from_mode(0o700))
        .map_err(|error| format!("Cannot protect {}: {error}", path.display()))?;
    Ok(directory)
}

fn file_path(path: &Path) -> Result<(), String> {
    absolute(path)?;
    if path.file_name().is_none() {
        return Err("Storage path must name a file".into());
    }
    Ok(())
}

/// Reads a regular file without following a final symlink. Missing files are explicit.
pub fn read_private(path: &Path, maximum: usize) -> Result<Option<Vec<u8>>, String> {
    file_path(path)?;
    private_directory(path.parent().ok_or("Storage directory is missing")?)?;
    let file = match OpenOptions::new()
        .read(true)
        .custom_flags(libc::O_NOFOLLOW | libc::O_NONBLOCK | libc::O_CLOEXEC)
        .open(path)
    {
        Ok(file) => file,
        Err(error) if error.kind() == std::io::ErrorKind::NotFound => return Ok(None),
        Err(error) => return Err(format!("Cannot read {}: {error}", path.display())),
    };
    let metadata = file.metadata().map_err(|error| error.to_string())?;
    if !metadata.is_file() || metadata.uid() != uid() || metadata.len() > maximum as u64 {
        return Err(format!(
            "Storage file has an unsafe type, owner, or size: {}",
            path.display()
        ));
    }
    let mut bytes = Vec::new();
    file.take(maximum.saturating_add(1) as u64)
        .read_to_end(&mut bytes)
        .map_err(|error| format!("Cannot read {}: {error}", path.display()))?;
    if bytes.len() > maximum {
        return Err(format!(
            "Storage file exceeds {maximum} bytes: {}",
            path.display()
        ));
    }
    Ok(Some(bytes))
}

/// Replaces a private regular file through a mode-0600, exclusively created sibling.
pub fn atomic_write(path: &Path, bytes: &[u8]) -> Result<(), String> {
    file_path(path)?;
    let parent = path.parent().ok_or("Storage directory is missing")?;
    let directory = private_directory(parent)?;
    match fs::symlink_metadata(path) {
        Ok(metadata) if !metadata.is_file() || metadata.uid() != uid() => {
            return Err(format!(
                "Refusing to replace an unsafe storage file: {}",
                path.display()
            ));
        }
        Ok(_) => {}
        Err(error) if error.kind() == std::io::ErrorKind::NotFound => {}
        Err(error) => return Err(format!("Cannot inspect {}: {error}", path.display())),
    }
    let (temporary, mut file) = (0..32)
        .find_map(|_| {
            let name = format!(
                ".fd-write-{}-{}.tmp",
                std::process::id(),
                TEMPORARY_ID.fetch_add(1, Ordering::Relaxed)
            );
            let temporary = parent.join(name);
            match OpenOptions::new()
                .write(true)
                .create_new(true)
                .mode(0o600)
                .custom_flags(libc::O_NOFOLLOW | libc::O_CLOEXEC)
                .open(&temporary)
            {
                Ok(file) => Some(Ok((temporary, file))),
                Err(error) if error.kind() == std::io::ErrorKind::AlreadyExists => None,
                Err(error) => Some(Err(error.to_string())),
            }
        })
        .ok_or("Cannot create a unique storage file after 32 attempts")??;
    let result = (|| {
        file.write_all(bytes).map_err(|error| error.to_string())?;
        file.sync_all().map_err(|error| error.to_string())?;
        fs::rename(&temporary, path).map_err(|error| error.to_string())?;
        directory.sync_all().map_err(|error| error.to_string())
    })();
    if result.is_err() {
        let _ = fs::remove_file(temporary);
    }
    result
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::os::unix::fs::symlink;

    struct Folder(PathBuf);
    impl Folder {
        fn new() -> Self {
            let path = std::env::temp_dir().join(format!(
                "fd-private-test-{}-{}",
                std::process::id(),
                TEMPORARY_ID.fetch_add(1, Ordering::Relaxed)
            ));
            DirBuilder::new().mode(0o700).create(&path).unwrap();
            Self(path)
        }
    }
    impl Drop for Folder {
        fn drop(&mut self) {
            let _ = fs::remove_dir_all(&self.0);
        }
    }

    #[test]
    fn xdg_paths_are_absolute_and_do_not_escape_the_application() {
        assert!(storage_path(
            Some("relative/cache".into()),
            Some("/home/test".into()),
            ".cache"
        )
        .is_err());
        assert!(storage_path(Some("/tmp/../escape".into()), None, ".cache").is_err());
        assert!(storage_path(None, Some("relative/home".into()), ".config").is_err());
        assert!(storage_path(None, None, ".config").is_err());
        assert_eq!(
            storage_path(Some("/example/cache".into()), None, ".cache").unwrap(),
            PathBuf::from("/example/cache/fd-ubuntu")
        );
        assert_eq!(
            storage_path(Some(PathBuf::new()), Some("/home/test".into()), ".config").unwrap(),
            PathBuf::from("/home/test/.config/fd-ubuntu")
        );
    }

    #[test]
    fn private_files_are_atomic_bounded_and_mode_0600() {
        let folder = Folder::new();
        let path = folder.0.join("settings.json");
        assert_eq!(read_private(&path, 10).unwrap(), None);
        atomic_write(&path, b"old").unwrap();
        atomic_write(&path, b"new contents").unwrap();
        assert_eq!(
            read_private(&path, 12).unwrap(),
            Some(b"new contents".to_vec())
        );
        assert!(read_private(&path, 3).is_err());
        assert_eq!(
            fs::metadata(&path).unwrap().permissions().mode() & 0o777,
            0o600
        );
        assert_eq!(
            fs::metadata(&folder.0).unwrap().permissions().mode() & 0o777,
            0o700
        );
        assert_eq!(fs::read_dir(&folder.0).unwrap().count(), 1);
    }

    #[test]
    fn symlink_files_and_directories_are_refused_without_changing_the_target() {
        let folder = Folder::new();
        let original = folder.0.join("original");
        fs::write(&original, b"keep").unwrap();
        let linked = folder.0.join("linked");
        symlink(&original, &linked).unwrap();
        assert!(atomic_write(&linked, b"replace").is_err());
        assert!(read_private(&linked, 100).is_err());
        let real_directory = folder.0.join("real");
        DirBuilder::new()
            .mode(0o700)
            .create(&real_directory)
            .unwrap();
        let linked_directory = folder.0.join("directory-link");
        symlink(&real_directory, &linked_directory).unwrap();
        assert!(atomic_write(&linked_directory.join("escape"), b"replace").is_err());
        assert_eq!(fs::read(original).unwrap(), b"keep");
        assert!(!real_directory.join("escape").exists());
    }

    #[test]
    fn directories_writable_by_other_users_are_refused() {
        let folder = Folder::new();
        let shared = folder.0.join("shared");
        fs::create_dir(&shared).unwrap();
        fs::set_permissions(&shared, Permissions::from_mode(0o777)).unwrap();
        assert!(atomic_write(&shared.join("settings"), b"no").is_err());
        assert!(!shared.join("settings").exists());
    }
}
