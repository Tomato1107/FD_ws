# 原生界面与worker只读审查

审查时间：2026-11-15。仅对当前源码与原版REA导出进行静态调用链核对；未修改共享源码，未操作真实设备、串口或厂家网络。本报告不构成原生UI实测验收。源码正由主任务并行修改，因此行号对应本轮读取时版本。

- native.rs SHA-256：`ab82aab720b7a3f15a1d4b44bc716ecf2ce7e78f77c5a798bbbc7ea1b90517b3`（读入文本UTF-8重新编码）。
- worker.rs SHA-256：`769259af8f364ef3fa092617e92967ad9aeeeb1cd273c60706f4fd2d22ea29c7`（同上）。

## 1. [P1] 关闭窗口会截断正在进行的设备操作

位置：`src/native.rs:1241`（WM_CLOSE），`src/native.rs:1259`；`src/worker.rs:101`、`src/worker.rs:106`。

触发：固件上传或参数导入正在运行时确认“取消并关闭”。窗口仅写cancel并try_send Shutdown，随后立即KillTimer/DestroyWindow；worker的JoinHandle被丢弃，没有完成确认或join。main消息循环退出后进程结束，因此设备写入线程可在一次交换中间被终止，`firmware::upload`正常取消路径的串口设置恢复及参数失败路径的重新锁定没有机会执行。参数execute也不检查cancel，不能把“设置了取消标志”当成已停止。

修复：关闭阶段保留消息循环并禁用新动作，等待worker确认停止和端口释放后销毁窗口；或保存JoinHandle并执行可见的结束等待。不要先销毁窗口后才期待后台任务自己清理。原版关闭流程尚未完整核对，但这已违反本Rust实现声明的取消/恢复语义。

## 2. [P1] 在线查询失败后仍可升级此前载入的固件

位置：`src/worker.rs:421`，`src/native.rs:945`，`src/native.rs:986`，`src/native.rs:411`。

触发：先载入固件A；选择设备B或请求另一在线渠道，但响应为空/null、解码失败或网络错误。在线命令失败只发Done(Err)，没有FirmwareCleared事件，Native.firmware仍是A。Done又令busy=false，升级按钮按firmware.is_some重新可用；确认框仅显示旧路径与一般提示，worker只检查固件协议，无法证明A属于B。原版0x40FA80在空响应0x40FC65或null data 0x40FFFF处禁用升级按钮；本版未保留这一行为。

修复：在线查询开始即清理/失效待升级候选并发显式事件，成功后再启用；至少将旧候选清楚标记为旧加载并要求重新选取。设备变更时需关联固件选择目标或要求重新确认具体型号。此项不主张推断binary里不存在的型号信息。

## 3. [P2] PWM参数页进入/离开的扭矩切换缺失

位置：`src/worker.rs:272`及`src/native.rs:438`。

证据链：0x40E8B0启动参数轮询后调用0x408F60(0)；0x408FC0停止轮询后调用0x408F60(1)。0x408F60仅在协议类型1（PWM）且地址非0时执行，向协议对象偏移13保存的地址写参数字节；0x416070使用SC write op03。该地址由0x403D10/0x403DE6从调试配置偏移1584赋值，对应numbers[6]的torque_switch，已发货PWM配置包含160等实际地址。

当前Page只停止/启动本地活动，没有这些协议写入。因此PWM设备进入参数页不会复现原版关闭扭矩，离开参数页也不会恢复。若要保留原行为，应在worker串行执行并处理写失败；若明确改变为不自动恢复扭矩，应作为有意差异呈现，不能标为相同。离开页写1会实际重新启用扭矩，不能未经风险判断机械添加。

## 4. [P2] 一次参数读取超时永久取消选择，无法自动恢复

位置：`src/worker.rs:693`附近（参数轮询）；精确分支搜`match s.selected().and_then(|(b, d)| parameters::read_all(b, &d))`。

当前parameters::read_all任一区域失败即Err；worker随后self.device=None并发DeviceCleared。一次瞬时丢包会清整个参数表和选择，后续轮询条件失败，只能重新点设备。原版0x40E880设置100ms周期，0x40E130每轮分别读多个区域，即使全失败也只经0x4098F0显示通信状态后return，没有停止timer或清选中设备；下一轮继续尝试。当前500ms全量读取与fail-fast清空改变了这一可恢复行为。

修复：暂时通信失败保持所选设备，显示过期/失败状态并继续受控重试；没有成功读取的区域不能显示成新值。读失败本身不应使用户无法重试同一目标。当前500ms与原100ms属于额外时序差异，需要说明或校准。

## 5. [P2] 在线升级的型号、版本与日期被丢弃，加载说明还会立即被覆盖

位置：`src/worker.rs:440`及下一行；`src/native.rs:945`、`src/native.rs:998`。

formats::OnlineFile已经解析model/version/created_date_ms，但worker Event::Firmware仅传image与filename，Native无法显示在线目标型号、当前版本→新版本和上传日期。0x40FA80原版在0x410672、0x410697/0x41069F、0x4106B2、0x410725显示这些信息。除此之外，Firmware事件刚把文件名/模式/长度写入1266，紧随的Done(Ok)会把同一控件替换成一般完成通知。开始/清除通信测试也会覆盖待升级文件说明，用户无法持续核对当前候选。

修复：保留在线元信息及具体选择目标，并把操作通知放到独立状态位置；升级候选区持续显示文件、模式、型号、版本和日期，缺失字段明确标为未知。通用“请核对型号”提示不能代替已经取得的原版核对信息。

## 已在并行变更中消失的发现

本轮早期看到在线ParameterFile事件直接busy=false后queue Import，下一条旧Done会清掉新操作busy；最新源码已改为pending_import并在drain结束后处理，故不列为未修复。早期IDChanged只删除旧记录而不插入新记录；最新Event::Device已补插入/更新，也不列为未修复。以上仅确认静态修改存在，未做原生运行验证。

## 其他可见差异与尚未证明项

| 范围 | 当前具体差异 | 原版/源码依据 |
|---|---|---|
| 参数行按钮 | select_register未按EPROM/EPROM1/DEFAULT/INFO与SRAM切换“保存/写入”文字 | 0x40DC60的0x40DFAB..0x40DFCA；native select_register |
| 参数状态区 | 控件1031用于显示选中行元信息；没有原版持续显示硬件故障位名称的路径 | 0x40E130→0x4098F0；native select_register与Event::Parameters |
| 升级取消 | Upgrade仍显示Upgrade，且任何busy且有固件时都变成设置cancel；并非只在上传时可取消 | native update_enabled与1123分支；在线fetch/参数apply不消费cancel |
| 测试按钮 | switch_page、clear_device、Done Err置testing=false但未统一把按钮文字恢复Test；返回升级页可能显示Stop实际已停 | native switch_page/clear_device/Done和1260分支 |
| 快捷键 | Ctrl+B、Ctrl+D、Ctrl+S、Enter、B/R/M、T/U/Y入口均在源码；尚未对真实窗口焦点、模态框、按键重复完成操作验收 | native keyboard与原0x403000/0x40DC60/0x410A70 |
| 通信统计 | UI标kb/s但底层公式单位为kbit/s；失败总数包括校验错误等，不仅Timeout。组多加protocol相同条件、跨组旧stats保留、每步额外5ms等待与原版整轮输出/无显式延时不同 | native CommunicationStats；worker group过滤；0x410D60/0x410B90/0x410C80/0x40FA50 |
| 全局缓存 | worker有UpdateCatalog，但native没有发起该Command，仍未复现原版启动在线缓存更新 | native全文件调用搜索；0x417500 |

本轮没有验证原版设备在线服务返回值、真实PWM电机扭矩切换、串口失败时的UI恢复，也没有原生键盘测试。关闭时等待完成与参数页PWM写入属于硬件动作边界，应先用脚本串口测试确认指令/顺序，再在同型号设备验收。
