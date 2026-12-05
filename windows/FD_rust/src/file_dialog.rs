//! Original Vista-style CFileDialog settings: 0x40CD30, 0x40C350, 0x40EF30.
use crate::{firmware::FirmwareMode, protocol::Protocol};
use std::{ffi::OsString, os::windows::ffi::OsStringExt, path::PathBuf};
use windows::{
    core::{Interface, PCWSTR},
    Win32::{
        Foundation::{ERROR_CANCELLED, HWND},
        System::Com::{
            CoCreateInstance, CoInitializeEx, CoTaskMemFree, CoUninitialize, CLSCTX_INPROC_SERVER,
            COINIT_APARTMENTTHREADED, COINIT_DISABLE_OLE1DDE,
        },
        UI::Shell::{
            Common::COMDLG_FILTERSPEC, FileOpenDialog, FileSaveDialog, IFileDialog,
            IFileOpenDialog, IFileSaveDialog, FILEOPENDIALOGOPTIONS, FOS_FORCEFILESYSTEM,
            FOS_NOCHANGEDIR, FOS_OVERWRITEPROMPT, SIGDN_FILESYSPATH,
        },
    },
};

type Owner = windows_sys::Win32::Foundation::HWND;

#[derive(Debug, PartialEq, Eq)]
struct Settings {
    filters: Vec<(&'static str, &'static str)>,
    default_extension: &'static str,
}

fn parameter_settings(protocol: Protocol) -> Settings {
    let filter = match protocol {
        Protocol::ScServo => ("Servo Files (*.xdat)", "*.xdat"),
        Protocol::Pwm => ("Servo Files (*.dat)", "*.dat"),
        Protocol::Modbus => ("Servo Files (*.mdat)", "*.mdat"),
    };
    Settings {
        filters: vec![filter],
        // The original passes xdat even when its active filter is dat or mdat.
        default_extension: "xdat",
    }
}

fn firmware_settings(hex_mode: Option<FirmwareMode>) -> Settings {
    let mut filters = Vec::with_capacity(5);
    match hex_mode {
        Some(FirmwareMode::Bus) => filters.push(("bus device (*.hex)", "*.hex")),
        Some(FirmwareMode::Pwm) => filters.push(("pwm device (*.hex)", "*.hex")),
        Some(FirmwareMode::Modbus) => filters.push(("modbus device (*.hex)", "*.hex")),
        // The original has no shortcut that selects an Open HEX filter.
        None | Some(FirmwareMode::Open) => {}
    }
    filters.extend([
        ("bus device (*.bin)", "*.bin"),
        ("pwm device (*.fbin)", "*.fbin"),
        ("modbus device (*.mbin)", "*.mbin"),
        ("open device (*.xbin)", "*.xbin"),
    ]);
    Settings {
        filters,
        default_extension: "bin",
    }
}

struct Apartment;
impl Apartment {
    fn initialize() -> Result<Self, String> {
        // S_OK and S_FALSE both require exactly one matching CoUninitialize.
        unsafe { CoInitializeEx(None, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE) }
            .ok()
            .map_err(|error| format!("CoInitializeEx(STA): {error}"))?;
        Ok(Self)
    }
}
impl Drop for Apartment {
    fn drop(&mut self) {
        unsafe { CoUninitialize() };
    }
}

fn options(_save: bool) -> FILEOPENDIALOGOPTIONS {
    // All three original constructors pass OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT.
    FOS_FORCEFILESYSTEM | FOS_NOCHANGEDIR | FOS_OVERWRITEPROMPT
}

fn wide(value: &str) -> Vec<u16> {
    value.encode_utf16().chain(Some(0)).collect()
}

unsafe fn create(settings: &Settings, save: bool) -> windows::core::Result<IFileDialog> {
    let dialog = if save {
        let save: IFileSaveDialog = CoCreateInstance(&FileSaveDialog, None, CLSCTX_INPROC_SERVER)?;
        save.cast::<IFileDialog>()?
    } else {
        let open: IFileOpenDialog = CoCreateInstance(&FileOpenDialog, None, CLSCTX_INPROC_SERVER)?;
        open.cast::<IFileDialog>()?
    };
    let strings: Vec<_> = settings
        .filters
        .iter()
        .map(|(name, pattern)| (wide(name), wide(pattern)))
        .collect();
    let filters: Vec<_> = strings
        .iter()
        .map(|(name, pattern)| COMDLG_FILTERSPEC {
            pszName: PCWSTR(name.as_ptr()),
            pszSpec: PCWSTR(pattern.as_ptr()),
        })
        .collect();
    dialog.SetOptions(options(save))?;
    dialog.SetFileTypes(&filters)?;
    dialog.SetFileTypeIndex(1)?;
    let extension = wide(settings.default_extension);
    dialog.SetDefaultExtension(PCWSTR(extension.as_ptr()))?;
    // Leave title, initial filename, and initial folder to Windows, as in FD.exe.
    Ok(dialog)
}

fn show_result(result: windows::core::Result<()>) -> Result<bool, String> {
    match result {
        Ok(()) => Ok(true),
        Err(error) if error.code() == ERROR_CANCELLED.to_hresult() => Ok(false),
        Err(error) => Err(format!("IFileDialog::Show: {error}")),
    }
}

fn choose(owner: Owner, settings: Settings, save: bool) -> Result<Option<PathBuf>, String> {
    let previous_directory = std::env::current_dir().map_err(|error| error.to_string())?;
    let result = (|| {
        let _apartment = Apartment::initialize()?;
        let dialog = unsafe { create(&settings, save) }
            .map_err(|error| format!("Configure file dialog: {error}"))?;
        if !show_result(unsafe { dialog.Show(HWND(owner)) })? {
            return Ok(None);
        }
        let path = unsafe {
            let item = dialog
                .GetResult()
                .map_err(|error| format!("Get file selection: {error}"))?;
            let name = item
                .GetDisplayName(SIGDN_FILESYSPATH)
                .map_err(|error| format!("Get selected filesystem path: {error}"))?;
            let path = PathBuf::from(OsString::from_wide(name.as_wide()));
            CoTaskMemFree(Some(name.0.cast()));
            path
        };
        Ok(Some(path))
    })();
    // NOCHANGEDIR also prevents directory changes while the modal dialog is open.
    match std::env::set_current_dir(&previous_directory) {
        Ok(()) => result,
        Err(error) => Err(match result {
            Err(original) => format!("{original}; restore working directory: {error}"),
            _ => format!("Restore working directory: {error}"),
        }),
    }
}

/// Pass the parameter page HWND, not the main dialog.
pub fn parameter(owner: Owner, save: bool, protocol: Protocol) -> Result<Option<PathBuf>, String> {
    choose(owner, parameter_settings(protocol), save)
}

/// Pass the upgrade page HWND; B/R/M select the corresponding optional HEX mode.
pub fn firmware(owner: Owner, hex_mode: Option<FirmwareMode>) -> Result<Option<PathBuf>, String> {
    choose(owner, firmware_settings(hex_mode), false)
}

#[cfg(test)]
mod tests {
    use super::*;
    use windows::Win32::Foundation::{E_FAIL, RPC_E_CHANGED_MODE};
    use windows::Win32::System::Com::{CoGetApartmentType, APTTYPE_MTA, COINIT_MULTITHREADED};

    #[test]
    fn original_parameter_filters_keep_fixed_xdat_default() {
        for (protocol, name, pattern) in [
            (Protocol::ScServo, "Servo Files (*.xdat)", "*.xdat"),
            (Protocol::Pwm, "Servo Files (*.dat)", "*.dat"),
            (Protocol::Modbus, "Servo Files (*.mdat)", "*.mdat"),
        ] {
            let settings = parameter_settings(protocol);
            assert_eq!(settings.filters, [(name, pattern)]);
            assert_eq!(settings.default_extension, "xdat");
        }
    }

    #[test]
    fn original_firmware_filters_keep_order_and_fixed_bin_default() {
        let normal = firmware_settings(None);
        assert_eq!(
            normal.filters,
            [
                ("bus device (*.bin)", "*.bin"),
                ("pwm device (*.fbin)", "*.fbin"),
                ("modbus device (*.mbin)", "*.mbin"),
                ("open device (*.xbin)", "*.xbin"),
            ]
        );
        assert_eq!(firmware_settings(Some(FirmwareMode::Open)), normal);
        for (mode, label) in [
            (FirmwareMode::Bus, "bus device (*.hex)"),
            (FirmwareMode::Pwm, "pwm device (*.hex)"),
            (FirmwareMode::Modbus, "modbus device (*.hex)"),
        ] {
            let settings = firmware_settings(Some(mode));
            assert_eq!(settings.filters[0], (label, "*.hex"));
            assert_eq!(settings.filters[1..], normal.filters);
            assert_eq!(settings.default_extension, "bin");
        }
    }

    #[test]
    fn cancellation_is_distinct_from_com_failure() {
        assert_eq!(show_result(Ok(())), Ok(true));
        assert_eq!(
            show_result(Err(ERROR_CANCELLED.to_hresult().into())),
            Ok(false)
        );
        assert!(show_result(Err(E_FAIL.into())).is_err());
    }

    #[test]
    fn real_com_dialogs_accept_original_settings_without_showing() {
        std::thread::spawn(|| unsafe {
            let _apartment = Apartment::initialize().unwrap();
            let _nested = Apartment::initialize().unwrap();
            for protocol in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
                for save in [false, true] {
                    let dialog = create(&parameter_settings(protocol), save).unwrap();
                    assert_eq!(dialog.GetOptions().unwrap().0, 0x4a);
                    assert_eq!(dialog.GetFileTypeIndex().unwrap(), 1);
                }
            }
            for mode in [
                None,
                Some(FirmwareMode::Bus),
                Some(FirmwareMode::Pwm),
                Some(FirmwareMode::Modbus),
            ] {
                let dialog = create(&firmware_settings(mode), false).unwrap();
                assert_eq!(dialog.GetOptions().unwrap().0, 0x4a);
                assert_eq!(dialog.GetFileTypeIndex().unwrap(), 1);
            }
        })
        .join()
        .unwrap();
    }

    #[test]
    fn incompatible_apartment_returns_error_without_uninitializing_caller() {
        std::thread::spawn(|| unsafe {
            CoInitializeEx(None, COINIT_MULTITHREADED).ok().unwrap();
            let result = Apartment::initialize();
            assert!(result.is_err());
            assert!(result
                .err()
                .unwrap()
                .contains(&format!("{:08X}", RPC_E_CHANGED_MODE.0 as u32)));
            let mut apartment = Default::default();
            let mut qualifier = Default::default();
            CoGetApartmentType(&mut apartment, &mut qualifier).unwrap();
            assert_eq!(apartment, APTTYPE_MTA);
            CoUninitialize();
        })
        .join()
        .unwrap();
    }
}
