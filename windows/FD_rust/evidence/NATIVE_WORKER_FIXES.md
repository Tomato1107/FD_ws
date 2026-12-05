# Worker修复完成

本轮仅修改`src/worker.rs`，没有修改native.rs。证据依赖`NATIVE_UI_REVIEW.md`及`NATIVE_TEXT_EVIDENCE.md`。未打开真实串口、未执行厂家请求。

## 结束与取消

- `Worker.finished: Arc<AtomicBool>`已公开；UI使用`load(Ordering::Acquire)`，等true再关闭。run的外层Completion守卫在run已退出且Session/Bus已drop后Release存true；正常Shutdown、发送方断开、unwind都走该守卫。位置worker.rs:102。
- cancel置true时停止sequence、feedback poll、parameter poll、communication；每个后台活动开始前再次检查。未执行的设备命令直接返回Cancelled，Close/Stop/Communication(false)/ClearStatistics/Shutdown仍可处理。不会在操作返回后额外发背景读取，再等待排队Shutdown。位置worker.rs:156、:164。
- 参数单项写入返回后若已取消，跳过额外身份读取和全量回读。已经进入parameters::apply内部的多个写入尚无中途取消API，因此UI必须等finished；不能声明立即中止正在执行的事务。firmware::upload自身保留检查取消与恢复串口设置。

## PWM参数页

正常Page进入1向当前PWM设备debug.torque_switch写0；离开1写1，跳过地址0、非PWM、无设备。重复Page1不重复写。选中设备时若已在参数页，也先写0再启用参数轮询。真实Bus脚本端验证发送字节；切页写失败不开始后台参数轮询。位置worker.rs:171。

依据0x40E8B0→0x408F60(0)、0x408FC0→0x408F60(1)、0x403D10配置地址赋值和0x416070的SC op03。注意离开参数页会按原版重新启用PWM扭矩，属于真实行为；**取消/关闭期间不会自动执行这个写1**，防止取消后启动设备。物理设备验收尚未进行。

## 参数状态与瞬时失败

正常参数轮询恢复100ms基准；失败后200/400/800/1000ms，之后保持1000ms，永不忙等。保留所选设备和旧值；第一条失败发Notice说明旧值过期并重试，重复失败不弹框，成功后发一次恢复Notice并回100ms。只保留瞬时读取错误的选择；mutation失败仍清选择防止用过时身份继续写。

`Event::ParameterStatus(u8)`在成功参数轮询时发出；SC/PWM取Bus.last_status，Modbus从当前profile名为Hardware Error Status或伺服状态的寄存器查值再取低8位。缺失命名寄存器/回读值时不伪造Normal。状态与Event::Parameters分开，UI需单独处理。位置worker.rs:667。

## 在线固件事件

`Event::Firmware(FirmwareImage, String filename, String display)`为新签名，主任务需适配。display保留原版型号identity[3].[4]和设备名、当前固件identity[0].[1]→服务器banben、文件名及本机时区createdDate。日期通过Windows CRT `_localtime64_s`，输出不补零；缺失或非法日期为未知。服务器xinghao另列为服务器型号，明确属于额外展示；末行保留mode/字节数。t/u/y渠道用原版Test/测试固件文字。位置worker.rs:722。

## 验证

11/11 worker测试通过，运行记录`evidence/worker-check/results.txt`；覆盖取消阻断写入/切页、Shutdown与channel断开完成标志、瞬时失败保留选择/退避/不刷屏/恢复、PWM真实协议帧0/1顺序及失败分支、非PWM/无地址无额外写、状态来源、在线身份和元数据格式、原有同步目标/失败选择测试。

复现：从workspace执行`python FD_rust/evidence/worker-check/run.py`。此脚本使用现有release依赖缓存与thin-LTO，不下载依赖、不构建完整UI。最初复用protocol_tests整体遇private成员编译错误，已将脚本串口fixture局部复制进本模块测试；随后补Windows库路径和匹配thin-LTO，最终测试通过。测试没有省略设备协议实现，Bus为实际模块，底层SerialPort为脚本替身。

主任务仍需整程序构建、native事件签名适配、退出等待和同型号真实硬件验收。控制层取消不能回滚已经写到设备的数据。

## 最终接口补充

`Worker.shutdown: Arc<AtomicBool>`为独立持续退出标志，UI以Release设置。run在等待前、接到命令后、execute前后、每类后台活动前用Acquire检查；设为true后不再处理排队Move/Page等指令，也不依赖命令队列还留有Shutdown空间。当前事务返回后直接退出；Session与Bus先drop，外层Completion才设finished=true。退出标志不能由普通queue重置cancel所撤销。

`Command::UpdateCatalog(bool english)`替换无参数版本，execute入口先更新Session.english，再按该语言执行配置更新。主任务可在启动时传当前界面语言；--offline由native控制不发该命令。本次未执行在线更新。

最终13/13 worker测试通过。新增持续shutdown而cancel=false时丢弃已排队Move/Page、无需Shutdown命令也完成退出两项测试。运行证据已更新至worker-check/results.txt；复现命令不变。

## 最终主任务回归修正
取消期间 Page 只同步页面编号并停止后台活动，不执行 PWM 扭矩切换、不重启轮询、不清 cancel。后续用户 Select 使用正确页面。新增回归测试后，完整工程69/69测试通过。
