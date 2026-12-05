# Rust 持续全页闪烁修正（2026-11-16）

## 已复现的原因

上轮仅给Rust主窗增加的WS_EX_COMPOSITED，在当前原生控件布局中触发持续重绘。Python未加该样式。用户报告“更严重”与本机自有窗口的消息计数一致。

保存的A/B实测paint-loop-before-fix.json：开启composited、非dialog路由时，空闲500ms主窗WM_PAINT267次、WM_ERASEBKGND534次，ID列表各534/267次，表头534/534次；这些窗口仍有未清更新区域。关闭后，不论直接DispatchMessage还是生产IsDialogMessage路径，空闲窗口均不再持续绘制。第一次独立运行亦观测主窗278、列表/表头556次。数值随运行变化，不是固定刷新频率。

因此整窗合成是本次加剧问题的已测根因；不能将本次结论推断为此前每个版本的全部原因。之前的无变化控件setter测试没有覆盖真正WM_PAINT/WM_ERASEBKGND，本次补上此缺口。

## 改动

移除dialog()中给主窗创建副本加WS_EX_COMPOSITED的逻辑；保留之前的控件值去重、worker完成唤醒及图表最终一次贴图。所有原资源字节不变。未改串口、协议、运动参数及Python。

## 验证

115项常规Rust测试通过。另显式执行1项实际显示的自有窗口回归，11.72秒通过：真正中文和英文资源、三页切换及返回、空闲消息循环、搜索进度、连续反馈、测试窗口移动。没有操纵外部用户窗口，没有打开硬件。空闲500ms主窗0次paint/erase、定时器10–11次；反馈仍触发plot WM_PAINT，绘制后没有待处理更新区域。完整日志paint-fix-full-tests.txt与visible-paint-regression.txt；逐窗口计数paint-loop-after-fix.json。测试默认ignore以免常规测试意外弹出界面，已单独运行，不是漏测。

命令：先运行build.ps1 -Test配置编译环境，再cargo test --manifest-path FD_rust/Cargo.toml --release native::tests::visible_paint_settles_on_all_pages -- --ignored --nocapture。

桌面截图服务仍报拒绝访问os error5，未获取用户工作桌面的动态录像。上述是实际创建并显示的自有测试窗口的消息与更新区域验证，不是目视截图验收，不声称所有DPI/主题/用户运行场景均已验证。原版全功能等价与滑块声音等未验收项继续保留。
