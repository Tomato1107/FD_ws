# 2026-11-16 串口、搜索状态与闪烁修复

本轮修复范围：默认串口；搜索/刷新 ID 的列表和状态；Rust 绘图中间刷白及整窗合成。用户纠正“刷新失败”为错字，本轮按正常搜索/刷新处理。

## 原版依据

见 search-ui-parity.md / search-ui-raw-evidence.json / port-order-parity.md。原 PE SHA256 8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a。原版串口路径只枚举注册表，没有探测舵机证据；本次唯一 USB 串口优先是满足自动选择需求的实现决策，不能说复现了原版自动探测。多个 USB 串口时保留原枚举倒序，需要用户选择。

## 已实现

- 两版首次启动及下拉刷新优先唯一 USB 串口，本机为 COM5；不硬编码 COM5、CH340 或 VID/PID，不隐式开串口。搜索后才确认舵机 ID。
- 两版搜索只在开始清 ID 表一次，发现设备追加新行。选中设备只更新该行，不重建 ID 表；搜索期间保持列表启用。
- 中英文进度、结束、选中状态及 Modle/Programming 标签与原文字一致。固定完整扫描的显示计数0..253与实际探测253,0..252分别保留。Open/Close不再新增Connected/Disconnected文字。不自动选中第一台。
- 搜索期间点击通过单一 worker 的最新选择槽，在串口交换边界从已识别缓存更新设备和页面；搜索期间不触发运动或参数读写。正常结束按页恢复反馈；取消不恢复背景操作。最后一次探测与 Done 消息之间的点击由 UI 保留并串行补发 Select。
- Rust 图表取消目标 DC 的中间白色 FillRect；正常输出仅一次 StretchBlt。GDI EMF记录由[76,77]变为[77]；失败仍保留白背景 fallback。主窗运行时启用 WS_EX_COMPOSITED，原资源字节不变。按钮、列表和曲线在合成表面完成后呈现。

## 验证边界

完整测试：Rust115；Python127 +27 subtests。测试包含中英文真实隐藏 Win32控件、搜索时启用状态、NM_CLICK重复点击、搜索结束点击竞争、追加行/保留选中、33ms无变化不写控件，以及GDI成帧输出。

构建成功不等于视觉验收。桌面控制服务此前拒绝访问(os error5)，本轮没有可见截图/拖窗视频。WS_EX_COMPOSITED是针对全页闪烁的候选修复，不能宣称已观察到全页闪烁消失。滑块Move的busy/Done仍会改变控制启用状态；串口安全门没有为防闪移除。

搜索的单worker时序与原版多线程时序不同。原版按新旧设备数量决定是否保留内部selected-row；复刻在新搜索开始清当前设备，不保留原版潜在陈旧行索引。该差异明确保留。所有型号、写参数、恢复、校准、升级及厂家服务器仍未完成端到端验收。

成品实物报告：FD_rust/evidence/search-auto-com5-20261116-effective.json、FD_python/evidence/search-auto-com5-final.json。两版默认COM5，实际1000000/NONE/25，均发现ID1 STS3215和ID9 SCS215，原生列表回读一致，结束停止、选中选中ID:1，worker正常关闭；Rust15.475秒，Python15.407秒。Rust构建输出与交付文件SHA256相同；Python从最终交付路径直接运行。它们是成品自身隐藏控件与真实串口的诊断，不是可见桌面验收。

第一份Rust search-auto-com5-20261116.json得到空列表：诊断入口对非编辑型波特率combo使用SetWindowText，没有实际选中1000000。之后改用CB_FINDSTRINGEXACT/CB_SETCURSEL并记录/验证实际控件值，再次扫描通过。初次报告success仅表示诊断流程完成，不表示识别到了舵机；它不作为硬件识别通过证据。普通启动、自检均不会隐式开串口。诊断 --scan-check AUTO 1000000 NEW_REPORT.json 仅读取与搜索；退出关闭串口。


## 2026-11-16 后续纠正：整窗合成导致持续重绘

用户报告Rust闪烁加重后，实际自有显示窗口A/B复现：WS_EX_COMPOSITED开启时500ms主窗267次paint，列表/表头534次；关闭后为0。已撤回该样式，保留必要局部绘制。115项常规测试及1项显式显示窗口测试通过（真实双语模板、三页、搜索、反馈、移动后静止），500ms空闲主窗0次paint且timer10–11次。Python未改。此前“整窗合成候选修复”已失效，不再作为修复措施。见FD_rust/evidence/paint-fix-root-cause.md；用户桌面的目视动态验收仍未完成。
