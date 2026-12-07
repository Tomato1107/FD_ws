mod app;
mod ui_text;
use fd_ubuntu::{
    communication, config_store, device, firmware, formats, parameters, platform, plot_continuity,
    protocol, recording, serial_ports, worker,
};
use std::path::PathBuf;

#[derive(Default)]
pub struct LaunchOptions {
    pub english: Option<bool>,
    pub offline: bool,
    pub smoke_dir: Option<PathBuf>,
}

fn options(args: impl IntoIterator<Item = String>) -> Result<Option<LaunchOptions>, String> {
    let mut result = LaunchOptions::default();
    let mut args = args.into_iter();
    while let Some(arg) = args.next() {
        match arg.as_str() {
            "--help" | "-h" => {
                println!("FD Ubuntu 0.1.1\nUsage: fd-ubuntu [--offline] [--language zh|en] [--smoke-test NEW_DIRECTORY]\nStarts without network access. Online actions require an explicit click.\n--offline disables online actions. --smoke-test captures all three pages without opening a serial port.");
                return Ok(None);
            }
            "--version" | "-V" => {
                println!(
                    "fd-ubuntu {} (Ubuntu 22.04, x86_64)",
                    env!("CARGO_PKG_VERSION")
                );
                return Ok(None);
            }
            "--offline" => result.offline = true,
            "--language" => {
                result.english = Some(match args.next().as_deref() {
                    Some("en") => true,
                    Some("zh") => false,
                    _ => return Err("--language requires zh or en".into()),
                });
            }
            "--smoke-test" => {
                let path = args.next().ok_or("--smoke-test requires a new directory")?;
                let path = PathBuf::from(path);
                if path.exists() {
                    return Err("Smoke output directory already exists; choose a new path".into());
                }
                result.smoke_dir = Some(path);
                result.offline = true;
            }
            _ => return Err(format!("Unknown argument: {arg}. Use --help.")),
        }
    }
    Ok(Some(result))
}

fn main() -> std::process::ExitCode {
    let options = match options(std::env::args().skip(1)) {
        Ok(Some(options)) => options,
        Ok(None) => return std::process::ExitCode::SUCCESS,
        Err(error) => {
            eprintln!("{error}");
            return std::process::ExitCode::from(2);
        }
    };
    if let Some(path) = &options.smoke_dir {
        if let Err(error) = std::fs::create_dir(path) {
            eprintln!(
                "Cannot create smoke output directory {}: {error}",
                path.display()
            );
            return std::process::ExitCode::FAILURE;
        }
    }
    let icon = image::load_from_memory(include_bytes!("../assets/fd.ico"))
        .ok()
        .map(|image| {
            let image = image.into_rgba8();
            eframe::egui::IconData {
                width: image.width(),
                height: image.height(),
                rgba: image.into_raw(),
            }
        });
    let mut viewport = eframe::egui::ViewportBuilder::default()
        .with_title("FD Ubuntu — FT SCServo Debug 1.9.8.5")
        .with_inner_size([1180.0, 820.0])
        .with_min_inner_size([960.0, 700.0]);
    if let Some(icon) = icon {
        viewport = viewport.with_icon(icon);
    }
    let native = eframe::NativeOptions {
        viewport,
        renderer: eframe::Renderer::Glow,
        ..Default::default()
    };
    let smoke_directory = options.smoke_dir.clone();
    match eframe::run_native(
        "FD Ubuntu",
        native,
        Box::new(move |cc| Ok(Box::new(app::App::new(cc, options)))),
    ) {
        Ok(()) => {
            if let Some(path) = smoke_directory {
                let passed = std::fs::read(path.join("smoke.json"))
                    .ok()
                    .and_then(|bytes| serde_json::from_slice::<serde_json::Value>(&bytes).ok())
                    .is_some_and(|report| report["passed"] == true);
                if !passed {
                    eprintln!(
                        "GUI smoke check did not complete. Inspect {}",
                        path.display()
                    );
                    return std::process::ExitCode::FAILURE;
                }
            }
            std::process::ExitCode::SUCCESS
        }
        Err(error) => {
            eprintln!("Cannot open the FD window: {error}");
            std::process::ExitCode::FAILURE
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn arguments_validate_language_and_reject_unknown_options() {
        assert!(options(["--language".into(), "fr".into()]).is_err());
        assert!(options(["--scan".into()]).is_err());
        let opts = options(["--offline".into(), "--language".into(), "en".into()])
            .unwrap()
            .unwrap();
        assert!(opts.offline);
        assert_eq!(opts.english, Some(true));
    }
}
