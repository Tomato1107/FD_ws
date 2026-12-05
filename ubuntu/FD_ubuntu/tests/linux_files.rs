use fd_ubuntu::{formats, recording::Recording};
use std::{fs, os::unix::fs::symlink};

#[test]
fn user_file_boundaries_reject_links_and_oversized_files_without_changing_targets() {
    let directory = std::env::temp_dir().join(format!("fd-user-files-{}", std::process::id()));
    fs::create_dir(&directory).unwrap();
    let target = directory.join("target.dat");
    fs::write(&target, b"original").unwrap();
    let link = directory.join("link.dat");
    symlink(&target, &link).unwrap();
    assert!(formats::read_file(&target, 7).is_err());
    assert_eq!(formats::read_file(&target, 8).unwrap(), b"original");
    assert!(formats::read_file(&link, 8).is_err());
    assert!(formats::write_file(&link, b"replaced").is_err());
    assert!(Recording::open(&link, true).is_err());
    assert_eq!(fs::read(&target).unwrap(), b"original");
    assert!(formats::read_file(&directory, 1024).is_err());
    formats::write_file(&target, b"saved").unwrap();
    assert_eq!(fs::read(&target).unwrap(), b"saved");
    fs::remove_file(link).unwrap();
    fs::remove_file(target).unwrap();
    fs::remove_dir(directory).unwrap();
}
