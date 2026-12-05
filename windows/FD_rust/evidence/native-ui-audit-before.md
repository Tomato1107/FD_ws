# 原生 UI 控件与事件覆盖清单

日期：2026-11-15。只读审查 `src/native.rs`，未使用旧 `app.rs` 判定现状。原版 SHA-256 为 `8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`。本次 Rust 源快照 SHA-256：`ab82aab720b7a3f15a1d4b44bc716ecf2ce7e78f77c5a798bbbc7ea1b90517b3`。父代理持续修改时以此快照为准；修改后需重审对应行。
“已接线”仅表示本地源码存在处理路径；“部分/差异”表示已有代码但已知不同或证据不足；均不等于硬件、原生交互或视觉验收。完整原资源字节与坐标/样式见 `evidence/ui-resources.json`；MFC 49 条绑定见 `evidence/firmware-check/message-maps.json`。
## 页面与附加模板边界

原 PE 共10份 RT_DIALOG：4个应用模板103/129/130/131各有中英文两份；另有30721/2052“新建”（5控件）和30734/2052空模板（0控件），属于MFC通用资源。0x405570明确仅创建103/129/131三子页；0x4083b0创建主130。本次范围内未发现应用调用30721/30734的证据，不能把它们自动当作遗漏产品页，也不能断言任何路径绝不进入。原app map中的57670→0x424363属于帮助入口；Rust无映射，是否对用户可达尚未证明。
没有证据支持第四个“程序列表”业务子页；Program/编程就是RT_DIALOG103参数表。progress和plot是自定义控件类消息表，不是独立弹窗。
## 130 主窗口：全部 17 个控件

中英文模板均由原始字节创建，保留原版文字（含拼写）和布局。无业务ID的组框/标签逐个列出，以资源序号区分。
| 序号 / ID | 类 | 原中文 / 英文 | 矩形 x,y,w,h（DLU） | 当前代码覆盖 |
|---|---|---|---|---|
| 1 / 1010 | SysTabControl32 |  /  | 114,7,402,332 | 已接线：TCN_SELCHANGE→switch_page；3页顺序与停止离开页活动，native.rs:201–225,426–438,1166。 |
| 2 / 1172 | SysListView32 |  /  | 14,159,87,131 | 已接线：2列40/110px、ID/型号；LVN_ITEMCHANGED共用鼠标/键盘选择；native.rs:247,1014,1175。需真实验证选中标记在重绘后保持。 |
| 3 / IDC_STATIC | Button | 通信设置 / Com Settings | 7,7,101,97 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 4 / IDC_STATIC | Button | 舵机搜索 / Servo List | 7,113,101,184 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 5 / IDC_STATIC | Static | 端口号 / Com | 14,23,16,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 6 / IDC_STATIC | Static | 波特率 / BaudR | 14,39,22,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 7 / 1173 | ComboBox |  /  | 48,36,48,30 | 已接线：14项原波特率、默认115200；连接后禁编辑；native.rs:228–239,338,451。 |
| 8 / 1175 | Button | 打开 / Open | 58,84,38,14 | 已接线：Open/Close队列与状态；native.rs:446。 |
| 9 / 1176 | Button | 搜索 / Search | 57,123,38,14 | 已接线：全范围自动搜索/第二次停止；native.rs:466。 |
| 10 / 1178 | Edit |  /  | 14,142,87,12 | 已接线：搜索进度、数量、Notice；原其它文案显示未逐条比较。 |
| 11 / 1174 | ComboBox |  /  | 48,20,48,30 | 部分：启动枚举和读取已接；缺 CBN_DROPDOWN(7)→重新枚举，原0x405d00，native.rs:226,444–495。 |
| 12 / IDC_STATIC | Static | 校验位 / DPaity | 14,55,21,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 13 / 1177 | ComboBox |  /  | 48,52,48,30 | 已接线：NONE/ODD/EVEN，默认NONE，连接后禁编辑。 |
| 14 / 1298 | Edit |  /  | 48,68,48,12 | 部分：默认25ms已接；原EM_LIMITTEXT=3，native未设。 |
| 15 / IDC_STATIC | Static | 超时 / TimeOut | 14,71,29,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 16 / 1180 | ComboBox |  /  | 14,317,87,30 | 部分：写入本应用文件并下次启动生效；缺原系统语言首选、原HKCU/Software/FD/Langu迁移。 |
| 17 / IDC_STATIC | Button | 语言 / Language | 7,303,101,33 | 模板保留：静态标签/组框，不需独立命令处理。 |

## 131 调试页：全部 72 个控件

中英文模板均由原始字节创建，保留原版文字（含拼写）和布局。无业务ID的组框/标签逐个列出，以资源序号区分。
| 序号 / ID | 类 | 原中文 / 英文 | 矩形 x,y,w,h（DLU） | 当前代码覆盖 |
|---|---|---|---|---|
| 1 / 1224 | Button | 普通写 / Write | 7,174,34,10 | 已接线：Normal，初始选中；command:501–510。 |
| 2 / 1223 | Button | 同步写 / Sync Write | 44,174,51,10 | 已接线：Sync；目标来自sync_ids兼容组；非SC禁用。组筛选与原版全条件仍需对照。 |
| 3 / 1222 | Button | 异步写 / Reg Write | 98,174,49,10 | 已接线：Deferred；非SC禁用。 |
| 4 / 1239 | Button | 位置(黑) / Postiton | 346,26,42,10 | 已接线：位置曲线开关，默认开。 |
| 5 / 1240 | Button | 扭力(红) / Torque | 346,37,39,10 | 已接线：扭矩曲线开关，默认开。 |
| 6 / 1241 | Button | 速度(绿) / Speed | 346,48,37,10 | 已接线：速度曲线开关，默认开。 |
| 7 / 1257 | Button | 目标(蓝) / Goal | 346,15,30,10 | 已接线：目标曲线默认隐藏/关，Ctrl+S显示。 |
| 8 / 1105 | msctls_trackbar32 |  /  | 16,192,188,14 | 部分：范围0..4095、初值2047；原0x403a70每次scroll发送，native.rs:1193仅TB_ENDTRACK发送。 |
| 9 / IDC_STATIC | Static | 目标 / Goal | 89,217,15,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 10 / IDC_STATIC | Button | 舵机操作 / Servo Control | 0,158,221,103 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 11 / IDC_STATIC | Static | 扭矩: / Torque: | 324,179,27,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 12 / IDC_STATIC | Static | 加速度 / Acc | 18,217,12,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 13 / IDC_STATIC | Static | 位置: / Position: | 322,209,29,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 14 / IDC_STATIC | Static | 温度: / Tmp: | 256,209,19,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 15 / IDC_STATIC | Static | 电压: / Voltage: | 247,179,28,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 16 / IDC_STATIC | Static | 速度: / Speed: | 329,194,22,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 17 / IDC_STATIC | Button | 舵机反馈 / Servo Feedback | 228,158,171,103 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 18 / 1165 | Static | 25 度 / 25 | 280,209,20,8 | 已接线：温度反馈，初始化0；Event::Feedback。 |
| 19 / 1166 | Static | 7.4V / 7.4V | 280,179,20,8 | 已接线：电压反馈，初始化0.0 V；Event::Feedback保留一位小数。 |
| 20 / 1167 | Static | -1023 / -1023 | 357,179,20,8 | 已接线：扭矩反馈，初始化0。 |
| 21 / 1168 | Static | 4096 / 4096 | 357,209,20,8 | 已接线：位置反馈，初始化0。 |
| 22 / 1077 | Static | -1023 / -1023 | 357,194,20,8 | 已接线：速度反馈，初始化0。 |
| 23 / 1169 | Button | 扭矩输出 / Torque Enable | 152,174,63,10 | 已接线：Torque命令；原始响应/不同设备实际扭矩状态同步待硬件验收。 |
| 24 / 1225 | Button | 异步执行 / Action | 167,213,39,14 | 已接线：Action，非Deferred禁用。 |
| 25 / IDC_STATIC | Static | 目标: / Goal: | 333,224,18,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 26 / 1247 | Static | -2047 / -2047 | 357,224,20,8 | 已接线：目标位置反馈，初始化0。 |
| 27 / 1250 | Static |  /  | 0,0,340,152 | 部分：原Static已GDI子类化、8曲线真实样本；当前调用draw未传设备position_scale给左轴标签；图形像素/比例未原生验收。 |
| 28 / IDC_STATIC | Static | 水平缩放 / ZoomX | 353,113,24,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 29 / 1258 | Edit |  /  | 46,215,33,14 | 已接线：加速度，初值0；原输入上限5字符未设。 |
| 30 / 1259 | Edit |  /  | 119,215,33,14 | 已接线：位置，初值2047；原输入上限6字符未设。 |
| 31 / 1260 | Button | 设置 / Set | 167,236,39,14 | 已接线：Set和Enter→Move。 |
| 32 / 1261 | msctls_trackbar32 |  /  | 341,121,58,10 | 差异：原范围8..64、初值8；native.rs:285为0..100、初值0，传给native_plot的scale语义不匹配。 |
| 33 / IDC_STATIC | Static | 水平位移 / Horizontal | 353,95,34,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 34 / 1262 | msctls_trackbar32 |  /  | 341,103,58,10 | 差异：原范围0..2000、初值0；native.rs:285为0..100，水平移动可达范围缩小。 |
| 35 / IDC_STATIC | Static | 速度 / Speed | 18,238,22,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 36 / 1263 | Edit |  /  | 46,236,33,14 | 已接线：速度输入，初值0；原5字符限制未设。 |
| 37 / IDC_STATIC | Static | 电流: / Current: | 247,194,28,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 38 / 1170 | Static | 4096 / 4096 | 280,194,20,8 | 已接线：电流反馈，初始化0。 |
| 39 / 1267 | Button | 快慢(黄) / GSpeed | 346,4,41,10 | 已接线：GSpeed默认隐藏/关，Ctrl+S显示。 |
| 40 / IDC_STATIC | Static | 移动: / Moving: | 248,224,27,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 41 / 1172 | Static | 0 / 0 | 280,224,20,8 | 已接线：Moving，初始化0；与Err分开。 |
| 42 / IDC_STATIC | Static | 状态: / State: | 253,239,21,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 43 / 1173 | Static | 过压/欠压 过热 过流 过载 / Voltage Heated Current Load | 277,239,95,8 | 部分：正常/十六进制错误码；原0x4045d0/0x4049f0组合Voltage/Heated/Current/Load等故障文字，当前未恢复。 |
| 44 / 1242 | Button | 电流(青) / Current | 346,59,41,10 | 已接线：电流曲线开关，默认关。 |
| 45 / IDC_STATIC | Static | 扭矩 / Torque | 89,238,24,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 46 / 1264 | Edit |  /  | 119,236,33,14 | 已接线：扭矩输入，初值0；原5字符限制未设。 |
| 47 / IDC_STATIC | Button | 自动调试 / Auto debug | 0,267,221,48 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 48 / 1288 | Edit |  /  | 366,130,29,12 | 已接线：Up初值0，EN_CHANGE重绘对称参考线；原5字符限制未设。 |
| 49 / 1289 | Edit |  /  | 366,143,29,12 | 已接线：Low初值0，EN_CHANGE重绘对称参考线；原5字符限制未设。 |
| 50 / IDC_STATIC | Static | 上限 / Up | 345,132,10,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 51 / IDC_STATIC | Static | 下限 / Low | 345,146,14,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 52 / 1243 | Button | 温度(米) / Tmp | 346,70,54,10 | 已接线：温度曲线开关，默认关；数据乘10。 |
| 53 / 1244 | Button | 电压(紫) / Voltage | 346,81,41,10 | 已接线：电压曲线开关，默认关；0.1V原单位曲线。 |
| 54 / 1290 | Edit |  /  | 272,278,41,12 | 已接线：采集成功样本上限=20×秒，0不限，初值0；原5字符限制未设。 |
| 55 / 1291 | Button | 导出 / Export | 360,276,37,14 | 已接线：Export/Stop→Recording追加与停止；用实际反馈raw_csv。 |
| 56 / IDC_STATIC | Static | 时间(秒) / time(s) | 242,280,24,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 57 / IDC_STATIC | Button | 数据分析 / Data analysis | 228,267,171,48 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 58 / 1292 | Edit |  /  | 272,297,41,12 | 已接线：文件名初值record.txt；采集打开时仍可修改文本但已打开句柄保持原路径，原行为需实测。 |
| 59 / IDC_STATIC | Static | 文件:行数 / file:rows | 236,299,30,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 60 / 1293 | Button | 清空 / Empty | 360,295,37,14 | 已接线：真实清文件，增加Yes/No确认，采集中禁用。 |
| 61 / IDC_STATIC | Static | 起启 / Start | 4,280,17,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 62 / 1282 | Edit |  /  | 25,277,30,14 | 已接线：Sweep/Step起点，初值0；原5字符限制未设。 |
| 63 / IDC_STATIC | Static | 结束 / End | 8,300,13,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 64 / 1283 | Edit |  /  | 25,297,30,14 | 已接线：终点初值1023；原5字符限制未设。 |
| 65 / IDC_STATIC | Static | 延时(扫描) / Delay(Sweep) | 60,280,47,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 66 / 1284 | Edit |  /  | 107,277,30,14 | 已接线：Sweep delay初值2500，直接作为ms传入Sequence；原5字符限制未设。 |
| 67 / 1285 | Button | 扫描 / Sweep | 175,276,42,14 | 部分：Sweep启动/停止已接，另模式禁用；native未把启动按钮标题改Stop，只在停止事件恢复Sweep。 |
| 68 / 1287 | Button | 步进 / Setp | 175,296,42,14 | 部分：Step启动/停止已接；native未把启动按钮标题改Stop，只在停止事件恢复Step。 |
| 69 / 1286 | Edit |  /  | 107,297,30,14 | 已接线：步长初值4；原4字符限制未设。 |
| 70 / IDC_STATIC | Static | 步数:延时 / Setp:Delay | 68,300,36,8 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 71 / 1294 | Edit |  /  | 141,297,30,14 | 已接线：Step delay初值20；原4字符限制未设。 |
| 72 / 1295 | Edit |  /  | 316,297,41,12 | 部分：运行中显示累计行数；原启动读取record.txt既有行数，native固定0。 |

## 103 编程/参数页：全部 10 个控件

中英文模板均由原始字节创建，保留原版文字（含拼写）和布局。无业务ID的组框/标签逐个列出，以资源序号区分。
| 序号 / ID | 类 | 原中文 / 英文 | 矩形 x,y,w,h（DLU） | 当前代码覆盖 |
|---|---|---|---|---|
| 1 / 1070 | Button | 保存参数 / Save | 18,8,39,14 | 已接线：参数导出文件对话框，按协议扩展名；完成提示在本页未显示。 |
| 2 / 1067 | Button | 载入参数 / Load | 66,8,39,14 | 已接线：本地文件选择/解析/确认→Import；支持DAT/XDAT/MDAT。 |
| 3 / 1068 | Button | 恢复参数 / Recovery | 162,8,39,14 | 已接线：确认→Restore；原成功/失败专用结果弹窗仅通用错误部分保留。 |
| 4 / 1031 | Edit |  /  | 280,2,120,69 | 部分：显示选中寄存器名称/地址/区域/权限/范围；原配置说明文字/完整描述是否相同未证明。 |
| 5 / 1276 | SysListView32 |  /  | 0,31,274,282 | 差异：原5列Address/Memory/Value/Area/RW，60/160/80/80/80px；native为6列且新增Size，列名宽度均不同；LVN_ITEMCHANGED选择已接。 |
| 6 / 1277 | Edit |  /  | 287,292,51,14 | 已接线：当前行编辑值，r禁止、d由Ctrl+D控制；选择设备后清理。 |
| 7 / 1278 | Button | 保存 / Save | 353,292,35,13 | 部分：Write命令/Enter和权限已接；原EPROM/EPROM1/DEFAULT/INFO显示Save，其余Write，native保持资源Save。 |
| 8 / 1280 | Static | -- / -- | 287,273,89,8 | 已接线：当前寄存器名，初始--。 |
| 9 / 1069 | Button | 在线载入 / Online | 114,8,39,14 | 已接线：OnlineParameters→确认→Import；实际厂商响应未验收。 |
| 10 / 1321 | Button | 中位校准 / Offset | 210,8,39,14 | 已接线：确认→Calibrate；PWM禁用；结果成功弹窗缺失。 |

## 129 升级页：全部 10 个控件

中英文模板均由原始字节创建，保留原版文字（含拼写）和布局。无业务ID的组框/标签逐个列出，以资源序号区分。
| 序号 / ID | 类 | 原中文 / 英文 | 矩形 x,y,w,h（DLU） | 当前代码覆盖 |
|---|---|---|---|---|
| 1 / IDC_STATIC | Button | 固件升级 / Firmware update | 0,164,400,149 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 2 / 1121 | msctls_progress32 |  /  | 7,259,386,12 | 部分：PBM范围0..1000和Progress已接；原自绘0x411810带百分比/自定义文字，native普通进度条无文字。 |
| 3 / 1122 | Button | 打开固件 / Open | 274,281,49,14 | 已接线：文件对话框/HEX BIN FBIN MBIN XBIN；所有扩展默认可见，原HEX由B/R/M激活。 |
| 4 / 1123 | Button | 升级固件 / Upgrade | 336,281,49,14 | 已接线：确认→Upload，busy时设置cancel；但按钮busy仍显示Upgrade，且busy可能属于非升级操作。 |
| 5 / IDC_STATIC | Button | 通信测试 / Communication test | 0,1,396,153 | 模板保留：静态标签/组框，不需独立命令处理。 |
| 6 / 1263 | Edit |  /  | 6,10,286,137 | 已接线：逐设备通信统计文本；内容含ID/us/timeout/kb/s，未逐字对齐原string201。 |
| 7 / 1260 | Button | 测试 / Test | 307,133,34,14 | 已接线：Communication启停与Test/Stop标题；切页后标题复位未在switch_page中找到。 |
| 8 / 1264 | Button | 清除 / Clear | 346,133,34,14 | 已接线：ClearStatistics，保留firmware镜像。 |
| 9 / 1124 | Button | 在线检测 / Online | 212,281,49,14 | 已接线：默认OnlineFirmware空前缀；B/R/M与T/U/Y键在keyboard中接线。 |
| 10 / 1266 | Edit |  /  | 6,186,389,63 | 已接线：固件名/模式/长度和操作状态；原完整元信息/固件版本/型号展示未证明。 |

## 49 条 MFC 显式映射逐条核对

以下保留原消息值和处理地址。通知0xFFFE为NM_CLICK，0xFDD9为TCN_SELCHANGE，0x300为EN_CHANGE。0x114=WM_HSCROLL、0x113=WM_TIMER、0x111=WM_COMMAND、0x4E=WM_NOTIFY。原共享基类和PreTranslateMessage不在这49条中，快捷键另列。
| 类 | 消息/通知 | ID | 原handler | Native覆盖/边界 |
|---|---|---:|---|---|
| debug | 0x114/0x0 | 0 | 0x403a70 | WM_HSCROLL已接；位置滑块发送时点不同 |
| debug | 0x111/0x0 | 1169 | 0x402160 | 已接线：Torque命令；原始响应/不同设备实际扭矩状态同步待硬件验收。 |
| debug | 0x111/0x0 | 1224 | 0x401010 | 已接线：Normal，初始选中；command:501–510。 |
| debug | 0x111/0x0 | 1223 | 0x401040 | 已接线：Sync；目标来自sync_ids兼容组；非SC禁用。组筛选与原版全条件仍需对照。 |
| debug | 0x111/0x0 | 1222 | 0x401070 | 已接线：Deferred；非SC禁用。 |
| debug | 0x111/0x0 | 1225 | 0x4010a0 | 已接线：Action，非Deferred禁用。 |
| debug | 0x111/0x0 | 1239 | 0x4018a0 | 已接线：位置曲线开关，默认开。 |
| debug | 0x111/0x0 | 1240 | 0x401900 | 已接线：扭矩曲线开关，默认开。 |
| debug | 0x111/0x0 | 1241 | 0x401960 | 已接线：速度曲线开关，默认开。 |
| debug | 0x111/0x0 | 1242 | 0x4019c0 | 已接线：电流曲线开关，默认关。 |
| debug | 0x111/0x0 | 1257 | 0x401a20 | 已接线：目标曲线默认隐藏/关，Ctrl+S显示。 |
| debug | 0x111/0x0 | 1267 | 0x401a80 | 已接线：GSpeed默认隐藏/关，Ctrl+S显示。 |
| debug | 0x111/0x0 | 1243 | 0x401ae0 | 已接线：温度曲线开关，默认关；数据乘10。 |
| debug | 0x111/0x0 | 1244 | 0x401b40 | 已接线：电压曲线开关，默认关；0.1V原单位曲线。 |
| debug | 0x111/0x0 | 1260 | 0x402560 | 已接线：Set和Enter→Move。 |
| debug | 0x111/0x0 | 1285 | 0x4030b0 | 部分：Sweep启动/停止已接，另模式禁用；native未把启动按钮标题改Stop，只在停止事件恢复Sweep。 |
| debug | 0x111/0x0 | 1287 | 0x4027a0 | 部分：Step启动/停止已接；native未把启动按钮标题改Stop，只在停止事件恢复Step。 |
| debug | 0x113/0x0 | 0 | 0x4029e0 | worker序列计时替代窗口WM_TIMER；本机主timer仅drain事件 |
| debug | 0x111/0x300 | 1288 | 0x402c10 | 已接线：Up初值0，EN_CHANGE重绘对称参考线；原5字符限制未设。 |
| debug | 0x111/0x300 | 1289 | 0x402d10 | 已接线：Low初值0，EN_CHANGE重绘对称参考线；原5字符限制未设。 |
| debug | 0x111/0x0 | 1291 | 0x403ff0 | 已接线：Export/Stop→Recording追加与停止；用实际反馈raw_csv。 |
| debug | 0x111/0x0 | 1293 | 0x404290 | 已接线：真实清文件，增加Yes/No确认，采集中禁用。 |
| main | 0x4e/0xfdd9 | 1010 | 0x405a40 | switch_page/TCN_SELCHANGE |
| main | 0x10/0x0 | 0 | 0x405b20 | WM_CLOSE，新增busy确认 |
| main | 0x111/0x0 | 1176 | 0x407190 | command Scan/Cancel |
| main | 0x111/0x0 | 1175 | 0x406500 | command Open/Close |
| main | 0x4e/0xfffe | 1172 | 0x407240 | LVN_ITEMCHANGED替代NM_CLICK，兼顾键盘；原生未验收 |
| main | 0x111/0x7 | 1174 | 0x405d00 | 缺CBN_DROPDOWN刷新 |
| main | 0x111/0x1 | 1180 | 0x407e10 | command Language；存储位置改变 |
| app | 0x111/0x0 | 57670 | 0x424363 | 无映射；通用MFC Help，产品可达性未证实 |
| parameters | 0x114/0x0 | 0 | 0x408cd0 | MFC基类scroll转发，原handler是thunk；模板内控件自行处理滚动 |
| parameters | 0x111/0x0 | 1068 | 0x409bb0 | 已接线：确认→Restore；原成功/失败专用结果弹窗仅通用错误部分保留。 |
| parameters | 0x111/0x0 | 1069 | 0x40d1d0 | 已接线：OnlineParameters→确认→Import；实际厂商响应未验收。 |
| parameters | 0x111/0x0 | 1070 | 0x40cd30 | 已接线：参数导出文件对话框，按协议扩展名；完成提示在本页未显示。 |
| parameters | 0x111/0x0 | 1067 | 0x40c350 | 已接线：本地文件选择/解析/确认→Import；支持DAT/XDAT/MDAT。 |
| parameters | 0x4e/0xfffe | 1276 | 0x40b7c0 | 差异：原5列Address/Memory/Value/Area/RW，60/160/80/80/80px；native为6列且新增Size，列名宽度均不同；LVN_ITEMCHANGED选择已接。 |
| parameters | 0x111/0x0 | 1278 | 0x40bc00 | 部分：Write命令/Enter和权限已接；原EPROM/EPROM1/DEFAULT/INFO显示Save，其余Write，native保持资源Save。 |
| parameters | 0x111/0x0 | 1321 | 0x40a5a0 | 已接线：确认→Calibrate；PWM禁用；结果成功弹窗缺失。 |
| firmware | 0x111/0x0 | 1122 | 0x40ef30 | 已接线：文件对话框/HEX BIN FBIN MBIN XBIN；所有扩展默认可见，原HEX由B/R/M激活。 |
| firmware | 0x111/0x0 | 1123 | 0x40edd0 | 已接线：确认→Upload，busy时设置cancel；但按钮busy仍显示Upgrade，且busy可能属于非升级操作。 |
| firmware | 0x111/0x0 | 1260 | 0x410fd0 | 已接线：Communication启停与Test/Stop标题；切页后标题复位未在switch_page中找到。 |
| firmware | 0x111/0x0 | 1264 | 0x40ee00 | 已接线：ClearStatistics，保留firmware镜像。 |
| firmware | 0x111/0x0 | 1124 | 0x410a60 | 已接线：默认OnlineFirmware空前缀；B/R/M与T/U/Y键在keyboard中接线。 |
| progress | 0x14/0x0 | 0 | 0x4110e0 | 普通msctls_progress32默认处理；未复刻原百分比/自定义文本绘制和Get/SetText接口 |
| progress | 0xf/0x0 | 0 | 0x411810 | 普通msctls_progress32默认处理；未复刻原百分比/自定义文本绘制和Get/SetText接口 |
| progress | 0x5/0x0 | 0 | 0x411140 | 普通msctls_progress32默认处理；未复刻原百分比/自定义文本绘制和Get/SetText接口 |
| progress | 0xc/0x0 | 0 | 0x411b90 | 普通msctls_progress32默认处理；未复刻原百分比/自定义文本绘制和Get/SetText接口 |
| progress | 0xd/0x0 | 0 | 0x411210 | 普通msctls_progress32默认处理；未复刻原百分比/自定义文本绘制和Get/SetText接口 |
| plot | 0xf/0x0 | 0 | 0x4143e0 | plot_proc WM_PAINT→native_plot；图形像素与不同position_scale待验收 |

## 快捷键、输入和生命周期

| 入口 | 原证据 | Native状态 |
|---|---|---|
| 调试Ctrl+S | 0x403000 | 显示Goal/GSpeed，未错误绑定保存 |
| 调试Enter/Shift+Enter | 0x403000 | 未按Shift且Set启用时发送；焦点在其它输入/按钮时行为需原生比对 |
| 参数Ctrl+B | 0x40dc60→0x40a3b0 | Backup已接线；成功后用户可见结果缺失 |
| 参数Ctrl+D | 0x40dc60 | allow_defaults开关及r/d权限已接线；无可见开关状态提示（原隐藏行为） |
| 参数Enter/↑/↓ | 0x40dc60 | Enter检查按钮enable；列表原生选择通知共用select_register；尚未真人按键验证 |
| 固件B/R/M | 0x410a70 | 改HEX模式；默认文件过滤已包含HEX，与原初始隐藏方式不同 |
| 固件T/U/Y | 0x410a70 | 在线前缀已接线；Edit输入焦点不触发网络 |
| 主Ctrl+N/Ctrl+M | 0x4079b0 | Local源/当前目录复制进缓存已接线；成功提示被Done路径忽略 |
| 搜索/切页停止活动 | 0x407190/0x405a40 | clear_device/switch_page/worker::Page已接；显示按钮标题、选中状态需要原生验收 |
| 连接后锁端口设置 | 0x406500 | 波特率、端口、校验、超时disabled已接线 |

## 运行期默认值、列表与确定差异

| 项目 | 原版事实 | 当前Native状态 |
|---|---|---|
| 主窗口/子页 | 0x405570：3页、子页在tab内y=30px | 已保留；主标题增加Rust，未把变体标成原发行版 |
| 串口 | 14波特率项；115200/NONE/25ms；timeout最多3字符 | 值相同，字符限制缺失 |
| 端口热插拔 | 1174 CBN_DROPDOWN→0x405d00，重枚举并选0 | 只启动枚举，运行中插入USB串口不会自动出现在下拉 |
| 主设备列表 | ID/Model，40/110px；grid+fullrowselect | 相同列数宽度；中英文精确标题需与资源字符串对照 |
| 编程列表 | 0x409ab0：Address、Memory、Value、Area、R/W；60/160/80/80/80px；中文地址/内存/数值/存储区域/读写 | 目前6列Address/Name/Value/Size/Region/Access；需恢复原5列，Size可放详情 |
| 位置/加速度/速度/扭矩 | 2047/0/0/0；位置滑块0..4095 | 值相同；选择设备时按position_scale改变范围；其它型号初值仍需设备对照 |
| 曲线默认 | Pos/Torque/Speed开，其余关；Goal/GSpeed隐藏 | 相同 |
| ZoomX/Horizontal | 0x404f80：1261=8..64，默认8；1262=0..2000，默认0 | 当前两者0..100，默认0；会改变曲线默认和可达范围 |
| 曲线位置缩放 | 原图形左轴随device位置倍率变化 | 样本已乘倍率；draw调用没有给新版draw_with_position_scale传倍率，左轴仍默认比例1 |
| 自动运动 | start0/end1023/sweep2500/step4/step-delay20 | 初值相同；启动按钮没有显示Stop（停止动作存在） |
| 采集 | 时间0、record.txt；启动时读取已有文件行数 | 时间/文件名相同；初始行数固定0，直到运行/停止才更新 |
| 输入长度 | 0x404f80：acc/speed/torque/start/end/sweep/up/low/time=5，position=6，step/step-delay=4 | native没有EM_LIMITTEXT；非数字/溢出由Rust解析拒绝，这是不同输入体验 |
| 语言缺省 | 0x4083b0：无注册表值时系统2052用中文，否则英文 | native无自身文件时恒中文；未读原HKCU值。文件存储是实现选择，未完成迁移 |
| 在线配置启动 | 0x4083b0→0x417500依次查询三类；失败影响offline标题 | native未调UpdateCatalog，worker仅提供未被此UI调用命令。必须补启动查询/状态或明确功能缺失 |
| 设备故障文本 | 0x4045d0/0x4049f0按bit1/4/8/0x20/2组合故障文字 | native仅Normal/0xNN，丢失可读故障分类 |
| 参数Save/Write | 0x40b7c0：EPROM/EPROM1/DEFAULT/INFO叫Save，其余Write | native1278保持资源Save |
| 进度条 | 0x411810自绘两种颜色、百分比或自定义文字；WM_SETTEXT/GETTEXT自处理 | native仅普通progress position，无百分比文字；不是独立弹窗遗漏 |

## 弹窗与文件选择覆盖

| 弹窗类别 | 原证据与语义 | Native状态 |
|---|---|---|
| 参数导出/导入文件选择 | 0x40cd30/0x40c350：CFileDialog，DAT/XDAT/MDAT | rfd Win32原生选择已接；操作完成信息缺失 |
| 固件文件选择 | 0x40ef30：CFileDialog；HEX模式由快捷键扩展 | rfd已接，默认全部扩展可见；过滤器差异已记录 |
| 恢复、内部备份、中位校准结果 | 0x409bb0/0x40a3b0/0x40a5a0均有成功和失败MessageBox | native错误统一MB_ICONERROR；成功Done在参数页不显示，因此用户无成功确认 |
| 单参数校验/保存结果 | 0x40bc00：范围错误、总线ID冲突、保存失败/成功，使用对应图标 | 底层参数校验已接，但成功提示缺失；标题统一FD Rust |
| 参数本地/在线载入结果 | 0x40c350/0x40d1d0：不匹配、载入成功/失败、无服务器响应 | native确认+通用错误已接；成功结果在参数页忽略 |
| 在线固件结果 | 0x40fa80：无固件、无响应、检测成功和返回元信息 | native通用错误/文件名+长度；banben/xinghao元数据展示未覆盖 |
| 升级失败 | 0x40ec00：Firmware upgrade failed错误框 | native通用错误框已接；成功传输信息写1266 |
| 配置源切换提示 | 0x4079b0：“Import local/offline setup file!” | Ctrl+N/M动作已接；成功Done仅固件页显示，主/调试/参数页缺反馈 |
| Rust新增确认 | 原资源不含这些独立模板 | Import、Restore、Calibrate、Upload、Empty、busy Close的Yes/No确认属于明示实现差异，不是原资源保真证据 |
| 通用MFC New/Help | RT_DIALOG30721/30734和app map57670 | 未证明对本程序用户可达；未在native新建猜测性业务页 |

## 当前源代码特有的集成边界

Event::IdChanged会删除旧设备行，后续Event::Device不会补新行（只更新selected），因此改ID后列表可能失去该设备而sync_ids也不再包含它。参数页在线载入在Event::ParameterFile中手动设busy=false并发送Import，但原OnlineParameters随后发出的Done会再次设busy=false；Import仍在worker执行时UI可能显示空闲。关闭窗口发送Shutdown但不等待worker结束；完整的取消/刷写后恢复状态尚无运行期证据。这些是Native集成问题，应单独检查，不能由资源字节一致推导正确。

## 证据与验收状态

用户原始图片已逐字节复制：`evidence/ui-reference/original-debug.png`、`rust-before.png`；源路径、SHA-256和长度见`copies.json`。图片是用户提供的原版与此前Rust界面对照，不是本次新原生UI截图；未重采样、编辑或冒充当前验收。

已完成：全部10份原对话框库存边界、8份应用模板/109个每语言控件（218条）、49条MFC显式映射、关键PreTranslateMessage入口、运行默认值/列表列/弹窗类别的静态清单。仍未完成：当前原生窗口逐控件鼠标/键盘、不同DPI字体几何、同硬件串口动作/超时/取消、所有型号固件参数以及厂商服务器实时对照。不能标记“完整复刻验收通过”。


## 同轮追加复核

主代理在报告生成后继续修改 native.rs。2026-11-15 15:50 源码已改为调用 draw_with_position_scale 并传入设备倍率，因此上表中“左轴标签未传倍率”已解决。其它标记应按报告原快照逐项复核，不能仅凭文档总数宣布兼容。
