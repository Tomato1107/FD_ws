//! Port discovery never opens a device or sends a servo command.
use std::{
    fs,
    os::{
        fd::RawFd,
        unix::fs::{FileTypeExt, MetadataExt},
    },
};

pub const DISCONNECTED: &str = "FD_SERIAL_DISCONNECTED";
pub const MISSING: &str = "FD_SERIAL_MISSING";

pub struct Presence {
    path: String,
    identity: (u64, u64, u64),
    fd: RawFd,
}
impl Presence {
    pub fn capture(path: &str, fd: RawFd) -> Result<Self, String> {
        let metadata = fs::metadata(path).map_err(|e| format!("{MISSING}: {path}: {e}"))?;
        Ok(Self {
            path: path.into(),
            identity: (metadata.dev(), metadata.ino(), metadata.rdev()),
            fd,
        })
    }
    pub fn check(&self) -> Result<(), String> {
        let same =
            fs::metadata(&self.path).is_ok_and(|m| (m.dev(), m.ino(), m.rdev()) == self.identity);
        let mut poll = libc::pollfd {
            fd: self.fd,
            events: 0,
            revents: 0,
        };
        // poll reports HUP/ERR even with no requested events; no bytes are consumed.
        let result = unsafe { libc::poll(&mut poll, 1, 0) };
        if !same
            || result >= 0 && poll.revents & (libc::POLLHUP | libc::POLLERR | libc::POLLNVAL) != 0
        {
            Err(format!("{DISCONNECTED}: {}", self.path))
        } else {
            Ok(())
        }
    }
}

#[derive(Default, Debug, PartialEq, Eq)]
pub struct Inventory {
    pub names: Vec<String>,
    pub usb: Vec<String>,
}

pub fn available() -> Result<Inventory, String> {
    let ports = serialport::available_ports().map_err(|e| e.to_string())?;
    let mut result = Inventory::default();
    for port in ports {
        if !is_device(&port.port_name) {
            continue;
        }
        if matches!(port.port_type, serialport::SerialPortType::UsbPort(_)) {
            result.usb.push(port.port_name.clone());
        }
        result.names.push(port.port_name);
    }
    result.names.sort();
    result.names.dedup();
    result.usb.sort();
    result.usb.dedup();
    result
        .names
        .sort_by_key(|name| (!result.usb.contains(name), name.clone()));
    Ok(result)
}

pub fn is_device(path: &str) -> bool {
    !path.is_empty() && fs::metadata(path).is_ok_and(|m| m.file_type().is_char_device())
}

impl Inventory {
    /// Preserve valid manual paths (including by-id aliases and PTYs). A sole USB
    /// adapter is only preselected; opening always requires the user's click.
    pub fn selection(&self, current: &str, current_exists: bool) -> String {
        if current_exists {
            current.into()
        } else if self.usb.len() == 1 {
            self.usb[0].clone()
        } else {
            String::new()
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn open_handle_detects_hangup_without_reading_or_writing() {
        use std::{ffi::CStr, os::fd::FromRawFd};
        let (mut master, mut slave) = (-1, -1);
        let mut name = [0i8; 128];
        assert_eq!(
            unsafe {
                libc::openpty(
                    &mut master,
                    &mut slave,
                    name.as_mut_ptr(),
                    std::ptr::null(),
                    std::ptr::null(),
                )
            },
            0
        );
        let master = unsafe { fs::File::from_raw_fd(master) };
        let _slave = unsafe { fs::File::from_raw_fd(slave) };
        let path = unsafe { CStr::from_ptr(name.as_ptr()) }.to_str().unwrap();
        let presence = Presence::capture(path, slave).unwrap();
        presence.check().unwrap();
        drop(master);
        assert!(presence.check().unwrap_err().contains(DISCONNECTED));
    }
    #[test]
    fn stale_path_recovers_to_sole_usb_even_with_builtin_uart() {
        let inventory = Inventory {
            names: vec!["/dev/ttyS0".into(), "/dev/ttyACM0".into()],
            usb: vec!["/dev/ttyACM0".into()],
        };
        assert_eq!(inventory.selection("/dev/ttyUSB0", false), "/dev/ttyACM0");
        assert_eq!(inventory.selection("", false), "/dev/ttyACM0");
        assert_eq!(
            inventory.selection("/dev/serial/by-id/custom", true),
            "/dev/serial/by-id/custom"
        );
    }
    #[test]
    fn unplug_and_ambiguous_replug_do_not_pick_an_arbitrary_adapter() {
        assert_eq!(Inventory::default().selection("/dev/ttyUSB0", false), "");
        let inventory = Inventory {
            names: vec!["/dev/ttyUSB1".into(), "/dev/ttyACM0".into()],
            usb: vec!["/dev/ttyUSB1".into(), "/dev/ttyACM0".into()],
        };
        assert_eq!(inventory.selection("/dev/ttyUSB0", false), "");
        assert_eq!(inventory.selection("/dev/ttyUSB1", true), "/dev/ttyUSB1");
        assert_eq!(
            Inventory {
                names: vec!["/dev/ttyS0".into()],
                usb: vec![]
            }
            .selection("/dev/ttyUSB0", false),
            ""
        );
        assert!(!is_device("/dev/fd-nonexistent-serial-test"));
        assert!(!is_device("/etc/hosts"));
    }
}
