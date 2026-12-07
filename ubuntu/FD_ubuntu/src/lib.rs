//! Ubuntu-only FD core. Windows implementations live in the separate FD_rust project.
#[cfg(not(target_os = "linux"))]
compile_error!("Build FD_ubuntu on Linux. Windows builds belong to the separate FD_rust project.");

pub mod catalog;
pub mod communication;
pub mod config_store;
pub mod device;
pub mod firmware;
pub mod formats;
pub mod parameters;
pub mod platform;
pub mod plot_continuity;
pub mod protocol;
pub mod recording;
pub mod serial_ports;
pub mod torque;
pub mod worker;
