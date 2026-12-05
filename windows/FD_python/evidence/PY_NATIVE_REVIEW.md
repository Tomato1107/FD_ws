# Python 原生界面独立审查

审查范围：`native.py`、`win32ui.py`、`graphics.py`，并检查 `worker.py` 调用链、Rust native实现、原版REA导出。审查者没有修改上述产品文件。隐藏真实Win32控件配脚本worker运行；未连接硬件、没有厂商网络调用、没有可见桌面操作或截图验收。

最终状态：本轮确认的6项发现已在父任务修复后复查。当前审查范围没有剩余已确认缺陷；这不等同于完整硬件/桌面验收。Python原生回归7项、worker回归24项，共31项通过；日志见 `native-review-final-tests.txt`。

复现：工作区运行 `python FD_python/evidence/review_native.py`。结果及源码SHA-256见 `native-review-repro.json`。该脚本是观察探针，旧问题修复后仍会报告新状态；不应把历史问题名当作当前失败结论。

## 已修复：[P2] 命令队列满时切页先提交UI

最终复查：Python与Rust均先投递Page。投递失败恢复TCM选中项，保留tab、页面可见性、sequence与testing。`test_full_queue_preserves_visible_page_and_activity`通过；独立探针结果tab=0、sequence=True、未投递。以下记录为修复前问题。

位置：`native.py` 的 `switch_page`、`worker.py` 的 `Worker.post`。UI先清sequence/testing、修改tab和可见页，最后 `put_nowait` 到容量16的队列。长串口读取时定时器可连续投递sequence_update；或长在线请求时用户反复切页，队列可满。post抛Full后本地tab已变，worker没有收到Page，因此旧页轮询/运动继续。`dialog_proc`只显示错误，未回滚。

实际隐藏控件复现：让worker.post抛Full，再切到页1；结果tab=1、sequence=None、posted_commands=[]。原版切页义务来自REA消息表 main TCN_SELCHANGE(-551) 与 `docs/UI_OBLIGATIONS.md` 的页面生命周期：离开页应停止活动。

修复建议：先投递成功再提交UI；失败时恢复Tab控件选中项，或保留最新pending_page并可靠重试。单独改变tab字段不够。测试应同时断言可见页面、TCM_GETCURSEL、worker最终page和运动状态，包含命令队列已满路径。

## 已修复：[P2] 忙碌时停止测试产生额外Done

最终复查：忙碌Stop现在仅设置独立cancel Event/AtomicBool，不再投递communication(False)，因此此路径不再产生额外Done。`test_review_regressions`验证cancel置位且命令列表为空；Session.cancelled/stop_background停止测试。以下JSON与说明是修复前历史证据，不代表当前版本仍存在该触发路径。

位置：`native.py` 1260测试按钮的busy停止分支、`drain` 的done分支、`worker.py` quiet判定。

初始问题（停止按钮仍启用但queue因busy丢弃停止）已被修为直接post communication(False)。该调用不是quiet，worker随后会再发一条done；Native没有命令ID关联，只要收到done就清busy/moving/uploading。若在线查询的done先到、stop的done稍后到，两次drain之间开始新上传，新上传busy会被迟到stop完成事件清除。取消按钮和页面禁用状态随之可能失效。

实际隐藏控件脚本复现见 `native-review-done-race.json`：新upload开始时busy/uploading均True；注入迟到的旧stop完成事件后均False。该脚本模拟worker事件时序，没有执行上传。

修复建议：忙碌停止采用不会生成通用done的独立quiet命令/事件，或仅使用现有取消Event（Session.cancelled会stop_background），或为done增加请求关联。回归测试应强制事件顺序：online done → 新upload开始 → 旧stop完成，并断言upload仍busy且Cancel有效。不要仅以“stop被post”认定修复完整。

## 已修复并重新验证的发现

| 原发现 | 原版证据 / 影响 | 本轮最新复查 |
|---|---|---|
| [P1] 选择无效本地固件后保留旧固件和Upgrade | 0x40EF30在0x40F050清镜像长度；0x40F20B、0x40F322、0x40F0A2禁用Upgrade。旧版Python赋值右侧decode失败时保留A | 无效HEX后firmware=None、name空、Upgrade禁用 |
| [P2] record.txt目录或不可读文件阻止程序启动 | 非关键历史计数在create中read_bytes未捕获，PermissionError导致ready=False；Rust使用读取失败回退 | 临时cwd存在record.txt目录时create成功、ready=True |
| [P2] 手工Set目标后滑块仍是旧值 | 原0x402560在0x4026B2对1105发送TBM_SETPOS | 输入1234按Set后显示1234、滑块1234、发送目标1234 |
| [P2] 忙碌时Stop只改UI、后台继续 | 按钮idle or testing启用，但queue忙碌早退 | 仅置cancel，无额外命令；按钮恢复Test，避免额外Done |

## 其他检查结论与边界

静态检查到所有命令入口有worker处理分支，Ctrl+N/M、Ctrl+S、Ctrl+B/D、Enter、B/R/M、T/U/Y均存在。列表选中由LVN_ITEMCHANGED统一更新；参数r/d权限、5列、状态文本、设备协议变化和滑块末值已有路径。当前关闭流程先设置永久shutdown，再等待finished后DestroyWindow，避免立即结束进程截断串口清理。固件在线开始会清旧候选；本地失败路径现已同步。

Win32指针宽度声明、对话框资源生命周期、常规GDI对象恢复未发现确定的新故障。用真实内存DC对MM_TEXT/LOMETRIC/HIMETRIC/LOENGLISH/ISOTROPIC/ANISOTROPIC映射执行draw_plot后，调用方映射模式均保持。已读取父任务的真实隐藏控件和GDI测试，未把它们当作截图或硬件验收。

未逐键驱动可见桌面、未实际打开并操作系统文件对话框、未验证高DPI多显示器或所有Windows主题。GDI资源耗尽与SetTimer失败没有故障注入；本报告不声称这些异常分支已验证。图像像素与原版逐像素一致尚未建立。
