# 三平台功能对齐验证 — 2026-12-06

覆盖 Ubuntu Rust、Windows Rust、Windows Python。业务实现仍各自独立；测试驱动复用相同输入以比较实际源码输出。本轮没有接入物理串口。

## 可重复检查

- Ubuntu：在 `ubuntu/FD_ubuntu` 运行 `./build.sh check`、`./build.sh build`。115 项测试通过，fmt 和 Clippy 警告视为错误。
- Windows Rust 可移植核心：在 `windows/FD_rust/verification/core-check` 运行 `cargo test --locked`，96 项测试通过。该项目通过 `#[path]` 编译真正的 Windows 核心源码，不复制业务逻辑。Linux 构建需要 libudev 开发依赖。
- Python：从仓库根目录运行 `python3 verification/alignment/python_portable.py`，114 项 unittest 通过。需要 pyserial。预加载主机串口后端以兼容既有 Windows 枚举模拟；Linux 排除 GetTempPathW 原生测试。Win32、COM 和 GDI 测试仍需 Windows。
- 三版比较：分别在 Ubuntu 项目和 Windows core-check 项目运行 `cargo build --locked --example alignment_snapshot`，然后 `python3 verification/alignment/compare.py <Ubuntu快照程序> <Windows核心快照程序>`。比较三个协议、两种语言的型号、参数定义、权限、范围、控制布局以及 29,104 组数值编码/解码结果。
- Windows Rust 完整目标检查：`cargo check --locked --all-targets --target x86_64-pc-windows-msvc` 已通过。本机用私有 Rust 工具链和 LLVM resource compiler 生成资源；这只是类型检查，未链接或执行新的 EXE。日志保留原有 dead-code 警告。

实际本机 Rust 环境：`CARGO_HOME=~/.local/share/fd-ubuntu-build/cargo`，`RUSTUP_HOME=~/.local/share/fd-ubuntu-build/rustup`，libudev 的 `PKG_CONFIG_PATH=~/.local/share/fd-ubuntu-build/sysroot/usr/lib/x86_64-linux-gnu/pkgconfig`。Linux 和 Windows 核心产物分别位于 `~/.cache/fd-ubuntu-build/target`、`~/.cache/fd-windows-core-build`。Windows 目标检查使用独立 `~/.cache/fd-windows-native-check`。

## GUI 与真实生产 worker

使用本轮最终安装二进制、隔离 XDG 配置、本机 Xvfb `:98`（1280×900）、1180×820 应用窗口。`serial_peer.py` 扩展已有独立 PTY 模拟器，加入指定设备忽略扭矩写、丢弃扭矩读和位置循环。基础模拟器不会导入三版协议实现。

PTY 缺失 modem ioctl 的兼容层来自 `ubuntu/FD_ubuntu/verification/parameter-edit/pty_modem.c`，只给测试进程设置 `LD_PRELOAD`，不加入安装启动器。配置和缓存祖先目录须禁止组/其他用户写。设置测试串口、1 Mbps、100 ms 超时、扫描 1–2、50 ms 轮询。

`gui_cases.py` 使用真实鼠标/键盘操作，须先启动隔离的模拟器与应用，并设置 `FD_ALIGN_BASE`、`FD_TEST_OUTPUT`。它覆盖中文扭矩故障场景；参数和英文后续操作记录见下表。错误面板会改变内容高度，测试坐标须匹配截图，不能盲目复用正常布局坐标。退出前先在界面关闭串口。

| 证据截图 | 本轮最终程序观察 |
| --- | --- |
| 01–03 | 启动、选择设备、普通扭矩写并读回使能 |
| 04 | 模拟拒绝写入，状态保持实际读回，显示不符 |
| 05–06 | 异步写后仍关闭；Action 后使能。模拟器返回可选 ACK，验证迟到应答不会污染读回 |
| 07 | 同步组 ID 1 成功、ID 2 拒绝；报错明确 ID 2 |
| 08 | 写已生效但 ACK 丢失；显示通信错误和实际关闭状态 |
| 09–10 | 读取失败/反馈停止时显示未知状态横线 |
| 11 | 4090、4095、0、5 循环有断点，不连接回绕成尖峰；原始反馈帧保留 |
| 12–14 | 中文参数名称选中，右侧输入草稿保留，保存地址 21=49 |
| 16–19 | 英文完整参数表；255 越界保留设备/草稿，无参数写；改为 50 后回车并回读 |
| 20–22 | 英文普通写确认、异步关闭待执行、Action 后确认关闭 |

最终串口日志中地址 21 的写入只有 `31` 和 `32`（49 和 50）。截图均属于 `result.json` 中的最终二进制；先前发现 Action 应答竞争的候选测试日志留在本机缓存，不作为最终通过证据。

`wire.jsonl.gz` 是完整模拟串口日志，`simulated-state.json` 是最终模拟设备状态。`schema-parity.json`、构建/测试日志、二进制与源码哈希均在 `evidence/`。

## 验收边界

Windows 原生控件的扭矩状态回归测试已加入两版源码，但本机不能运行 Win32，不能称为已通过。Windows EXE 未重建。本轮没有独立 Ubuntu 桌面 guest；按照 `ubuntu/FD_ubuntu/rust/RULES.md`，这部分安装验收仍待完成。模拟设备的使能寄存器回读不能证明实际机械扭矩、N·m 标定、断电持久化或实物升级成功。回绕分段也不证明用户原先的所有杂波都是编码器回绕。
