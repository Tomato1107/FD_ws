use std::{env, fs, path::PathBuf, process::Command};

fn resource_compiler() -> PathBuf {
    if let Some(path) = env::var_os("RC") {
        return path.into();
    }
    if Command::new("rc.exe").arg("/?").output().is_ok() {
        return PathBuf::from("rc.exe");
    }
    let kits = env::var_os("WindowsSdkDir")
        .map(PathBuf::from)
        .unwrap_or_else(|| {
            PathBuf::from(
                env::var_os("ProgramFiles(x86)").unwrap_or_else(|| "C:/Program Files (x86)".into()),
            )
            .join("Windows Kits/10")
        });
    let mut versions: Vec<_> = fs::read_dir(kits.join("bin"))
        .into_iter()
        .flatten()
        .filter_map(Result::ok)
        .filter(|entry| entry.file_type().is_ok_and(|kind| kind.is_dir()))
        .map(|entry| entry.path())
        .collect();
    versions.sort_by_key(|path| {
        path.file_name()
            .unwrap()
            .to_string_lossy()
            .split('.')
            .filter_map(|part| part.parse::<u32>().ok())
            .collect::<Vec<_>>()
    });
    versions
        .into_iter()
        .rev()
        .map(|version| version.join("x64/rc.exe"))
        .find(|path| path.is_file())
        .expect("Windows SDK rc.exe is required; run build.ps1 or set RC to its full path")
}

fn main() {
    println!("cargo:rerun-if-changed=build.rs");
    println!("cargo:rerun-if-changed=assets/fd.ico");
    println!("cargo:rerun-if-changed=assets/app.manifest");
    println!("cargo:rerun-if-env-changed=RC");
    println!("cargo:rerun-if-env-changed=WindowsSdkDir");
    if env::var("CARGO_CFG_TARGET_OS").as_deref() != Ok("windows") {
        return;
    }
    assert_eq!(
        env::var("CARGO_CFG_TARGET_ENV").as_deref(),
        Ok("msvc"),
        "This native Windows build requires the MSVC target and Windows SDK"
    );
    let root = PathBuf::from(env::var_os("CARGO_MANIFEST_DIR").unwrap());
    let output = PathBuf::from(env::var_os("OUT_DIR").unwrap());
    let resource = output.join("fd.rc");
    let compiled = output.join("fd.res");
    let icon = root
        .join("assets/fd.ico")
        .to_string_lossy()
        .replace('\\', "/");
    let manifest = root
        .join("assets/app.manifest")
        .to_string_lossy()
        .replace('\\', "/");
    assert!(
        !icon.contains('"') && !manifest.contains('"'),
        "Resource paths cannot contain quotes"
    );
    fs::write(
        &resource,
        format!(
            "#pragma code_page(65001)\nLANGUAGE 9, 1\n187 ICON \"{icon}\"\n1 24 \"{manifest}\"\n"
        ),
    )
    .expect("Cannot write generated fd.rc");
    let result = Command::new(resource_compiler())
        .args(["/nologo", "/fo"])
        .arg(&compiled)
        .arg(&resource)
        .output()
        .expect("Cannot start Windows resource compiler");
    assert!(
        result.status.success(),
        "rc.exe failed:\n{}\n{}",
        String::from_utf8_lossy(&result.stdout),
        String::from_utf8_lossy(&result.stderr)
    );
    println!("cargo:rustc-link-arg={}", compiled.display());
}
