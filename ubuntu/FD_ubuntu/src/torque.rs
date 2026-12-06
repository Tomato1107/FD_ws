//! Torque indications are observations, never optimistic checkbox state.
use crate::{
    device::{self, Device},
    protocol::{Bus, Protocol, WriteMode},
};

pub fn read(bus: &mut Bus, device: &Device) -> Result<bool, String> {
    let address = if bus.protocol == Protocol::Modbus {
        129
    } else {
        device.debug.torque_switch
    };
    if address == 0 {
        return Err("设备未提供扭矩使能寄存器 / Torque enable register unavailable".into());
    }
    let data = bus.read(device.id, address, 1)?;
    let value = match (bus.protocol, data.as_slice()) {
        (Protocol::Modbus, [lo, hi]) => u16::from_le_bytes([*lo, *hi]),
        (_, [value]) => u16::from(*value),
        _ => return Err("扭矩状态响应长度错误 / Incomplete torque state".into()),
    };
    match value {
        0 => Ok(false),
        1 => Ok(true),
        _ => Err(format!("未知扭矩状态 / Unknown torque state: {value}")),
    }
}

/// Observe even after a failed write: a lost acknowledgement need not mean no change.
/// Sync success requires a matching read from every target, not a broadcast ACK.
/// Deferred writes report the current state and remain queued until Action.
pub fn apply(
    bus: &mut Bus,
    selected: &Device,
    on: bool,
    mode: WriteMode,
    ids: &[u8],
    cancelled: impl Fn() -> bool,
) -> (Option<bool>, Result<String, String>) {
    if (bus.protocol != Protocol::Modbus && selected.debug.torque_switch == 0) || cancelled() {
        return (
            None,
            Err("扭矩操作不可用或已取消 / Torque unavailable or cancelled".into()),
        );
    }
    let write = device::torque(bus, selected, on, mode, ids);
    let mut selected_state = None;
    let mut failures = Vec::new();
    let targets = if write.is_ok() && mode == WriteMode::Sync {
        ids.to_vec()
    } else {
        vec![selected.id]
    };
    for id in &targets {
        if cancelled() {
            failures.push("操作已取消；扭矩可能已改变 / Cancelled; torque may have changed".into());
            break;
        }
        let mut target = selected.clone();
        target.id = *id;
        match read(bus, &target) {
            Ok(state) => {
                if *id == selected.id {
                    selected_state = Some(state);
                }
                if write.is_ok() && mode != WriteMode::Deferred && state != on {
                    failures.push(format!(
                        "ID {id}: 扭矩状态与请求不符 / Torque state differs from request"
                    ));
                }
            }
            Err(error) => failures.push(format!("ID {id}: {error}")),
        }
    }
    if !cancelled() && !targets.contains(&selected.id) {
        selected_state = read(bus, selected).ok();
    }
    if let Err(error) = write {
        failures.insert(0, error);
    }
    let result = if !failures.is_empty() {
        Err(failures.join("; "))
    } else if mode == WriteMode::Deferred {
        Ok("扭矩指令已排队，等待异步执行 / Torque queued; waiting for Action".into())
    } else {
        Ok("扭矩使能状态已读回确认 / Torque enable state verified".into())
    };
    (selected_state, result)
}
