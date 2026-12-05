//! Exact original action MessageBox strings from retained PE/REA evidence.
use crate::{catalog::Register, worker::Command};

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Action {
    Write,
    Import,
    Restore,
    Calibrate,
    Backup,
    Upgrade,
}

#[derive(Debug, PartialEq, Eq)]
pub struct Message {
    pub title: &'static str,
    pub body: String,
    pub flags: u32,
}

impl Action {
    pub fn from_command(command: &Command) -> Option<Self> {
        match command {
            Command::Write(..) => Some(Self::Write),
            Command::Import(_) => Some(Self::Import),
            Command::Restore => Some(Self::Restore),
            Command::Calibrate => Some(Self::Calibrate),
            Command::Backup => Some(Self::Backup),
            Command::Upload(_) => Some(Self::Upgrade),
            _ => None,
        }
    }

    pub fn page(self) -> usize {
        if self == Self::Upgrade {
            2
        } else {
            1
        }
    }

    pub fn completion(self, english: bool, result: &Result<String, String>) -> Option<Message> {
        if self == Self::Upgrade && result.is_ok() {
            return None;
        }
        let duplicate = self == Self::Write
            && result.as_ref().err().is_some_and(|error| {
                error == "FD_DUPLICATE_ID" || error.starts_with("FD_DUPLICATE_ID:")
            });
        let mismatch = if self == Self::Import {
            result
                .as_ref()
                .err()
                .and_then(|error| error.strip_prefix("FD_PARAMETER_MISMATCH:"))
                .map(str::trim)
        } else {
            None
        };
        let success = result.is_ok();
        let (title, body) = if duplicate {
            if english {
                (
                    "Parameter save",
                    "The current ID servo already exists in the bus",
                )
            } else {
                ("参数保存", "总线已经存在当前ID舵机")
            }
        } else if mismatch.is_some() {
            if english {
                (
                    "Parameter loading",
                    "The parameter does not fit this servo. Please replace the parameter file",
                )
            } else {
                ("参数载入", "参数不适配当前舵机请更换参数文件")
            }
        } else {
            match (self, english, success) {
                (Self::Write, false, true) => ("参数保存", "参数保存成功"),
                (Self::Write, false, false) => ("参数保存", "参数保存失败"),
                (Self::Write, true, true) => ("Parameter saving", "Parameters saved successfully"),
                (Self::Write, true, false) => ("Parameter saving", "Parameter save failed"),
                (Self::Import, false, true) => ("参数载入", "参数载入成功"),
                (Self::Import, false, false) => ("参数载入", "参数载入失败"),
                (Self::Import, true, true) => {
                    ("Parameter loading", "Parameters loaded successfully")
                }
                (Self::Import, true, false) => ("Parameter loading", "Parameter loading failed"),
                (Self::Restore, false, true) => ("参数恢复", "参数恢复成功"),
                (Self::Restore, false, false) => ("参数恢复", "参数恢复失败"),
                (Self::Restore, true, true) => {
                    ("Parameter recovery", "Parameters recovered successfully")
                }
                (Self::Restore, true, false) => ("Parameter recovery", "Parameter recovery failed"),
                (Self::Calibrate, false, true) => ("中位校准", "中位校准成功"),
                (Self::Calibrate, false, false) => ("中位校准", "中位校准失败"),
                (Self::Calibrate, true, true) => {
                    ("Median calibration", "Median calibration successfully")
                }
                (Self::Calibrate, true, false) => {
                    ("Median calibration", "Median calibration failed")
                }
                (Self::Backup, false, true) => ("参数备份", "参数备份成功"),
                (Self::Backup, false, false) => ("参数备份", "参数备份失败"),
                (Self::Backup, true, true) => ("Parameter backup", "Parameter backup successful"),
                (Self::Backup, true, false) => ("Parameter backup", "Parameter backup failed"),
                (Self::Upgrade, false, false) => ("固件升级", "固件升级失败"),
                (Self::Upgrade, true, false) => ("Firmware upgrade", "Firmware upgrade failed"),
                (Self::Upgrade, _, true) => unreachable!(),
            }
        };
        let mut body = body.to_owned();
        // Preserve partial-write/connection diagnostics in the same result dialog.
        if let Err(error) = result {
            let detail = mismatch.unwrap_or(error);
            if !duplicate && !detail.is_empty() {
                body.push_str("\r\n\r\n");
                body.push_str(detail);
            }
        }
        Some(Message {
            title,
            body,
            flags: if success { 0x30 } else { 0x10 },
        })
    }
}

pub fn range_error(register: &Register, value: i32, english: bool) -> Option<Message> {
    let (limit, below) = if let Some(minimum) = register
        .min
        .filter(|minimum| *minimum != -1 && value < *minimum)
    {
        (minimum, true)
    } else if let Some(maximum) = register
        .max
        .filter(|maximum| *maximum != -1 && value > *maximum)
    {
        (maximum, false)
    } else {
        return None;
    };
    let body = match (english, below) {
        (false, true) => format!("{}不能少于{limit}", register.name),
        (false, false) => format!("{}不能大于{limit}", register.name),
        (true, true) => format!("{} Cannot less than {limit}", register.name),
        (true, false) => format!("{} Cannot be greater than {limit}", register.name),
    };
    Some(Message {
        title: if english {
            "Parameter error"
        } else {
            "参数错误"
        },
        body,
        flags: 0x10,
    })
}

#[cfg(test)]
mod tests {
    use super::*;

    fn evidence() -> serde_json::Value {
        serde_json::from_str(include_str!(
            "../../FD_python/evidence/original-action-messages.json"
        ))
        .unwrap()
    }

    fn assert_original(
        key: &str,
        english: bool,
        message: &Message,
        parameter: Option<(&str, i32)>,
    ) {
        let evidence = evidence();
        let original = evidence["messages"]
            .as_array()
            .unwrap()
            .iter()
            .find(|message| message["key"] == key)
            .unwrap();
        let locale = &original["locales"][if english { "en" } else { "zh" }];
        assert_eq!(message.title, locale["title"]["text"].as_str().unwrap());
        let mut body = locale["message"]["text"].as_str().unwrap().to_owned();
        if let Some((name, value)) = parameter {
            body = body.replace("%s", name).replace("%d", &value.to_string());
        }
        assert_eq!(message.body, body);
        assert_eq!(message.flags as u64, original["flags"].as_u64().unwrap());
    }

    #[test]
    fn every_action_result_matches_original_bilingual_evidence() {
        for (action, prefix) in [
            (Action::Write, "parameter_write"),
            (Action::Import, "parameter_import"),
            (Action::Restore, "restore"),
            (Action::Calibrate, "calibration"),
            (Action::Backup, "backup"),
        ] {
            for english in [false, true] {
                for success in [false, true] {
                    let result = if success {
                        Ok("worker completion".into())
                    } else {
                        Err(String::new())
                    };
                    let completion = action.completion(english, &result).unwrap();
                    assert_original(
                        &format!("{prefix}_{}", if success { "success" } else { "failure" }),
                        english,
                        &completion,
                        None,
                    );
                    if !success {
                        let with_detail = action
                            .completion(english, &Err("partial write\r\nconnection changed".into()))
                            .unwrap();
                        assert_eq!(
                            with_detail.body,
                            format!(
                                "{}\r\n\r\npartial write\r\nconnection changed",
                                completion.body
                            )
                        );
                    }
                }
            }
        }
    }

    #[test]
    fn duplicate_id_uses_its_distinct_title_without_exposing_marker() {
        for english in [false, true] {
            for error in ["FD_DUPLICATE_ID", "FD_DUPLICATE_ID: ID 2"] {
                let completion = Action::Write
                    .completion(english, &Err(error.into()))
                    .unwrap();
                assert_original("parameter_write_duplicate_id", english, &completion, None);
                assert!(!completion.body.contains("FD_DUPLICATE_ID"));
            }
        }
        assert!(Action::Import
            .completion(true, &Err("FD_DUPLICATE_ID".into()))
            .unwrap()
            .body
            .ends_with("\r\n\r\nFD_DUPLICATE_ID"));
        assert!(Action::Write
            .completion(true, &Err("different failure FD_DUPLICATE_ID".into()))
            .unwrap()
            .body
            .ends_with("\r\n\r\ndifferent failure FD_DUPLICATE_ID"));
    }

    #[test]
    fn upgrade_failure_uses_original_message_with_detail_and_success_is_silent() {
        for english in [false, true] {
            let message = Action::Upgrade
                .completion(english, &Err(String::new()))
                .unwrap();
            assert_original("firmware_upgrade_failure", english, &message, None);
            let detailed = Action::Upgrade
                .completion(english, &Err("Timeout at block 7".into()))
                .unwrap();
            assert_eq!(
                detailed.body,
                format!("{}\r\n\r\nTimeout at block 7", message.body)
            );
            assert!(Action::Upgrade
                .completion(english, &Ok("Completed".into()))
                .is_none());
        }
        assert_eq!(Action::Upgrade.page(), 2);
        for action in [
            Action::Write,
            Action::Import,
            Action::Restore,
            Action::Calibrate,
            Action::Backup,
        ] {
            assert_eq!(action.page(), 1);
        }
        let image =
            crate::formats::FirmwareImage::decode("bin", &[1], crate::firmware::FirmwareMode::Bus)
                .unwrap();
        assert_eq!(
            Action::from_command(&Command::Upload(image)),
            Some(Action::Upgrade)
        );
    }

    #[test]
    fn import_mismatch_strips_only_typed_prefix_and_preserves_detail() {
        for english in [false, true] {
            let message = Action::Import
                .completion(english, &Err("FD_PARAMETER_MISMATCH:".into()))
                .unwrap();
            assert_original("parameter_import_mismatch", english, &message, None);
            let detailed = Action::Import
                .completion(
                    english,
                    &Err("FD_PARAMETER_MISMATCH: EPROM layout differs".into()),
                )
                .unwrap();
            assert_eq!(
                detailed.body,
                format!("{}\r\n\r\nEPROM layout differs", message.body)
            );
            assert!(!detailed.body.contains("FD_PARAMETER_MISMATCH"));
        }
        let other = Action::Write
            .completion(true, &Err("FD_PARAMETER_MISMATCH: not an import".into()))
            .unwrap();
        assert!(other
            .body
            .ends_with("\r\n\r\nFD_PARAMETER_MISMATCH: not an import"));
    }

    fn register() -> Register {
        Register {
            address: 5,
            name: "Goal Position".into(),
            width: 2,
            default: None,
            sign_bit: -1,
            region: "SRAM".into(),
            access: "rw".into(),
            min: Some(0),
            max: Some(4095),
        }
    }

    #[test]
    fn range_messages_match_evidence_and_accept_boundaries_and_unset_limits() {
        let mut register = register();
        for english in [false, true] {
            assert_original(
                "parameter_write_below_minimum",
                english,
                &range_error(&register, -2, english).unwrap(),
                Some((&register.name, 0)),
            );
            assert_original(
                "parameter_write_above_maximum",
                english,
                &range_error(&register, 4096, english).unwrap(),
                Some((&register.name, 4095)),
            );
            assert!(range_error(&register, 0, english).is_none());
            assert!(range_error(&register, 4095, english).is_none());
        }
        register.min = Some(-1);
        register.max = None;
        assert!(range_error(&register, i32::MIN, false).is_none());
        assert!(range_error(&register, i32::MAX, true).is_none());
    }

    #[test]
    fn only_original_parameter_actions_route_to_action_completion() {
        use crate::formats::ParameterFile;
        assert_eq!(
            Action::from_command(&Command::Write(5, 1, false)),
            Some(Action::Write)
        );
        assert_eq!(
            Action::from_command(&Command::Import(
                ParameterFile::decode("dat", &[1], 5).unwrap()
            )),
            Some(Action::Import)
        );
        assert_eq!(
            Action::from_command(&Command::Restore),
            Some(Action::Restore)
        );
        assert_eq!(
            Action::from_command(&Command::Calibrate),
            Some(Action::Calibrate)
        );
        assert_eq!(Action::from_command(&Command::Backup), Some(Action::Backup));
        assert_eq!(
            Action::from_command(&Command::Export("test.xdat".into())),
            None
        );
        assert_eq!(
            Action::from_command(&Command::OnlineFirmware(String::new())),
            None
        );
        assert_eq!(Action::from_command(&Command::ReadParameters), None);
    }
}
