# 配置和文件兼容性

本模块按原版 FD.exe 1.9.8.5 的随附文件及 IDA/REA 伪代码实现。以下是静态证据和 Rust 单元测试，不是原 EXE 的动态验收，也不是连接实物舵机的验收。

## 原始证据

原 EXE SHA-256：`8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`。

函数伪代码位于 `../evidence/application-code/functions/`，原始配置位于 `../assets/`。REA provider 为 IDA MCP adapter 1；伪代码是分析输出，不是厂商源代码。完整函数边界、间接调用和 IDA 数据库修改历史等限制见各文件头。

| 行为 | 证据 |
|---|---|
| 参数保存、各段顺序及字段宽度 | `0x40cd30.c` |
| 参数载入、型号检查、可选第三段 | `0x40c350.c`、`0x405c40.c` |
| 配置区段解析、CSV 字段与首个匹配 | `0x417d90.c`、`0x416e10.c` |
| 固件范围、字节序 255 通配 | `0x416380.c` |
| 型号版本范围、字节序匹配 | `0x4163d0.c` |
| 调试配置的版本与字节序匹配 | `0x416420.c` |
| 数值显示、符号扩展、方向位 | `0x40b010.c`、`0x40b4f0.c`、`0x411d70.c` |
| 数值写入和 -1 无限制 | `0x40bc00.c`、`0x411da0.c` |
| 本地固件扩展名和长度字段 | `0x40ef30.c` |
| HEX 解析、地址排序、重设基址、FF 填充 | `0x4122c0.c`、`0x411de0.c`、`0x411f00.c` |
| 在线参数和固件 JSON 字段 | `0x40d1d0.c`、`0x40fa80.c`、`0x417500.c` |
| Base64 分组解码、CR/LF 跳过 | `0x412500.c` |

直接只读原 PE 的 RVA 映射确认了：`0x455710` 对标准 Base64 字母表 `A–Z a–z 0–9 + /` 的 64 个值全部正确；`0x4546a0` 为 `-1`，`0x4546a4` 为 `-2`，`0x45488c` 为 `dat`。

## 配置目录

六份 GBK `.log` 文件均作为原始字节嵌入，无联网依赖。不能合并中英文表，因为原版随附内容本身不同。

| 文件 | 型号行 | 内存分区 | 寄存器行 |
|---|---:|---:|---:|
| setup.log | 77 | 6 | 321 |
| setup_en.log | 75 | 6 | 309 |
| setup_modbus.log | 17 | 4 | 218 |
| setup_modbus_en.log | 9 | 2 | 81 |
| setup_pwm.log | 12 | 7 | 334 |
| setup_pwm_en.log | 5 | 2 | 30 |

保留原始行顺序和重复/重叠版本区间。`[内存]` 的第四字段为 0/1 时要求设备字节序相同，为 255 时通配。`3.20` 就同时存在大端、小端区间，连接设备后必须用 `profile_for_endian`，不能只用版本号。

`Register.width` 对 SCServo/PWM 表示字节数，对 Modbus 表示 16 位寄存器数量。`sign_bit = -2` 表示二补码；非负值表示方向位，`-1` 没有方向位。为保留原版显示行为，SCServo/PWM 的 16 位值仍按原函数转换为有符号 16 位数；Modbus 仅在 `-2` 时按有符号数显示。配置最小值/最大值为 `-1` 时不施加该侧限制。

`default_only()` 对应 `默认/d`，与普通 `读写/rw` 分开，调用方不能把所有“非只读”字段直接作为普通可写寄存器。

## 参数文件

| 格式 | 确定的磁盘布局 | 段顺序 |
|---|---|---|
| DAT | 无文件头的原始字节 | EPROM；起始地址来自已识别设备配置 |
| XDAT | 每段 `u8 地址 + u8 长度 + 长度个原始字节` | EPROM、DEFAULT、可选 EPROM1 |
| MDAT | 每段 `u16 LE 地址 + u16 LE 字数 + 字数个 u16 LE` | INFO、EPROM、DEFAULT |

MDAT 文件字段始终小端，与 Modbus 串口线上数据大端无关。参数导出须读取整个区间，包括未命名/保留地址；只导出有名字的寄存器会丢失原文件内容。`Profile::region_span` 可返回该区间。

`ParameterFile::identity(device_endian)` 返回原兼容检查使用的五字节形式。XDAT 使用首段前五字节；MDAT 使用首两个 u16，各按 `主版本*100+次版本` 拆分；DAT 无独立身份字段，返回 None。此函数不执行设备匹配或任何写入；调用方仍需匹配实际设备及固件配置。

新增边界校验拒绝截断、字段越界、多余分段及超过原 512 字节输入缓冲区的文件。该行为有意不复刻原版缺少长度验证的问题。

## 固件文件

BIN、FBIN、MBIN、XBIN 均为原始固件字节，分别选择 Bus、PWM、Modbus、Open。未发现通用文件内校验字段；不能把它们描述为已经验证厂商签名或设备兼容性。

HEX 类型 00 记录按地址稳定排序，基址取最小记录地址，空洞填充 FF。原解析器忽略非 00 记录，没有实现扩展地址；本实现接受零扩展地址和有效的启动地址/结束记录，拒绝非零扩展地址，防止烧写到错误偏移。支持原版的无 EOF 记录文件。检验所有记录的长度和校验和。

原版每条 HEX 数据记录的内部结构仅能存放 16 字节，超长记录会越界；本实现明确拒绝超过 16 字节的数据记录。原版允许读入 128 KiB 二进制，却把长度写入 u16，超过 65535 字节会截断；本实现拒绝此范围，不能以此宣称支持安全的 128 KiB 升级。传输 CRC/帧和在线请求由 `firmware.rs` 实现。

## 在线响应

`parse_online_response(json, max_bytes)` 支持外层 `data` 为对象或 JSON 字符串，`data = null/"null"/""` 返回 None。内部读取 `filename`、`wenjian`（标准 Base64）、可选的 `banben`、`xinghao`、`createdDate`（毫秒整数）。Base64 中 CR/LF 可存在。

解析器不联网、不执行、不保存。文件名必须是安全的单个名称，调用方指定实际输出目录。响应大小、Base64 格式和解码后容量均做限制。实际服务的可达性、线上返回及日期缓存行为需要单独验收。

## 集成 API

```rust
Catalog::embedded(protocol, english) -> Result<Catalog, String>
Catalog::parse_gbk(bytes) -> Result<Catalog, String>
Catalog::profile_for_endian(major, minor, endian) -> Option<&Profile>
Catalog::model_for_endian(major, minor, endian) -> Option<&Model>
Catalog::debug_profile_for_endian(major, minor, endian) -> Option<&DebugProfile>
Profile::region_span(region) -> Option<(u16, u16)>
Register::decode_bytes(bytes, protocol, endian) -> Result<i32, String>
Register::encode_bytes(value, protocol, endian) -> Result<Vec<u8>, String>
ParameterFile::decode(extension, bytes, dat_address) -> Result<ParameterFile, String>
ParameterFile::encode() -> Result<Vec<u8>, String>
FirmwareImage::decode(extension, bytes, hex_mode) -> Result<FirmwareImage, String>
parse_online_response(json, max_bytes) -> Result<Option<OnlineFile>, String>
```

依赖：encoding_rs 0.8、base64 0.22、serde_json 1。`Protocol` 使用 `ScServo/Modbus/Pwm`，`FirmwareMode` 使用 `Bus/Pwm/Modbus/Open`。

## 验证状态

2026-11-15 使用 Rust 1.100.0 在临时独立测试 crate 引用真实 `catalog.rs` 和 `formats.rs`，13 个测试全部通过。测试覆盖六份原始配置计数、字节序区间区分、方向位与二补码、三种参数格式的明确字节夹具与往返、逐长度截断、HEX 排序和空洞/坏校验、各固件扩展名、在线嵌套 JSON、Base64 和文件名拒绝。测试 crate 仅提供 Protocol/FirmwareMode 枚举以隔离未完成的 UI 集成。

尚未用原 EXE 实际导出/导入文件做双向对照；未连接串口或烧写实物；未验证在线服务器；尚无可证明“全部功能完成”的动态证据。普通数据的 Rust 单元测试通过不等于原生端到端兼容验收。
