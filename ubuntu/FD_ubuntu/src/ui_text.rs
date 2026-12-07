//! User-facing summaries. Original diagnostics remain available without translation.
fn chinese(value: &str) -> bool {
    value
        .chars()
        .any(|c| ('\u{3400}'..='\u{9fff}').contains(&c))
}

pub fn message(value: &str, english: bool) -> String {
    let mut compound = value.to_owned();
    for (pair, zh, en) in [
        (
            "配置更新检查完成 / Catalog checks complete",
            "配置更新检查完成",
            "Catalog checks complete",
        ),
        ("已更新 / Updated", "已更新", "Updated"),
        (
            "日期未保存 / Date not saved",
            "日期未保存",
            "Date not saved",
        ),
        ("缓存保留 / Cache retained", "缓存保留", "Cache retained"),
        (
            "缓存日期一致 / Cache date matches",
            "缓存日期一致",
            "Cache date matches",
        ),
    ] {
        compound = compound.replace(pair, if english { en } else { zh });
    }
    if compound != value {
        return compound;
    }
    for (prefix, zh, en) in [
        ("已保存 / Saved: ", "已保存：", "Saved: "),
        (
            "反馈已停止 / Feedback stopped: ",
            "反馈已停止。检查连接后重新开启实时反馈。",
            "Feedback stopped. Check the connection, then enable live feedback again.",
        ),
    ] {
        if let Some(detail) = value.strip_prefix(prefix) {
            return if prefix.starts_with("已保存") {
                format!("{}{detail}", if english { en } else { zh })
            } else {
                (if english { en } else { zh }).into()
            };
        }
    }
    if let Some((zh, en)) = value.split_once(" / ") {
        if chinese(zh) && !chinese(en) {
            let prefix = zh
                .strip_prefix("ID ")
                .and_then(|s| s.split_once(' '))
                .map(|(id, _)| format!("ID {id}: "))
                .unwrap_or_default();
            return if english {
                format!("{prefix}{en}")
            } else {
                zh.into()
            };
        }
    }
    for (zh, en) in [
        ("串口未打开", "Serial port is closed"),
        ("请选择设备", "Select a device"),
        ("在线文件缺少扩展名", "The online file has no extension"),
    ] {
        if value == zh {
            return if english { en } else { zh }.into();
        }
    }
    value.into()
}

pub fn error(value: &str, english: bool) -> String {
    let lower = value.to_lowercase();
    if lower.contains("fd_serial_disconnected") {
        return (if english {
            "Serial device disconnected. Communication stopped. Reconnect USB, select the available port, then Open and Search again."
        } else {
            "串口设备已断开，通信已停止。接好 USB 后，选择当前串口，重新打开并搜索舵机。"
        }).into();
    }
    if lower.contains("fd_serial_missing")
        || lower.starts_with("cannot open ") && lower.contains("no such file")
    {
        return (if english {
            "The selected serial port no longer exists. Reconnect USB and select an available port; its number may have changed."
        } else {
            "所选串口已不存在。请接好 USB 并选择当前串口；设备重插后编号可能改变。"
        }).into();
    }
    if lower.contains("fd_duplicate_id") {
        return (if english {
            "This ID already exists on the bus. Choose another ID."
        } else {
            "总线已经存在此 ID。请选择其他 ID。"
        })
        .into();
    }
    if lower.contains("fd_parameter_mismatch") {
        return (if english {
            "The parameter file does not match this device. Select a matching file."
        } else {
            "参数文件不适配当前设备。请选择匹配的参数文件。"
        })
        .into();
    }
    if !english {
        let mut consequences = Vec::new();
        if lower.contains("parameters may be partly changed") {
            consequences.push("参数操作失败，设备参数可能已部分改写。重新读取并核对参数后再操作。");
        }
        if lower.contains("relock") || lower.contains("re-lock") {
            consequences.push("设备参数重新上锁失败。停止参数修改，重新连接并核验锁状态。");
        }
        if lower.contains("may remain in its bootloader") {
            consequences
                .push("固件升级已取消，设备可能停留在引导程序。请重新连接并按设备恢复流程处理。");
        }
        if lower.contains("settings could not be restored")
            || lower.contains("restoring serial timeout")
        {
            if lower.starts_with("firmware sent") {
                consequences.push(
                    "固件已发送，但串口设置恢复失败。关闭并重新打开串口，核对波特率和校验设置。",
                );
            } else {
                consequences
                    .push("操作后串口设置恢复失败。关闭并重新打开串口，核对波特率和校验设置。");
            }
        }
        if !consequences.is_empty() {
            return consequences.join(" ");
        }
    }
    let translated = message(value, english);
    if english && !chinese(&translated) || !english && chinese(&translated) {
        return translated;
    }
    let (zh, en) = if lower.contains("permission denied") {
        ("没有访问权限。检查文件权限；串口设备需要当前账户加入 dialout 组后重新登录。", "Access denied. Check file permissions. Serial devices require dialout group membership and a new login.")
    } else if lower.contains("no such file") || lower.contains("not found") {
        (
            "找不到文件或串口。检查路径及设备连接后重试。",
            "File or serial port not found. Check the path and connection, then retry.",
        )
    } else if lower.contains("timed out") || lower.contains("timeout") {
        ("通信超时。检查串口、波特率和设备连接后重试。", "Communication timed out. Check the port, baud rate, and device connection, then retry.")
    } else if lower.contains("checksum") || lower.contains("crc") {
        (
            "数据校验失败。检查连接或所选文件后重试。",
            "Data checksum failed. Check the connection or selected file, then retry.",
        )
    } else if lower.contains("cancel") {
        ("操作已取消。设备可能已接收部分数据；请重新搜索并核验。", "Operation cancelled. The device may have received partial data; search again and verify it.")
    } else if lower.contains("firmware") || lower.contains("hex") {
        ("固件无法载入或传输。检查文件格式、设备型号与连接；详见错误详情。", "Firmware could not be loaded or transferred. Check the file format, model, and connection; see error details.")
    } else if lower.contains("fd_duplicate_id") {
        (
            "总线已经存在此 ID。请选择其他 ID。",
            "This ID already exists on the bus. Choose another ID.",
        )
    } else if lower.contains("fd_parameter_mismatch") {
        (
            "参数文件不适配当前设备。请选择匹配的参数文件。",
            "The parameter file does not match this device. Select a matching file.",
        )
    } else {
        ("操作失败。请查看错误详情并检查输入、文件或设备连接后重试。", "Operation failed. Read the error details and check the input, file, or device connection before retrying.")
    };
    (if english { en } else { zh }).into()
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn missing_and_disconnected_serial_ports_have_actionable_messages_in_both_languages() {
        for error_text in [
            "FD_SERIAL_MISSING: /dev/ttyUSB0",
            "Cannot open /dev/ttyUSB0: No such file or directory",
        ] {
            assert!(error(error_text, false).contains("编号可能改变"));
            assert!(error(error_text, true).contains("number may have changed"));
        }
        assert!(error("FD_SERIAL_DISCONNECTED: /dev/ttyUSB0", false).contains("通信已停止"));
        assert!(
            error("FD_SERIAL_DISCONNECTED: /dev/ttyUSB0", true).contains("Communication stopped")
        );
    }
    #[test]
    fn language_selection_keeps_dynamic_paths_and_ids() {
        assert_eq!(
            message("已保存 / Saved: /tmp/中文.xdat", false),
            "已保存：/tmp/中文.xdat"
        );
        assert_eq!(
            message("ID 9 不在本次搜索结果中 / Not in the current search", true),
            "ID 9: Not in the current search"
        );
        assert_eq!(message("运动指令已发送 / Motion sent", true), "Motion sent");
        assert!(error("Permission denied (os error 13)", false).contains("dialout"));
    }
    #[test]
    fn visible_error_preserves_partial_writes_and_recovery_failures() {
        let partial = error("Parameter operation failed: timed out. Device parameters may be partly changed; read them again.", false);
        assert!(partial.contains("部分改写") && partial.contains("重新读取"));
        let cancelled = error("Firmware upgrade cancelled; the device may remain in its bootloader; serial settings could not be restored: timeout", false);
        assert!(cancelled.contains("引导程序") && cancelled.contains("恢复失败"));
        assert!(error(
            "Firmware sent, but serial settings could not be restored: timeout",
            false
        )
        .contains("固件已发送"));
    }
    #[test]
    fn compound_results_keep_counts_filenames_and_partial_failures() {
        let message = "1/3 配置更新检查完成 / Catalog checks complete; setup.log: timeout";
        for english in [false, true] {
            let result = super::message(message, english);
            assert!(result.contains("1/3") && result.contains("setup.log: timeout"));
            assert!(super::message(
                "setup.log: 已更新 / Updated; 日期未保存 / Date not saved: permission denied",
                english
            )
            .contains("permission denied"));
        }
        assert_eq!(
            super::message("setup.log: 已更新 / Updated", true),
            "setup.log: Updated"
        );
    }
}
