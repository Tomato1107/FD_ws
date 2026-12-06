#![cfg_attr(not(debug_assertions), windows_subsystem = "windows")]
mod action_messages;
mod catalog;
mod communication;
mod config_store;
mod device;
mod file_dialog;
mod firmware;
mod formats;
mod native;
mod native_plot;
mod native_progress;
mod parameters;
mod protocol;
mod recording;
mod worker;
mod torque;
mod plot_continuity;
fn main() {
    let args: Vec<String> = std::env::args().collect();
    if let Some(index) = args.iter().position(|arg| arg == "--scan-check") {
        let result = (|| {
            let values = args.get(index + 1..index + 4).ok_or("Expected PORT BAUD REPORT_JSON")?;
            let baud = values[1].parse::<u32>().map_err(|_| "Invalid baud rate")?;
            let english = args.windows(2).any(|pair| pair[0] == "--language" && pair[1] == "en");
            native::scan_check(&values[0], baud, &values[2], english)
        })();
        if result.is_err() { std::process::exit(1); }
        return;
    }
    if let Err(error) = native::run() {
        native::show_startup_error(&error);
    }
}
