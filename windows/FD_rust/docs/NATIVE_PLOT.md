# 原生 GDI 曲线模块

`src/native_plot.rs` 实现 8 路真实采样曲线，不生成演示信号。使用 `windows-sys 0.59` 的 Foundation / Graphics GDI，兼容父窗口的 WM_PAINT、BeginPaint / EndPaint。

## 调用契约

```rust
#[derive(Clone)]
pub struct PlotSample { pub values: [f64; 8] }
pub unsafe fn draw(
    hdc: HDC, rect: RECT, samples: &[PlotSample], enabled: &[bool; 8],
    offset: usize, scale: usize, upper: i32, lower: i32,
);
```

1. `samples` 按旧到新排列。顺序：位置、目标位置、扭矩、速度、电流、温度、电压、目标速度。`enabled` 使用相同顺序。
2. **传入最终绘图坐标值**：位置/目标位置是原始读数乘设备位置比例；其余六路是 `2000 + 2 * 已换算读数`。速度/目标速度先乘设备速度比例再除 10，温度先乘 10，电压先从 V 还原 0.1 V 整数。NaN/Infinity 断开曲线，不补零、不跨缺失数据连线。
3. `offset` 是向右的逻辑位移，单位 0.1 mm；范围 **0..2000，默认 0**，最新数据在右边。`scale` 是每个采样点的逻辑水平间距，范围 **8..64，默认 8**，不是指数或抽样步长。ID 1262 对应 offset，1261 对应 scale。模块不负责限制滑块范围；若调用方传入 scale 0，防御性按 1 处理。
4. `upper` 和 `lower` 分别生成正负对称的一对品红参考线。每个值先截为原版 signed i16；截断后值 0 关闭该组。它们使用右侧坐标，不改变纵轴范围。
5. `rect` 是客户区像素坐标；`hdc` 必须有效且由当前线程独占绘制。模块保存、恢复调用方 DC 状态，恢复和释放自行创建的位图、内存 DC、字体、画笔。不会释放调用方 DC / bitmap。

`draw_with_position_scale(..., position_scale: i32)` 的前 8 个参数与 draw 相同，最后一项只让左侧刻度标签除以设备 `debug.position_scale`，**不重复缩放样本**。默认 draw 使用位置比例 1。位置比例小于 1 防御性按 1 处理。

## 原版绘制流程

目标 SHA256：`8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`。证据是 `evidence/application-code/functions` 中对应地址的 REA / IDA 伪代码；不是恢复的原始 C++ 源码。

| 原版函数 | 已实现行为 |
|---|---|
| 0x413860 | 水平步长 8、底边偏移 25、位置比例 1、其他数值比例 2、默认曲线 mask 7 |
| 0x4132A0 | 客户区矩形用 MM_LOMETRIC 的 DPtoLP 转为 0.1 mm 逻辑尺寸；创建这一尺寸的 MM_TEXT 内存位图；scale_y 以 f32 存储为逻辑高度 / 4400 |
| 0x413BA0 | 新到旧从右向左画线；x = 右边 + offset - age × scale；y = 逻辑高度 - 25 - trunc(value × scale_y)。源位图曲线画笔宽 3 |
| 0x413EB0 | 黑色 PS_DASH 宽 1；水平步长 trunc(scale_y × 400)，左轴每格 400 / 位置比例，右轴每格 200；竖线每 10 × scale；先画横线/文字，再画竖线 |
| 0x413EB0 字体 | Arial，CreatePointFont 的参数是 int(scale_y × 300 × 4) 个十分之一磅，再按内存 DC DPI 换算源位图字号。左右标签用 TextOut，位置分别 x=0 和 width-70，y=当前横线-25；不右对齐 |
| 0x4141E0 | 黑、蓝、红、绿、青、橄榄色、紫、黄。温度 COLORREF=0x008080，即 RGB(128,128,0)。保留原版曲线覆盖顺序 |
| 0x402C10 / 0x402D10 / 0x413D00 | 两组正负参考线；值 0 关闭；右轴值映射为 2000 + 2 × value；源位图画笔宽 5 |
| 0x4143E0 | 将源位图按 HALFTONE StretchBlt 缩小到客户区。原版黑色细虚线缩小后可能呈灰色；不是直接创建灰色画笔 |
| 0x403A70 / 0x413220 / 0x413230 | 两个滑块值直接传给水平步长与平移字段 |

示例：96 dpi 下 595 × 304 px 客户区，源位图约 1574 × 804 px，Arial 字符高度 29 源像素，显示约 11 px；默认竖线间距约 30.24 px。先前临时的 Tahoma / 灰色直接像素绘制方案已经撤换。

## 调试页原版初始值

来源：`0x404F80` 的 `OnInitDialog`。本模块只报告这些值，父界面负责设置。

| 控件 ID | 范围 / 长度限制 | 初始值 / 状态 | 指令地址 |
|---|---|---|---|
| 1261 点间距 | 8..64 | 8 | 0x4050C7 / 0x4050D9 |
| 1262 水平偏移 | 0..2000 | 0 | 0x4050E6 / 0x4050F8 |
| 1105 位置滑块 | 0..4095 | 2047 | 0x404FC7 / 0x404FE2 |
| 1259 目标位置 | 6 字符 | 2047 | 0x4051A0 / 0x4051F2 |
| 1258 / 1263 / 1264 | 5 字符 | 0 | 0x405143..0x40518E |
| 1239 / 1240 / 1241 | 位置 / 扭矩 / 速度曲线 | 勾选 | 0x405210 / 0x40522B / 0x405246 |
| 1257 / 1267 | 目标位置 / 目标速度曲线 | 未勾选 | 0x405261 / 0x40527C |
| 1242 / 1243 / 1244 | 电流 / 温度 / 电压曲线 | Init 未设置勾选，复选框默认未选 | 0x404F80 未修改；构造曲线 mask 为 7 |
| 1224 / 1225 | 反馈选择 / 停止 | 1224 勾选，1225 禁用 | 0x40508C / 0x40509E |
| 1282 / 1283 / 1284 | 各 5 字符 | 0 / 1023 / 2500 | 0x405328 / 0x405334 / 0x405342 |
| 1286 / 1294 | 各 4 字符 | 4 / 20 | 0x405350 / 0x40535E |
| 1288 / 1289 | 各 5 字符 | 均为 0，参考线关闭 | 0x405396..0x4053BA |
| 1290 | 5 字符 | 0 | 0x4053E8 / 0x4053F1 |
| 1292 / 1295 | 采集文件 / 已有行数 | record.txt / 调用0x4148C0读取实际记录行数 | 0x405409 / 0x405449 / 0x405468 |

## 验证与边界

独立验证项目 `evidence/native-plot-check/Cargo.toml` 直接引用实际 `src/native_plot.rs`。

```powershell
$env:RUSTUP_HOME = (Resolve-Path tools/rust/rustup).Path
$env:CARGO_HOME = (Resolve-Path tools/rust/cargo).Path
$env:Path = "$env:CARGO_HOME/bin;$env:Path"
& tools/rust/cargo/bin/cargo.exe test --manifest-path FD_rust/evidence/native-plot-check/Cargo.toml --offline
```

2026-11-15：**4/4 tests passed**，验证坐标/字号/历史窗口、有限/缺失/跨界线段、真实离屏 GDI 的黑网格与 8 路颜色/缺失断线/参考线、HALFTONE 输出及重复绘制 100 次后的 DC 状态恢复与图外不写入。测试夹具使用人工指定采样，只存在 `cfg(test)`；正常 UI 仍只画实际采样。结果是实现测试，不是同场原版截图差分。

保留的安全修正：原版首次 MoveTo 未乘纵轴比例，可能产生右边异常线段；本实现不复制该首点错误。NaN/Infinity 断线，不绘制缺失寄存器的未初始化数据。裁剪后才转 GDI 整数，防止极端值回绕；采样数值不重复截为 i16。零间距/小画布的零网格步长至少按 1，避免无限循环。创建资源失败则不继续使用无效句柄。只遍历屏幕附近的历史样本。

当前任务未操作桌面、未截图、未接串口硬件。字体光栅化仍取决于系统 Arial 与 GDI 设置。不得把离屏测试当作像素级一致或完整设备验收；父 UI 仍需真实窗口对照和硬件联调。
