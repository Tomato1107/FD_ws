# FD 固件升级复刻证据与验证边界

目标：FD.exe 1.9.8.5；SHA-256 `8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`。
证据目录：`evidence/application-code/functions/`。下列结论来自 REA/IDA 伪代码，不代表原始源码或硬件实测。

## 70 字节升级帧

`0x411D50` 调用 `0x411D10(0, 0, 0x1021, 0)`；`0x411C50` 为非反射 CRC-16/XMODEM。

| 偏移 | 长度 | 内容 |
|---|---:|---|
| 0 | 1 | 序号，从 1 开始，按 256 回绕 |
| 1 | 1 | 序号逐位取反 |
| 2 | 1 | HEX 为 0，binary 为 1 |
| 3 | 64 | 固件数据；不足一块以 FF 填充 |
| 67 | 2 | CRC 高字节、低字节 |
| 69 | 1 | 最后一块 04；其他块 06 |

`0x40E930`：普通固件 CRC 覆盖 `[0..64)`，即头加前 61 字节数据；Open 固件覆盖 `[3..67)`，即 64 字节数据。Rust 保留差异。`0x40E9F0` 的块数为 `ceil(u16_length / 64)`。

独立 Python `binascii.crc_hqx(data, 0)` 向量：`123456789` → `31C3`；payload `00..3F` → `2BF5`；帧头 `01 FE 01` 加前 61 字节 payload → `17C8`；帧头 `FF 00 00` 加 61 个 FF → `B4EB`。

## 启动与上传

| 模式 | 启动动作 | 升级串口 |
|---|---|---|
| Bus | SCServo 08，目标 ID | 500000 baud，无校验 |
| PWM | SCServo 0D，广播 ID 254 | 原波特率，无校验 |
| Modbus | 41，目标 ID | 500000 baud，无校验 |
| Open | DTR=false/RTS=true，100ms 后 DTR=true/RTS=false；最多20次读 C | 500000 baud，无校验 |

证据 `0x40EAF0`、`0x4152B0`。`0x4154D0(true)` 为 CLRDTR；`0x415500(true)` 为 CLRRTS，与 Rust asserted 的含义相反。Open 就绪读取超时50ms。Bus/Modbus 启动后等15ms再换波特率；三类非Open模式随后等100ms。上传超时500ms。

`0x40ED60`：普通握手 ASCII `1fBVA`；Open 为 `ABV1f`；PWM跳过字符串握手。所有模式再交换单字节01。原版只要求握手交换收到任意响应，Rust保留。

`0x40EC00`：每块应答06才推进；15重发；其他响应或超时失败。NAK重发仍递增序号，Rust保留。完成时无独立尾帧，最后块末字节04。

`0x40EA10`：一般路径清RX、直接发送并读1字节；PWM经0x416150适配层原样发送（无额外发送包头）、读7字节，以索引5作为应答。PWM线路适配在 protocol.rs。

## Rust API

- `upload(&mut transport, payload, &UploadOptions, &AtomicBool, |acked,total| ...)`：上传解析后的原始数据，不传内部两字节长度头。
- `UploadOptions { device_id, mode, binary, max_retries }`：mode为Bus/Pwm/Modbus/Open；HEX设binary=false，其余true。
- `FirmwareTransport`：真实Bus与脚本对端运行同一流程。
- `make_frame(...)`、`crc16_xmodem(...)`：纯函数，便于抓包逐字节比较。
- `fetch_online(identifier)`：只在调用时请求；JSON/Base64由formats解析。

## 在线接口

`0x40FA80`：`http://www.scservo.com:9048/ftgetzuixinwenjian/{major}.{minor}`；T/U/Y快捷键为小写t/u/y前缀（0x410A70）。参数标识`s{major}.{minor}`（0x40D1D0）；配置名使用相同端点（0x417500）。响应字段：data、banben、xinghao、filename、wenjian、createdDate。

保留原HTTP端点，因此不提供服务器身份或内容完整性保证。请求禁止重定向；标识限制为单段ASCII名称；连接/读写超时3秒、总超时10秒；响应上限2MiB。下载内容须匹配设备型号，用户再启动升级。本次未访问厂家接口。

## 对原版的明确修复

1. 原版允许读128KiB，却把长度落入u16；Rust拒绝空文件及超过65535字节，避免静默截断。更大固件需要设备协议证据。
2. 原版NAK无限重试且无取消；Rust默认每块额外重试最多10次，每次交换前检查取消。
3. Open在20次读不到C时Rust退出；原版仍继续握手。
4. 成功、取消、超时或其他失败后恢复原波特率、校验和超时；恢复失败显式报告。取消不能回滚已烧写数据，设备可能留在Bootloader。
5. Bus/Modbus禁止广播刷机；PWM保留原版ID254启动。网络响应有名称和大小边界检查。

## 验证状态

包含11项测试：独立CRC向量、帧字段/填充、NAK/序号、PWM流程、Open线序/握手、错误/超时/重试限制、取消/恢复、无效尺寸/预取消、序号回绕、恢复失败、在线名称/大小。

2026-11-15：独立临时 Cargo 清单直接引用本模块，Rust 1.100.0 / ureq 2.12.1 编译成功，11项测试全部通过。随后以实际firmware.rs及protocol.rs联合编译，含Bus适配及后续碎片读写/启动帧/超时测试的20项测试全部通过（serialport 4.10.1）；主界面项目仍需最终构建。真实设备、串口抓包及厂家接口尚未验证；不能宣称已证明与原版完全兼容。验收需同型号、同固件、同串口设置，比较启动命令、握手、70字节块和应答，并检查设备升级后版本及运动功能。

### 原版机器码真实对照（2026-11-15）

已在 Unicorn 2.1.4 x86-32 中映射上述 SHA-256 对应的原始 FD.exe，直接执行原始机器码 `0x411D50`、`0x411D10`、`0x411C50`、`0x40E930`。另将实际 `src/firmware.rs` 编译为 Rust 组帧程序，对两者输出逐字节比较。

288/288组通过，比较20160字节。覆盖普通/Open、HEX/binary标志、序号0/1/2/127/254/255、payload长度1/2/61/62/63/64、末块/非末块及原版块索引1到7。原版机器码仅在隔离CPU模拟器执行，没有运行GUI、串口I/O或设备写入。

以下为原版机器码与Rust一致的完整运行结果：

```json
{
  "source": "F:\\HT_workspace\\ida_ws\\FD1985-250729\\FD.exe",
  "sha256": "8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a",
  "original_functions_executed": [
    "0x411D50",
    "0x411D10",
    "0x411C50",
    "0x40E930"
  ],
  "engine": "Unicorn 2.1.4 x86-32",
  "rust_module": "FD_rust/src/firmware.rs",
  "cases": 288,
  "matched": 288,
  "bytes_compared": 20160,
  "dimensions": {
    "open": [
      false,
      true
    ],
    "binary": [
      false,
      true
    ],
    "sequence": [
      0,
      1,
      2,
      127,
      254,
      255
    ],
    "payload_length": [
      1,
      2,
      61,
      62,
      63,
      64
    ],
    "last": [
      false,
      true
    ],
    "block_index": "1 through 7"
  },
  "limits": "Pure original machine-code routines only; no original GUI, UART, device, or vendor HTTP execution.",
  "examples": [
    {
      "payload": "6c",
      "sequence": 0,
      "binary": 0,
      "open": 0,
      "last": 0,
      "frame": "00ff006cffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff7eaa06"
    },
    {
      "payload": "930246cf07de56d380267f79f0590848896fe5d20f531cbee10c18804fa66631bd2840c04f02fa2317b543fe4c3d8502ab65cd96dadd2778f536c2b2052ebc9a",
      "sequence": 255,
      "binary": 1,
      "open": 0,
      "last": 1,
      "frame": "ff0001930246cf07de56d380267f79f0590848896fe5d20f531cbee10c18804fa66631bd2840c04f02fa2317b543fe4c3d8502ab65cd96dadd2778f536c2b2052ebc9a120d04"
    },
    {
      "payload": "e9",
      "sequence": 0,
      "binary": 0,
      "open": 1,
      "last": 0,
      "frame": "00ff00e9fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff6ad06"
    },
    {
      "payload": "fdb112bcb0f9832bed6786d99c973bbd6e2af833139e7ad1c5bce786957e6a3cac0db0bcab754a886be126072c69f3670b9a4338830f5d5aa2216994b3f63d97",
      "sequence": 255,
      "binary": 1,
      "open": 1,
      "last": 1,
      "frame": "ff0001fdb112bcb0f9832bed6786d99c973bbd6e2af833139e7ad1c5bce786957e6a3cac0db0bcab754a886be126072c69f3670b9a4338830f5d5aa2216994b3f63d97ff9c04"
    }
  ]
}
```

### 原版上传循环机器码对照（2026-11-15）

另执行原版 `0x40EC00` 上传循环及其真实组帧/CRC机器码，以脚本提供ACK/NAK/异常字节/超时，比较实际Rust `upload()` 输出的每次发送数据与最终成功/失败状态。**96/96组一致，共4358次发送交换一致。**

覆盖4种模式（Bus/PWM/Modbus/Open）、2种binary标志、3种长度（1、65、16448字节，最后一项跨越序号回绕）、4种应答场景（全ACK、首块NAK后ACK、块响应异常、握手超时）。模拟器替代了Bootloader准备、UART I/O、窗口/进度/错误框、串口恢复和栈cookie检查；因此本对照证明上传循环的帧序列与结果，不证明真实设备串口、握手时序或GUI行为。

可复查脚本、Rust对照程序、固定依赖版本与最新运行结果均已保存到`evidence/firmware-check/`。`compare.py`/`compare.rs`验证组帧；`compare_loop.py`/`compare_loop.rs`验证上传循环；`frame-results.json`与`loop-results.json`保留288/288和96/96的本轮重跑结果。它们仅作测试，不属于交付EXE的运行依赖。

从workspace目录可执行：

```powershell
powershell -ExecutionPolicy Bypass -File FD_rust/evidence/firmware-check/run.ps1 -InstallDependencies
```

已缓存Python和Cargo依赖时省略`-InstallDependencies`。脚本先核验原始FD.exe的SHA-256，再编译当前Rust模块并运行测试；完整说明见该目录的`README.md`。本次归档后用工作区内比较程序重跑，两组均通过；未运行厂家HTTP、真实串口或设备写入。
