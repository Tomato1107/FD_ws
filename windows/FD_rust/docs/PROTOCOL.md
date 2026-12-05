# 串口协议实现与对照

实现文件：`src/protocol.rs`、`src/protocol_tests.rs`。基准文件 SHA-256：`8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`。

## 已实现

- `Protocol::{ScServo,Modbus,Pwm}`、`WriteMode::{Normal,Sync,Deferred}`；串口枚举、8数据位/1停止位、无/奇/偶校验、超时、波特率、DTR/RTS、清接收缓冲和收发字节计数。
- SCServo 与 PWM 的参数读取/普通写/延后写/同步写/动作，指令1/5/6/8/9/11/13，广播ID254，写应答等级，回应ID/长度/校验和检查。PWM参数通信共用SCServo帧（0x405B40、0x409DA0）；升级是原始70字节流，接收7字节包装并取第5字节（0x40EA10）。
- Modbus 读保持寄存器3、写单寄存器6、写多寄存器16、boot指令0x41；CRC16、站号/功能码/字节数/写回显校验、5字节异常回应。ID0读可接收任意站号，保留原版扫描路径的行为；ID0写不等应答。
- `FirmwareTransport for Bus` 对接升级模块，Boot命令与串口设置恢复使用已有接口。

## 调用约定

`Bus::read(id,address,count)` 中 SCServo/PWM count 是字节，Modbus count 是寄存器数。SCServo/PWM 返回设备原始字节；Modbus返回每寄存器 little-endian 两字节，与FD的0x414F70写入x86主机内存一致。应用在调用 `Register::decode_bytes` / `encode_bytes` 时对Modbus传 endian=0；设备配置中的endian字段用于型号匹配，不能在此API重复交换。

`Bus::write` 在Modbus data长度为2时使用功能码6；多寄存器使用16。`write_registers` 总是使用功能码16，供参数块写入（包括单寄存器块）。Modbus data 同样是 little-endian 寄存器对。线缆自动改为 big-endian，CRC低字节先发。Sync/Deferred不适用于Modbus，会在发送前报错。

SCServo有效回应携带的非零状态字节不是通讯失败，保持原版语义，保存至 `pub last_status`。UI必须显示它。禁用写应答用 `set_response_level(false)`，不影响读取的回应检查。

`read_raw(&mut [u8])->Result<usize,String>`：超时返回0，串口断开等其它错误返回Err。`write_raw(&[u8])->Result<(),String>`：处理短写，并flush。`baud()/parity()/timeout_ms()` 用于保存设置。open时按原版增加 `0x157c00/baud` 毫秒超时裕量；`set_timeout` 设置实际超时。

## 已验证

2026-11-15：Rust 1.100.0 + serialport 4.10.1，9项协议测试全部通过。覆盖固定报文、逐字节损坏、截断、设备状态、寄存器边界、分段读写、噪声前缀、超时、广播与禁用应答、Modbus异常帧、升级boot报文和PWM应答取字节。

真实原版机器码对照使用Unicorn 2.1.4执行原EXE的 `0x415B00`、`0x415BC0`、`0x414FB0` 和 `0x414E50`，只替换串口虚函数，不改组帧与CRC代码。对照实际Rust程序输出：**215/215组、8493字节全部相同**。覆盖SCServo指令、普通/延后写、边界数据长度、单/多设备同步写，以及Modbus站号、地址、读/单写/多写与CRC。

可复查文件：

- `evidence/protocol-check/compare_original.py`：原版机器码对照脚本。
- `evidence/protocol-check/differential-result.json`：运行结果和原始文件散列。
- `evidence/protocol-check/Cargo.toml`：直接引用实际交付模块的独立验证工程。

验证命令（使用项目已安装的Cargo）：

```powershell
$env:RUSTUP_HOME = (Resolve-Path tools/rust/rustup).Path
$env:CARGO_HOME = (Resolve-Path tools/rust/cargo).Path
$env:Path = "$env:CARGO_HOME/bin;$env:Path"
cargo test --manifest-path FD_rust/evidence/protocol-check/Cargo.toml protocol::
```

## 与原版明确不同的健壮性处理

- 拒绝长度溢出、空读写、地址越界、重复同步ID；原版部分路径会截断长度字节。
- Modbus多写限制27寄存器，确保含CRC不超过64字节。原版组帧边界可允许28寄存器，随后写CRC会越过内部64字节数组。不复刻该越界。
- 检查Modbus功能码是否与请求相同、字节数和写回显；原版只检查功能码属于固定集合，因此可能接受不匹配应答。
- 接收过程有总体超时及4096字节噪声上限，处理短读/短写，不会无限搜索头。

## 未验证边界

尚未连接真实串口或硬件，没有做原版GUI运行对照或设备行为验收。机器码对照证明组帧一致；不证明Windows驱动时序、DTR/RTS电气特性、所有型号反馈、PWM应答包装校验语义或实际刷机成功。协议层保留原版状态字，不把状态非0当作成功运动。固件模块另有其验证报告。
