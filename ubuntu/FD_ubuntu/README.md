# FD Ubuntu 22.04

2026-12-06：最新对齐版可执行文件位于 [../bin/fd-ubuntu](../bin/fd-ubuntu)，本轮检查见 [功能对齐记录](../../FUNCTION_AUDIT_20261206.md)。下面的 0.1.3 deb 和便携安装包属于历史候选，尚未包含本轮修复。

独立的 Ubuntu 22.04 x86_64 舵机调试版本。使用 Rust 实现，不需要 Windows、Wine、Python 或原版 FD.exe。三页为调试、编程、升级，支持中英文、SCServo/PWM/Modbus、曲线与 CSV、参数文件和固件文件。

## 安装

在 Ubuntu 22.04 的安装包目录打开终端：

```bash
sudo apt install ./fd-ubuntu_0.1.3_amd64.deb
fd-ubuntu --offline --language zh
```

也可以解压 `FD-Ubuntu-0.1.3-ubuntu22.04-x86_64.tar.gz`，进入目录执行 `./run.sh --offline --language zh`。便携包需要与 deb 相同的系统库及桌面文件选择服务；缺少依赖时使用 deb 安装。普通安装后应用菜单名称为“FD 舵机调试助手 / FD Ubuntu”。

## 串口

以普通用户运行。Linux 端口通常是 `/dev/ttyUSB0` 或 `/dev/ttyACM0`，也可在端口输入框填写 `/dev/serial/by-id/...`。列表每秒自动刷新，USB 设备优先显示，也可点击底部“刷新串口”。旧路径失效时仅预选唯一的 USB 转接板；多个适配器时请自行选择。选择波特率后打开串口并搜索。

设备拔出时停止通信并清空旧设备状态；重新接好后需要再次点击打开和搜索，不会自动恢复运动。不存在的路径不能打开；能打开串口但搜索不到舵机时，提示检查独立电源、总线转接板、接线、波特率和 ID 范围。[串口恢复验证记录](verification/hotplug/README.md)。

如果提示没有串口权限，运行 `sudo usermod -aG dialout "$USER"`，注销并重新登录，再连接设备。不要以 root 运行整个应用，不要把所有串口改为全局可写。WSL 还需要自行将 USB 设备连接到对应发行版；Windows COM 端口不能直接当作 Linux 端口。

## 系统边界

- Ubuntu 源码仅在 `FD_ubuntu`；Windows 源码继续在 `FD_rust` 和 `FD_python`。Ubuntu 不编译或加载 Win32 窗口、注册表或资源模块。
- 用户设置：`${XDG_CONFIG_HOME:-$HOME/.config}/fd-ubuntu/settings.json`；配置日期同目录 `catalog-dates.json`。
- 型号表缓存：`${XDG_CACHE_HOME:-$HOME/.cache}/fd-ubuntu`。目录权限 0700，写入文件权限 0600。不使用 Windows 缓存或共享 `/tmp/setup*.log`。
- Linux 构建产物默认在 `$HOME/.cache/fd-ubuntu-build/target`，交付程序在 `FD_ubuntu/dist`。与 Windows 构建输出分离。

## 运行与检查

```bash
fd-ubuntu --help
fd-ubuntu --offline --language en
fd-ubuntu --smoke-test /tmp/fd-ui-check-new-directory --language zh
```

默认启动不请求厂家服务。`--offline` 禁止本次所有在线操作。在线固件和配置沿用厂家 HTTP 协议，没有来源签名认证；CRC 不代表可信来源。使用在线内容前自行核对发布来源和型号。参数写入无法回滚，升级、恢复和运动需要可恢复的测试设备。

Linux 界面使用 eframe，布局和中英文标签取自原版 RT_DIALOG 130/131/103/129；系统文件选择使用 Ubuntu 桌面服务并关联主窗口。字体、窗口边框和文件选择框由 Linux 绘制，与 Windows GDI 存在外观差异。现有协议证据和自动测试不能代替真实 Linux USB 驱动、实物运动、刷机、断线恢复、全部型号和厂家服务验收。

## 从源码构建

在 Ubuntu 22.04 安装 Rust 1.91.1（含 rustfmt/clippy）和开发库：

```bash
sudo apt install build-essential pkg-config libudev-dev libgtk-3-dev libx11-dev libxkbcommon-dev libwayland-dev libgl1-mesa-dev fonts-noto-cjk
bash build.sh check
bash build.sh build
bash packaging/package.sh
```

依赖版本固定在 `Cargo.lock`；构建不依赖 Windows 源码路径。`verification/` 的脚本和 `examples/` 仅供本地对照，不参与运行。不要将内部重建版本作为原厂正式发布版本分发。

