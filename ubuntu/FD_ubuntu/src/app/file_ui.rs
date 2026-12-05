//! Keep the window event loop running while the desktop owns a file chooser.
use super::*;
use std::sync::mpsc::{self, Receiver, TryRecvError};

#[derive(Clone, Copy)]
pub(super) enum FilePurpose {
    SaveParameters,
    LoadParameters,
    Firmware,
    Recording,
    Catalog,
}
pub(super) struct PendingFile {
    purpose: FilePurpose,
    result: Receiver<Option<PathBuf>>,
}
impl App {
    pub(super) fn open_file_dialog(
        &mut self,
        purpose: FilePurpose,
        frame: &eframe::Frame,
        ctx: &egui::Context,
    ) {
        if self.pending_file.is_some() {
            return;
        }
        let e = self.settings.english;
        let mut dialog = rfd::FileDialog::new().set_parent(frame);
        dialog = match purpose {
            FilePurpose::SaveParameters => {
                let ext = match self.settings.protocol {
                    Protocol::Modbus => "mdat",
                    Protocol::Pwm => "dat",
                    _ => "xdat",
                };
                dialog
                    .set_title(t(e, "保存参数", "Save parameters"))
                    .add_filter(t(e, "参数文件", "Parameters"), &[ext])
                    .set_file_name(format!("parameters.{ext}"))
            }
            FilePurpose::LoadParameters => dialog
                .set_title(t(e, "载入参数", "Load parameters"))
                .add_filter(t(e, "参数文件", "Parameters"), &["dat", "mdat", "xdat"]),
            FilePurpose::Firmware => dialog
                .set_title(t(e, "打开固件", "Open firmware"))
                .add_filter(
                    t(e, "固件文件", "Firmware"),
                    &["hex", "bin", "fbin", "mbin", "xbin"],
                ),
            FilePurpose::Recording => dialog
                .set_title(t(e, "选择采集文件", "Choose recording file"))
                .add_filter("CSV", &["csv"]),
            FilePurpose::Catalog => {
                dialog.set_title(t(e, "导入离线配置", "Import offline catalogs"))
            }
        };
        let (sender, result) = mpsc::channel();
        self.pending_file = Some(PendingFile { purpose, result });
        let ctx = ctx.clone();
        std::thread::spawn(move || {
            let path = match purpose {
                FilePurpose::SaveParameters | FilePurpose::Recording => dialog.save_file(),
                FilePurpose::Catalog => dialog.pick_folder(),
                _ => dialog.pick_file(),
            };
            let _ = sender.send(path);
            ctx.request_repaint();
        });
    }
    pub(super) fn finish_file_dialog(&mut self) {
        let Some(pending) = &self.pending_file else {
            return;
        };
        let result = match pending.result.try_recv() {
            Ok(path) => path,
            Err(TryRecvError::Empty) => return,
            Err(TryRecvError::Disconnected) => {
                self.pending_file = None;
                self.error = Some(t(
                    self.settings.english,
                    "文件选择窗口未正常结束，请重试。",
                    "The file chooser did not finish. Try again.",
                ));
                return;
            }
        };
        let purpose = self.pending_file.take().unwrap().purpose;
        let Some(path) = result else {
            return;
        };
        match purpose {
            FilePurpose::SaveParameters => {
                if path.exists() {
                    self.confirm = Some(Confirmation::OverwriteExport(path));
                } else {
                    self.send(Command::Export(path));
                }
            }
            FilePurpose::LoadParameters => self.load_parameter_path(path),
            FilePurpose::Firmware => {
                self.clear_firmware();
                match crate::formats::read_file(&path, 1024 * 1024).and_then(|bytes| {
                    FirmwareImage::decode(
                        path.extension().and_then(|s| s.to_str()).unwrap_or(""),
                        &bytes,
                        self.hex_mode,
                    )
                }) {
                    Ok(image) => {
                        self.error = None;
                        self.firmware = Some(image);
                        self.firmware_name = path.display().to_string();
                        self.status = t(
                            self.settings.english,
                            "固件已载入，请核对型号后升级",
                            "Firmware loaded; verify the model before upgrading",
                        );
                    }
                    Err(error) => self.error = Some(error),
                }
            }
            FilePurpose::Recording => self.record_path = path.display().to_string(),
            FilePurpose::Catalog => {
                self.send(Command::ImportCatalog(path));
            }
        }
    }
    fn load_parameter_path(&mut self, path: PathBuf) {
        let start = self
            .selected
            .as_ref()
            .and_then(|d| d.profile.region_span("EPROM"))
            .map(|v| v.0)
            .unwrap_or(0);
        match crate::formats::read_file(&path, 512).and_then(|bytes| {
            ParameterFile::decode(
                path.extension().and_then(|s| s.to_str()).unwrap_or(""),
                &bytes,
                start,
            )
        }) {
            Ok(file) => {
                self.error = None;
                self.confirm = Some(Confirmation::Import(file, path.display().to_string()));
            }
            Err(error) => self.error = Some(error),
        }
    }
}
