# 参数读写实现与验证边界

`src/parameters.rs` 提供 `read_all`、`save`、`apply`、`write_value`、`write_value_with_defaults`、`changed_id`。身份、配置和基础文件格式见 `FORMATS.md`。本模块不自行打开串口，调用者拥有 `Bus` 并串行调用，避免与反馈/扫描/升级并发。

## 原版证据

| 功能 | 原函数 |
|---|---|
| 各区域起始地址、长度（包括保留字节） | 0x409290 |
| 按完整区域读回、显示原始数值 | 0x40E130、0x40B010、0x40B4F0 |
| DAT/XDAT/MDAT 保存与导入 | 0x40CD30、0x40C350 |
| PWM 与 SCServo EPROM 导入保留当前设备 ID | 0x409DA0 |
| SCServo DEFAULT/EPROM1 解锁与重新锁定 | 0x409F80 |
| Modbus INFO、EPROM、DEFAULT 导入 | 0x408CE0、0x408D90、0x408E60 |
| 单项编辑、上下限、方向位转换 | 0x40BC00 |
| Modbus 单项 EPROM/默认/SRAM 写入 | 0x409000、0x409140、0x4091F0 |
| SCServo/PWM 单项写、ID、波特率、应答级别变化 | 0x40A0D0 |
| Ctrl+D 的默认权限开关 | 0x40DC60、0x40E0BD、0x40B7C0 |
| 载入后备份/重启 | 0x413130、0x4152B0、0x415FB0、0x415D20 |

使用的伪代码位于 `evidence/application-code/functions/`。型号识别使用同一 EXE 的身份布局：PWM 读 0..3 后重排为固件主/次、字节序、型号主/次；Modbus 读四个寄存器，把前两个按主×100+次拆分；SCServo 读前五字节。

## 执行规则

1. 读取和导出遍历完整区域跨度，保留未命名地址。SCServo/PWM 每次最多读 253 字节；Modbus 每次最多读 29 个寄存器。Modbus API 内部使用小端字节，线上转换由 `protocol.rs` 完成。
2. `save` 根据协议生成 PWM→DAT、SCServo→XDAT、Modbus→MDAT。缺失的 DEFAULT 区域写空段；可选 EPROM1 仅在配置含该区域时导出。
3. `apply` 在首次写入前检查整个文件、类型、固件区间、型号、字节序和所有区域的精确跨度，并生成完整操作计划。任何后段错误都使整个计划失败。随后只读核验当前连接设备身份；身份变化则停止。文件内 ID 会替换为当前设备 ID。
4. 普通单项写仅允许 rw/读写。`write_value_with_defaults(..., true)` 额外允许 d/默认；r/只读始终拒绝，且仍检查范围、编码、ID、波特率与校验位。`changed_id` 只辅助调用者更新状态，必须在写入成功后使用。
5. I/O 失败立即停止后续写入，尝试重新锁定，并恢复超时。报告明确说明可能部分变更，不能把失败当回滚成功。

## 解锁与持久化顺序

| 路径 | 顺序 |
|---|---|
| PWM/SCServo 非持久区域单写 | 如表中存在 Torque Enable，先写 0；目标写入 |
| PWM/SCServo EPROM/EPROM1/DEFAULT/INFO 单写 | Torque Enable=0（若存在）；Lock=0（若存在）；目标写入；ID/波特率状态切换；Lock=1 |
| Modbus SRAM 单写 | 目标寄存器单写 |
| Modbus EPROM 单写/导入 | 133=0；数据；必要时切换 ID/串口；133=1 |
| Modbus INFO/DEFAULT 单写/导入 | 133=128；数据；133=1 |
| SCServo XDAT 完成 | 各段完成后再次 Torque Enable=0、Lock=0；指令 09（备份）；指令 08（重启） |
| Modbus MDAT 完成 | 133=64；134=16；功能码 0x41（重启） |
| PWM DAT 完成 | 写入并重新锁定；该原版路径未额外发备份/重启 |

Modbus 整段使用功能 16，即使只有一个寄存器。超过安全帧容量时以最多 27 个寄存器分块；SCServo/PWM 每段最多 252 字节。为保护 EEPROM 和无应答模式，每次实际写入后等待 100ms；这比原版只在部分无应答路径等待更保守，不能宣称时序完全相同。

波特率表来自原 PE 的 `0x466090` 与 `0x4660C0` 映射及 `0x405570` 下拉项：低四位选择速率，高四位选择 NONE/ODD/EVEN。未定义代码直接拒绝，不猜测速率。源码原版部分 Modbus 单项调用反编译为 char 参数；复刻按完整 16 位寄存器数据写入，避免截断合法的 500 等配置值。这个改正属于明确差异，需实物验证。

## 调用者必须处理的结果状态

`write_value_with_defaults` 成功后，若 `changed_id` 返回新 ID，更新选择并用新 ID 重新识别；设备型号或固件字段经默认编辑改变后同样重新识别。Bus 已随有效波特率/校验参数改变，UI 显示必须同步。应答级别变化已更新 Bus。

`apply` 对 XDAT/MDAT 发出重启命令。调用者应停止轮询，清除旧设备状态，并重新搜索/识别。不能在函数返回后立即沿用旧设备对象读回并显示“全部核验成功”。DAT 不含独立身份头；本实现使用数据区中的原版身份位置，在写入前增加固件/型号检查。

导入允许原版完整区域内的工厂/只读/保留数据，因为这是原版整段载入行为；它与普通单项编辑权限不同。导入前身份检查更严格，要求具体型号相同，而原版部分路径只比较匹配后的配置键。此处不复刻跨型号写入的宽松判定。

## 验证

纯测试覆盖三协议完整导入计划、最后一段错误导致整个计划拒绝、身份不符、保留当前 ID、Modbus 128 工厂解锁、帧分块上限、只读/默认权限、合法默认开关、不合法 ID、ID 变更后重锁顺序、波特率/校验映射、Modbus 16 位小端数据。

2026-11-15 使用 Rust 1.100.0 引用真实 protocol/firmware/catalog/formats/device/parameters 源码完成编译，42 个组合测试通过，其中 6 个为参数计划测试。可复查的独立工程是 `evidence/parameters-check/Cargo.toml`，命令为 `cargo test --manifest-path FD_rust/evidence/parameters-check/Cargo.toml`。未包含 UI/worker。

本模块尚未接真实硬件；未证明 EEPROM 保存时机、不同设备的应答 ID/应答级别切换时机、重启后恢复时间或全部未知型号行为。它的计划与单元测试不替代原 EXE/实物串口端到端验收。


## 2026-11-15 partial polling correction

`read_poll` now follows the original region order and partial-success gate. Worker retains successful values across failed regions; strict `read_all` is unchanged for explicit reads and verification. Exact addresses, API, tests and remaining within-region uncertainty are documented in `../../FD_python/docs/ORIGINAL_PARAMETER_POLL.md`.
