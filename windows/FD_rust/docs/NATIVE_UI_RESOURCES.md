# 原版 Win32 界面资源

来源为用户指定的 FD1985-250729/FD.exe 1.9.8.5，SHA-256：
`8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`。
提取仅解析 PE，不执行原版程序。

## 资源接口

| 对话框 ID | 用途 | 对话框尺寸（DLU） | 每种语言控件数 | 原始 style |
|---|---|---|---:|---|
| 103 | 参数页 | 400 × 315 | 10 | 0x40000040 |
| 129 | 固件页 | 400 × 313 | 10 | 0x40080044 |
| 130 | 主窗口 | 523 × 344 | 17 | 0x90CA00C4 |
| 131 | 调试页 | 399 × 315 | 72 | 0x40080040 |

每张表都保留英文 1033、中文 2052 两种语言，文件名为 `assets/dialog_{id}_{language}.bin`。8 张表均为 DLGTEMPLATEEX，字体均为 **Tahoma 10pt、weight 400、italic 0、charset 0**。表内尺寸为对话框单位，不能直接当像素。完整控件 ID、class（包含原始 ordinal）、文字、rect_dlu、style、exstyle、help_id、文件偏移和 SHA-256 位于 `evidence/ui-resources.json`。

加载方用 include_bytes! 读取对应文件，再交给 CreateDialogIndirectParamW。Win32 要求模板地址按 DWORD 对齐；include_bytes! 本身没有此对齐保证，加载方应复制到至少 4 字节对齐的缓冲区或用对齐包装器。不要按像素重画资源内按钮，也不要修改其模板后继续声称模板字节一致。运行期文字/列表项/启用状态由 native.rs 按原程序行为填充。

`assets/fd.ico` 由原 RT_GROUP_ICON 187、语言 2052 和 RT_ICON 1 重建。ICO 目录将资源 ID 换成 ICO 文件偏移；3240 字节图像载荷与原版逐字节相同。用 LoadIconW/LoadImageW 读取嵌入资源 **187**。

`assets/app.manifest` 使用原 RT_MANIFEST 1/1033，只把 common-controls 依赖中的 processorArchitecture 从 x86 改为 *。asInvoker、uiAccess=false、Microsoft.Windows.Common-Controls 6.0.0.0 及其余字节保留；未添加 DPI 或管理员权限声明。

## 构建

build.rs 使用标准库调用本机 Windows SDK rc.exe，输出 OUT_DIR/fd.res，并通过 cargo:rustc-link-arg 嵌入。只嵌入图标与 manifest；对话框通过 include_bytes! 编译进代码。未改 Cargo.toml，也未添加依赖。

rc.exe 选择顺序：RC 环境变量、PATH、WindowsSdkDir 或 ProgramFiles(x86) 下已安装的 Windows Kits/10/bin。当前主机使用 Windows SDK 10.0.26100.0。运行项目已有 build.ps1 可设置 MSVC 和 SDK 路径。

## 已完成的静态验证

1. 8 / 8 份对话框与原 PE 资源逐字节相同；解析后 218 / 218 条控件记录一致。
2. ICO 图像载荷逐字节一致；manifest 反向替换 architecture 后与原始资源逐字节一致。
3. build.rs 已用 Rust 1.100.0 编译；rc.exe 编译成功，并将 .res 链接进最小 probe.exe。
4. 重新解析 probe.exe，图标载荷与 manifest 均逐字节一致，资源类型仅有 RT_ICON、RT_GROUP_ICON、RT_MANIFEST；见 evidence/ui-resource-check/result.json。

复核命令：`python FD_rust/evidence/extract_ui_resources.py`。该脚本固定原 EXE 的 SHA-256，源文件变化会中止，重新生成后立即验证字节和解析字段。

## 仍未验证

这些检查证明资源保真和链接正确，不证明运行期尺寸、字体渲染、DPI、控件填充、按钮行为或硬件功能一致。未进行原生 UI 自动化或截图采集。

用户指定的两张截图已用 Node fs 逐字节复制到 evidence/ui-reference/original-debug.png 和 rust-before.png；源路径、长度和 SHA-256 见同目录 copies.json。没有重采样或改写图片，也没有把旧截图作为当前 Rust 原生界面验收。

