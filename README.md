# FD_ws

FD 1.9.8.5 原版及三个逆向复刻版本的源码、可执行程序和验证记录。更新日期：2026-12-06。

## 2026-12-06 功能对齐

三版源码已对齐参数编辑校验、扭矩使能读回、同步/异步结果、迟到应答接收、中英文完整配置与位置回绕分段。325 项自动测试、29,104 组参数编码/解码比较通过，详见 [功能与验收记录](FUNCTION_AUDIT_20261206.md) 和 [可重复验证](verification/alignment/README.md)。

**最新可下载的 Ubuntu 程序是 [ubuntu/bin/fd-ubuntu](ubuntu/bin/fd-ubuntu)**，与本轮实际安装、验证的程序一致，构建标识为 `0.1.3-hotplug-20261206`。Windows 两份 EXE 和 `0.1.3-native-candidate` 下的 deb、便携包、源码归档仍是历史版本，未包含本轮修改。Windows 需从最新源码重新构建；旧包的虚拟机验收记录不适用于新版 Ubuntu 程序。

## 版本和可执行文件

| 版本 | 系统 | 可直接下载的程序 | 源码 |
|---|---|---|---|
| 原版 FD 1.9.8.5 | Windows | [FD.exe](windows/FD1985-250729/FD.exe) | 原版仅有发布程序和随附配置 |
| Rust 复刻 | Windows | [FD_rust.exe](windows/FD1985-250729/FD_rust.exe) | [FD_rust](windows/FD_rust/) |
| Python 复刻 | Windows | [FD_python.exe](windows/FD1985-250729/FD_python.exe) | [FD_python](windows/FD_python/) |
| Rust Ubuntu 复刻 0.1.3 对齐版 | Ubuntu 22.04 x86_64 | [fd-ubuntu](ubuntu/bin/fd-ubuntu) | [FD_ubuntu](ubuntu/FD_ubuntu/) |

GitHub 文件页面点击 **Download raw file** 下载程序；也可以克隆整个仓库。Windows Python 单文件 EXE 已包含运行时。Ubuntu 程序不依赖 Windows、Wine 或 Python，系统库及字体依赖请使用下面的 deb 安装。

三个复刻都独立实现，不调用原版 `FD.exe`，也不调用另外两套复刻。独立运行仍需要目标操作系统和系统依赖：Windows Rust 当前 EXE 动态链接 `VCRUNTIME140.dll`，目标 Windows x64 需具备 [Microsoft Visual C++ 2015–2022 x64 运行库](https://aka.ms/vs/17/release/vc_redist.x64.exe)；Python 版已将 Python 运行时和运行库打进单文件。Ubuntu 建议使用 deb 安装所声明的系统库、字体与桌面文件选择服务，裸 ELF 和便携包仍需这些系统依赖。操作设备还需相应串口驱动和访问权限。

## Windows

`windows/FD1985-250729/` 包含原版、两份复刻 EXE 和原随附配置。`windows/FD_rust/`、`windows/FD_python/` 分别维护源码、资源、测试与记录。仅检查复刻界面时可运行：

```powershell
.\windows\FD1985-250729\FD_rust.exe --offline --language zh
.\windows\FD1985-250729\FD_python.exe --offline --language zh
```

Rust 源码可在已安装 Rust MSVC 和 Visual Studio C++ 工具链的 Developer PowerShell 中构建：

```powershell
cargo build --release --locked --manifest-path .\windows\FD_rust\Cargo.toml
```

原留存 `windows/FD_rust/build.ps1` 使用开发机固定工具目录；其他机器使用上面的 Cargo 命令。Python 在 Windows 安装 `windows/FD_python/requirements.txt` 后执行 `windows/FD_python/build.ps1`；留存的 `.spec` 是开发机路径记录，构建脚本会重新生成。

## Ubuntu 22.04

当前对齐版下载 [fd-ubuntu](ubuntu/bin/fd-ubuntu)，赋予执行权限后运行：

```bash
chmod +x ./fd-ubuntu
./fd-ubuntu --offline --language zh
```

以下是 **0.1.3 历史候选包**，可提供系统依赖安装参考，但程序和源码归档不包含 2026-12-06 的对齐修复：

- [deb 安装包](ubuntu/releases/0.1.3-native-candidate/fd-ubuntu_0.1.3_amd64.deb)
- [便携包](ubuntu/releases/0.1.3-native-candidate/FD-Ubuntu-0.1.3-ubuntu22.04-x86_64.tar.gz)
- [源码归档](ubuntu/releases/0.1.3-native-candidate/FD-Ubuntu-0.1.3-source.tar.gz)
- [验收范围](ubuntu/releases/0.1.3-native-candidate/ACCEPTANCE.md) 与 [逐项证据](ubuntu/releases/0.1.3-native-candidate/ACCEPTANCE_MATRIX.md)
- [三页原版对照](ubuntu/releases/0.1.3-native-candidate/GUI_COMPARE.html)（下载后在浏览器打开）

```bash
cd ubuntu/releases/0.1.3-native-candidate
sha256sum -c SHA256SUMS
sudo apt install ./fd-ubuntu_0.1.3_amd64.deb
fd-ubuntu --offline --language zh
```

Ubuntu 源码、设置、缓存和发布包与 Windows 分开。源码构建说明见 [Ubuntu README](ubuntu/FD_ubuntu/README.md)。

## 验证边界

Ubuntu 串口恢复补丁通过 121 项测试（见 [串口验证记录](ubuntu/FD_ubuntu/verification/hotplug/README.md)），此前对齐版通过 115 项测试和本机 Xvfb 中英文实际界面/模拟串口检查；Windows Rust 核心 96 项、Python 可移植测试 114 项通过。Windows Rust 完整 Windows 目标类型检查通过，但 Windows 新 EXE 和原生运行验收未完成。

历史 0.1.3 候选包曾在独立 Ubuntu 22.04.5 GNOME X11 虚拟机实际安装并操作，中英文布局、部分缩放及模拟串口/文件流程有截图和日志，106 项测试通过。新版未在独立 guest 复验。218 项是中英文资源条目，包含标签和容器，不能作为全部功能通过的计数。原版和两份 Windows EXE 的摘要保持不变。

各版均没有获得“与原版完整等价”的结论。Ubuntu 实物 USB、真实运动、物理刷机/恢复、全部型号、厂家服务、Wayland 和其他主机尚未验收。Windows 检查范围见各自 README 和 [复刻对照与未验收项目](windows/FD1985-250729/复刻对照与未验收项目.md)。历史验收结论只对应当时的构建和检查条件。

原版、资源和第三方依赖保留各自的权利与许可；本仓库未将原厂程序声明为自行开发或原厂正式发布的复刻版本。

## 文件校验

四个程序的 SHA-256 见 [SHA256SUMS](SHA256SUMS) 和 [ARTIFACTS.json](ARTIFACTS.json)。Ubuntu 包内另有包摘要及证据摘要。
