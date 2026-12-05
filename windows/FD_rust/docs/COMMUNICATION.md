# 通信测试复刻证据

`src/communication.rs`实现固件页的分组通信测试单步，不复用调试反馈采样。原版证据为`evidence/application-code/functions/0x410D60.c`、`0x410B90.c`、`0x410C80.c`和`0x40FA50.c`。

## 分组与读取

原版比较设备记录的固件主版本、型号主版本和字节序，不比较次版本。每个兼容设备都使用**当前选中设备**的配置范围。SC/PWM读该起始地址与完整长度；Modbus固定读地址256、10个寄存器。此测试没有调试反馈显示路径的17字节上限。

`test_step(bus, selected, device, stats)`实现上述语义；`probe(bus, device, stats)`是单设备便捷入口。调用方保留每ID独立的Stats，设置串口协议、轮流调用兼容成员并处理取消。一台设备返回错误后必须继续下一台；函数已更新该设备失败统计。兼容性/配置校验失败发生在I/O前，不计入读取次数。原版按选中协议测试整个兼容组，并不按候选记录另行切协议。

## 统计

原版每次成功显示ID、微秒耗时、该ID累计失败数、速率；失败时递增失败数、显示速率0。每轮替换输出文本（0x40FA50），没有滚动累积所有历史行，也没有平均/最大/最小值。

速率保留0x410B90的计算：

```text
kbit/s = floor(8,000,000 × (selected_feedback_count + 14) / elapsed_us) / 1000
```

即使Modbus实际固定读10寄存器，原版仍将配置长度+14用于公式。它是原版的名义估算，不能标为真实线速、kb/s字节速率或串口利用率。Rust用u128避免乘法溢出；微秒计时结果0时用分母1，避免原版除0。

Stats另增加成功次数和所有读取（含失败）的运行平均耗时，属于明确新增统计；原版耗时显示应使用last_us。Clear通过替换为`Stats::default()`清除全部统计。

## 验证

5项测试通过，覆盖统计、整数截断、0微秒、分组、选中设备范围、Modbus固定读取、超时后继续下一成员、无效输入不发I/O。`evidence/communication-check/check.rs`引用实际源码，使用脚本Bus替身；未访问串口、硬件或厂家网络，也不属于原始机器码执行对照。

复现（从workspace目录执行）：

```powershell
$env:RUSTUP_HOME = (Resolve-Path tools/rust/rustup).Path
$env:CARGO_HOME = (Resolve-Path tools/rust/cargo).Path
& tools/rust/cargo/bin/rustc.exe --edition 2021 --test FD_rust/evidence/communication-check/check.rs -o FD_rust/evidence/communication-check/check.exe
& FD_rust/evidence/communication-check/check.exe
```

主程序需注册模块，并接入分组调度和界面。完整编译与实际设备分组验收由主任务完成。
