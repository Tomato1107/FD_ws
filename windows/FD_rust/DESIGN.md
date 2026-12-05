# FD 原生界面复刻

Mode: Operate。视觉和交互以 FD.exe 1.9.8.5 的真实资源、伪代码及用户截图为依据。直接加载原 RT_DIALOG 130 主窗口、131 调试、103 编程、129 升级的中英文 DLGTEMPLATEEX，保留 Tahoma 10pt、原 DLU 坐标、原生控件样式和三页顺序。图表按原 GDI 大位图缩放流程绘制 8 条独立曲线，升级进度条保留百分比与反色文字。

用户截图：evidence/ui-reference/original-debug.png；旧 Rust 对照：rust-before.png。新原生版尚未取得桌面截图或逐控件人工验收。资源字节一致、Win32 实例测试和离屏 GDI 测试均不能代替真实视觉及硬件验证。无设备时保留原启动零值和超时状态，不能称其为实测。
