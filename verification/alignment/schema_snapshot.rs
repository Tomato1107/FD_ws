use core::{catalog::Catalog, protocol::Protocol};
use serde_json::{json, Value};
fn main() {
    let mut result = Vec::new();
    for protocol in [Protocol::ScServo, Protocol::Pwm, Protocol::Modbus] {
        for english in [false, true] {
            let c = Catalog::desktop(protocol, english).unwrap();
            let models: Vec<_> = c.models.iter().map(|m| json!([m.major,m.minor_start,m.minor_end,m.endian,m.name])).collect();
            let profiles: Vec<_> = c.profiles.iter().map(|p| {
                let registers: Vec<_> = p.registers.iter().map(|r| {
                    let values = [r.min, r.default, r.max, Some(-32768), Some(-1), Some(0), Some(1), Some(32768), Some(65535)];
                    let encodings: Vec<_> = values.into_iter().flatten().flat_map(|v| [0,1].map(move |endian| {
                        let bytes = r.encode_bytes(v,protocol,endian).ok();
                        let decoded = bytes.as_ref().and_then(|b| r.decode_bytes(b,protocol,endian).ok());
                        json!([v,endian,bytes,decoded])
                    })).collect();
                    json!([r.address,r.name,r.width,r.default,r.sign_bit,r.region,r.access,r.min,r.max,encodings])
                }).collect();
                json!([p.major,p.minor_start,p.minor_end,p.endian,registers])
            }).collect();
            let debug: Vec<_> = c.debug.iter().map(|d| json!([d.major,d.minor_start,d.minor_end,d.endian,d.feedback_start,d.feedback_end,d.control_start,d.position_scale,d.speed_scale,d.target_position,d.torque_switch,d.reserved])).collect();
            result.push(json!({"protocol":format!("{protocol:?}"),"english":english,"models":models,"profiles":profiles,"debug":debug}));
        }
    }
    println!("{}", Value::Array(result));
}
