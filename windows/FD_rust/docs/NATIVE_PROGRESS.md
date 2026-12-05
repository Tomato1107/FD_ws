# 升级页原生进度条

`src/native_progress.rs` 复刻 `CTextProgressCtrl` 的客户区绘制。公开 API：

```rust
pub unsafe fn draw(hdc: HDC, rect: RECT, done: usize, total: usize);
```

父界面在原有控件 **1121** 的 WM_PAINT 中执行 BeginPaint、读取 GetClientRect、调用 draw、EndPaint。done 和 total 必须使用同一工作量单位，例如已确认字节数与文件总字节数。**初始状态传入 done=0、total=100**，与原版构造函数一致；total=0 时不绘制，与原版空范围判断一致。父界面更新计数后使控件无效以触发重画；无需另建文本 Label。仅截获客户区绘制，其余消息仍交原控件过程处理。

## 证据

原版 `FD.exe` SHA256：`8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`。依据为 `evidence/application-code/functions` 的 REA/IDA 伪代码和 `evidence/ui-resources.json`，不是恢复的原始源码。

| 证据 | 行为 |
|---|---|
| 0x411250 | current=0、step=1、maximum=100、minimum=0、显示文字启用、自定义文字为空。已完成填充色/未完成文字色为 GetSysColor(13)=COLOR_HIGHLIGHT；未完成填充色/已完成文字色为 GetSysColor(5)=COLOR_WINDOW |
| 0x411810 | 只有 minimum < maximum 时绘制；ratio=(current-min)/(max-min)；分割位置=left+int(width×ratio)；先填充两段，再在相同全幅矩形居中绘制两次文字，各以完成/未完成区域裁剪 |
| 0x41199E | 百分比为 int(ratio×100) 后加 `%`，使用截断而非四舍五入。保留浮点边界行为，例如29/100经double乘100在此环境为28% |
| 0x411A25 / 0x411A82 | DrawText flags=37，即 DT_CENTER、DT_VCENTER、DT_SINGLELINE；透明文字背景 |
| 0x411460 / 0x411720 | 创建新兼容内存 DC/位图，完成后 SRCCOPY BitBlt 到目标；不替换内存 DC 默认字体，因此使用 GDI SYSTEM_FONT，而非猜测 Tahoma/Arial |
| 0x411160 | 仅当进度转换后的像素宽度改变时，原版使窗口无效并立即重绘；本模块只绘制，由父界面安排刷新 |
| 0x40FA80 的0x4104B8 / 0x4104C9 | 开始升级时设置范围0..实际工作量，并把 current 置0 |
| RT_DIALOG 控件1121 | class=msctls_progress32，rect_dlu=[7,259,386,12]，style=0x50000000，exstyle=0，无 WS_BORDER / WS_EX_CLIENTEDGE。原版绘制函数无 FrameRect/DrawEdge，因此本模块不新增边框或内缩 |

系统色随 Windows 主题/高对比度设置变化，不能固定写成某一蓝色和纯白色。本实现每次绘制读取当前系统色；原版在构造时捕获。保留原控件非客户区默认处理，运行时若原生类自行提供非客户区边缘，不由本模块覆盖。

## 验证

独立项目 `evidence/native-progress-check/Cargo.toml` 直接引用实际模块。

```powershell
$env:RUSTUP_HOME = (Resolve-Path tools/rust/rustup).Path
$env:CARGO_HOME = (Resolve-Path tools/rust/cargo).Path
$env:Path = "$env:CARGO_HOME/bin;$env:Path"
& tools/rust/cargo/bin/cargo.exe test --manifest-path FD_rust/evidence/native-progress-check/Cargo.toml --offline
```

2026-11-15：**2/2 tests passed**。验证百分比截断、0/100%及超范围处理、真实离屏 GDI 分段填充、文字在两段中反色、客户区边缘不加边框、图外不写入、100次绘制后 DC 字体/画笔/文字色/映射模式恢复、空范围不绘制。

安全差异：done>total 时限制为100%，避免填充越过客户区；空矩形、无效DC或资源分配失败不会继续调用无效资源。usize大值以double计算但不溢出整数乘法。正常操作路径使用原版比例与百分比算法。

范围限制：本 API 只覆盖升级页现有的默认百分比显示，不添加未被此页面调用的通用自定义文案/隐藏文字接口。没有操作桌面、截图或硬件升级；离屏测试不能证明整页像素完全一致或真实设备升级成功。
