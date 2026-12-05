# 原生 UI 控件与事件覆盖清单

日期：2026-11-15。当前只读审查覆盖 `src/native.rs`、`worker.rs`、原生图形与进度模块，原证据来自保留的REA/IDA输出和PE资源。旧审查快照保存在 `evidence/native-ui-audit-before.md`；旧 `build_ui_coverage.py` 包含历史断言，不能用于覆盖本报告。

## 证据分层与当前结论

现有证据不能支持“所有功能已与原版全面验收一致”。已完成静态清单、实现调用链核对、69项测试和进程启动；新界面截图、真人逐项操作、不同DPI、实物总线及服务器端到端对照仍未完成。

| 层次 | 实际证据 | 可下结论 / 不可外推 |
|---|---|---|
| 静态资源与调用链 | 8份应用对话框字节一致；每语言109控件；49条MFC映射；374份应用伪代码及选定汇编 | 资源保留和源码处理路径；不是运行期等价证明。IDA适配器未提供完整函数体范围与间接调用覆盖 |
| 测试与真实控件实例化 | `native-full-tests.txt`：69 passed、0 failed；两语言109个控件；通知、初值、退出；图形与进度离屏GDI | 部分Win32运行测试确已执行；不等于新UI截图或全鼠标键盘验收 |
| 进程启动 | `native-launch.json`：原版及Rust responding；Rust参数 `--offline --language zh`，记录时间 `2026-11-15T16:24:58.8583811+08:00` | 窗口进程存活且响应；不证明所有业务可用，也不代表当前仍在运行 |
| 新UI截图 / 硬件 | screenshot_observed=false；hardware_verified=false；桌面工具拒绝访问os error 5 | 未完成，不以资源相同、测试通过或进程启动代替 |
两个语言实例化均记录客户区915×688、窗口931×727、Tahoma字体height=-13。这是该测试环境的观察值，不代表所有DPI一致。测试创建隐藏窗口、发送原生消息并检查属性，不是完整人工点击流程。
测试具体覆盖全部控件存在和离线启用状态、3个页签切换及WS_VISIBLE、115200/25/2047、缩放范围、5列表头、输入长度、EN_CHANGE重入、BM_CLICK曲线开关、忙时滑块123→456只保留末值及clear_device清理，以及WM_CLOSE等待worker完成再销毁。

## 文件身份

| 文件 / 记录 | SHA-256 |
|---|---|
| 原FD.exe | `8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a` |
| src/native.rs | `52e4beb50bd6dc06a55c08ae1d7a803af7442a21ddc135ec8839f22aa6c2b2d8` |
| src/worker.rs | `68f42d671dbc678d907011a33559b79a5b7648af07f2c83ccc49601bf68e8b38` |
| src/native_plot.rs | `0c02c4e46c586c81fed40e5b567420820ab1a6edcbc2b12c91e19b0569b8c162` |
| src/native_progress.rs | `38de9e8de120b1c1397b18bd847b61fb888d1e9020b1ec0b10a4b26c78c78553` |
| evidence/native-full-tests.txt | `fd41e9b92e8a9ccb8a1950d0cea2094bd7bec2e86ec24f841596856e66056ab3` |
| evidence/native-dialog-check.json | `8babfd6131236d6c3b227534a830a5015f5c77845f8dfa10aa6a34552412c8f1` |
| 当前FD_rust.exe | `c80aa27bd412808f15360354481a27ce36207a903f38353efc3b35a7f0339432` |
| 启动记录中的FD_rust.exe | `c80aa27bd412808f15360354481a27ce36207a903f38353efc3b35a7f0339432` |

源码和二进制哈希各自独立；测试日志未内置源哈希，不把后续修改自动算作已通过该次测试。构建和启动记录有变化时应重新核对。

## 页面与模板边界

原PE共10份RT_DIALOG：103/129/130/131应用模板各中英文两份；30721/2052为通用MFC“新建”5控件，30734/2052为空。0x405570只创建103/129/131三个业务子页，0x4083b0创建主130。无RT_MENU、RT_ACCELERATOR，应用模板menu均为空；未证明通用New/Help对本产品可达。Program/编程就是参数页103，没有证据支持新增第四业务页。
以下“已接线”表示已审核源码调用链。只有明确写出测试的行具有相应运行测试支持；全部硬件效果、全窗视觉和实际键盘流程仍待验收。无业务ID静态控件逐个保留，按资源顺序标识。

## 130 主窗口：全部17个控件

| 序号 / ID | 类 | 原中文 / 英文 | 矩形x,y,w,h（DLU） | 当前覆盖 |
|---|---|---|---|---|
| 1 / 1010 | SysTabControl32 |  /  | 114,7,402,332 | 已接线：TCN_SELCHANGE→switch_page，3页顺序与显示切换；实际隐藏窗口通知测试通过。取消时worker也同步目标页号，保持硬件停止。 |
| 2 / 1172 | SysListView32 |  /  | 14,159,87,131 | 已接线：ID号/ID、型号/Model两列40/110px；LVN_ITEMCHANGED选择设备；改ID后重新加入设备表。render_devices重建时未显式恢复选中高亮。 |
| 3 / IDC_STATIC | Button | 通信设置 / Com Settings | 7,7,101,97 | 原模板保留；静态标签/组框，无独立命令。 |
| 4 / IDC_STATIC | Button | 舵机搜索 / Servo List | 7,113,101,184 | 原模板保留；静态标签/组框，无独立命令。 |
| 5 / IDC_STATIC | Static | 端口号 / Com | 14,23,16,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 6 / IDC_STATIC | Static | 波特率 / BaudR | 14,39,22,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 7 / 1173 | ComboBox |  /  | 48,36,48,30 | 已接线：原14项波特率、默认115200；连接或忙时锁定。 |
| 8 / 1175 | Button | 打开 / Open | 58,84,38,14 | 已接线：Open/Close命令及标题状态。 |
| 9 / 1176 | Button | 搜索 / Search | 57,123,38,14 | 已接线：0..253搜索，先253；搜索中再次点击取消；进度和结果回传。 |
| 10 / 1178 | Edit |  /  | 14,142,87,12 | 已接线：搜索、Notice、Done和关闭等待状态；部分文案新增或双语，与原字符串未逐条一致。 |
| 11 / 1174 | ComboBox |  /  | 48,20,48,30 | 已接线：启动和CBN_DROPDOWN重枚举串口；保留当前选项，原刷新后选第0项。 |
| 12 / IDC_STATIC | Static | 校验位 / DPaity | 14,55,21,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 13 / 1177 | ComboBox |  /  | 48,52,48,30 | 已接线：NONE/ODD/EVEN、默认NONE；连接或忙时锁定。 |
| 14 / 1298 | Edit |  /  | 48,68,48,12 | 已接线：25ms、EM_SETLIMITTEXT=3；解析拒绝非法整数。 |
| 15 / IDC_STATIC | Static | 超时 / TimeOut | 14,71,29,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 16 / 1180 | ComboBox |  /  | 14,317,87,30 | 已接线：自身language.txt优先，其次读原HKCU Software\FD/Langu，再按系统2052判定；选择后下次启动生效，保存位置与原不同。 |
| 17 / IDC_STATIC | Button | 语言 / Language | 7,303,101,33 | 原模板保留；静态标签/组框，无独立命令。 |

## 131 调试页：全部72个控件

| 序号 / ID | 类 | 原中文 / 英文 | 矩形x,y,w,h（DLU） | 当前覆盖 |
|---|---|---|---|---|
| 1 / 1224 | Button | 普通写 / Write | 7,174,34,10 | 已接线：Normal，初始选中。 |
| 2 / 1223 | Button | 同步写 / Sync Write | 44,174,51,10 | 已接线：Sync；筛选SC协议、相同endian/debug配置的已搜索设备；非SC禁用。真实混合型号总线待验证。 |
| 3 / 1222 | Button | 异步写 / Reg Write | 98,174,49,10 | 已接线：Deferred；非SC禁用。 |
| 4 / 1239 | Button | 位置(黑) / Postiton | 346,26,42,10 | 已接线：位置曲线开关，默认开。 |
| 5 / 1240 | Button | 扭力(红) / Torque | 346,37,39,10 | 已接线：扭矩曲线开关，默认开。 |
| 6 / 1241 | Button | 速度(绿) / Speed | 346,48,37,10 | 已接线：速度曲线开关，默认开。 |
| 7 / 1257 | Button | 目标(蓝) / Goal | 346,15,30,10 | 已接线：目标曲线默认隐藏/关，Ctrl+S显示。 |
| 8 / 1105 | msctls_trackbar32 |  /  | 16,192,188,14 | 已接线：0..4095、初值2047，选设备后按位置倍率更新；每次scroll均可发Move；Move忙时滑块保持启用，只保留最新pending_motion，Done后发送；切页/清除设备清理待发值。真实拖动时序待硬件对照。 |
| 9 / IDC_STATIC | Static | 目标 / Goal | 89,217,15,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 10 / IDC_STATIC | Button | 舵机操作 / Servo Control | 0,158,221,103 | 原模板保留；静态标签/组框，无独立命令。 |
| 11 / IDC_STATIC | Static | 扭矩: / Torque: | 324,179,27,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 12 / IDC_STATIC | Static | 加速度 / Acc | 18,217,12,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 13 / IDC_STATIC | Static | 位置: / Position: | 322,209,29,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 14 / IDC_STATIC | Static | 温度: / Tmp: | 256,209,19,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 15 / IDC_STATIC | Static | 电压: / Voltage: | 247,179,28,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 16 / IDC_STATIC | Static | 速度: / Speed: | 329,194,22,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 17 / IDC_STATIC | Button | 舵机反馈 / Servo Feedback | 228,158,171,103 | 原模板保留；静态标签/组框，无独立命令。 |
| 18 / 1165 | Static | 25 度 / 25 | 280,209,20,8 | 已接线：温度反馈，初始0。 |
| 19 / 1166 | Static | 7.4V / 7.4V | 280,179,20,8 | 已接线：电压反馈，初始0.0 V；保留1位小数。 |
| 20 / 1167 | Static | -1023 / -1023 | 357,179,20,8 | 已接线：扭矩反馈，初始0。 |
| 21 / 1168 | Static | 4096 / 4096 | 357,209,20,8 | 已接线：位置反馈，初始0。 |
| 22 / 1077 | Static | -1023 / -1023 | 357,194,20,8 | 已接线：速度反馈，初始0。 |
| 23 / 1169 | Button | 扭矩输出 / Torque Enable | 152,174,63,10 | 已接线：Torque命令、模式及同步组；设备实际输出/状态同步待硬件验证。 |
| 24 / 1225 | Button | 异步执行 / Action | 167,213,39,14 | 已接线：Action；初始disabled，Deferred模式启用。 |
| 25 / IDC_STATIC | Static | 目标: / Goal: | 333,224,18,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 26 / 1247 | Static | -2047 / -2047 | 357,224,20,8 | 已接线：目标反馈，初始0。 |
| 27 / 1250 | Static |  /  | 0,0,340,152 | 已接线：原Static子类WM_PAINT→draw_with_position_scale；8曲线、设备倍率、滚动缩放、参考线；离屏GDI测试通过，整窗视觉未验收。 |
| 28 / IDC_STATIC | Static | 水平缩放 / ZoomX | 353,113,24,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 29 / 1258 | Edit |  /  | 46,215,33,14 | 已接线：加速度0，5字符限制。 |
| 30 / 1259 | Edit |  /  | 119,215,33,14 | 已接线：位置2047，6字符限制。 |
| 31 / 1260 | Button | 设置 / Set | 167,236,39,14 | 已接线：Set及非Shift Enter→Move。 |
| 32 / 1261 | msctls_trackbar32 |  /  | 341,121,58,10 | 已接线：ZoomX 8..64、初值8；实际控件范围测试通过。 |
| 33 / IDC_STATIC | Static | 水平位移 / Horizontal | 353,95,34,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 34 / 1262 | msctls_trackbar32 |  /  | 341,103,58,10 | 已接线：Horizontal 0..2000、初值0；实际控件范围测试通过。 |
| 35 / IDC_STATIC | Static | 速度 / Speed | 18,238,22,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 36 / 1263 | Edit |  /  | 46,236,33,14 | 已接线：速度0，5字符限制。 |
| 37 / IDC_STATIC | Static | 电流: / Current: | 247,194,28,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 38 / 1170 | Static | 4096 / 4096 | 280,194,20,8 | 已接线：电流反馈，初始0。 |
| 39 / 1267 | Button | 快慢(黄) / GSpeed | 346,4,41,10 | 已接线：GSpeed默认隐藏/关，Ctrl+S显示。 |
| 40 / IDC_STATIC | Static | 移动: / Moving: | 248,224,27,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 41 / 1172 | Static | 0 / 0 | 280,224,20,8 | 已接线：Moving反馈，初始0；与故障状态分开。 |
| 42 / IDC_STATIC | Static | 状态: / State: | 253,239,21,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 43 / 1173 | Static | 过压/欠压 过热 过流 过载 / Voltage Heated Current Load | 277,239,95,8 | 已接线：Timeout/Normal及bit1、4、8、32、2故障文字；原顺序与Heat拼写，空格分隔；单元测试通过。 |
| 44 / 1242 | Button | 电流(青) / Current | 346,59,41,10 | 已接线：电流曲线默认关；实际BM_CLICK通知测试通过。 |
| 45 / IDC_STATIC | Static | 扭矩 / Torque | 89,238,24,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 46 / 1264 | Edit |  /  | 119,236,33,14 | 已接线：扭矩0，5字符限制。 |
| 47 / IDC_STATIC | Button | 自动调试 / Auto debug | 0,267,221,48 | 原模板保留；静态标签/组框，无独立命令。 |
| 48 / 1288 | Edit |  /  | 366,130,29,12 | 已接线：Up=0，5字符；EN_CHANGE重绘参考线，重入测试通过。 |
| 49 / 1289 | Edit |  /  | 366,143,29,12 | 已接线：Low=0，5字符；EN_CHANGE重绘参考线。 |
| 50 / IDC_STATIC | Static | 上限 / Up | 345,132,10,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 51 / IDC_STATIC | Static | 下限 / Low | 345,146,14,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 52 / 1243 | Button | 温度(米) / Tmp | 346,70,54,10 | 已接线：温度曲线默认关，数值乘10。 |
| 53 / 1244 | Button | 电压(紫) / Voltage | 346,81,41,10 | 已接线：电压曲线默认关，0.1V单位。 |
| 54 / 1290 | Edit |  /  | 272,278,41,12 | 已接线：时间0、5字符；0不限，成功采样上限=秒数×20。 |
| 55 / 1291 | Button | 导出 / Export | 360,276,37,14 | 已接线：Export/Stop，Recording追加真实raw_csv；错误/切页/换设备时停止采集。 |
| 56 / IDC_STATIC | Static | 时间(秒) / time(s) | 242,280,24,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 57 / IDC_STATIC | Button | 数据分析 / Data analysis | 228,267,171,48 | 原模板保留；静态标签/组框，无独立命令。 |
| 58 / 1292 | Edit |  /  | 272,297,41,12 | 已接线：record.txt；运行中修改文本不改变已打开文件句柄，原运行行为未实测。 |
| 59 / IDC_STATIC | Static | 文件:行数 / file:rows | 236,299,30,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 60 / 1293 | Button | 清空 / Empty | 360,295,37,14 | 已接线：清空当前文件，新增Yes/No确认；采集中禁用。 |
| 61 / IDC_STATIC | Static | 起启 / Start | 4,280,17,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 62 / 1282 | Edit |  /  | 25,277,30,14 | 已接线：起点0，5字符。 |
| 63 / IDC_STATIC | Static | 结束 / End | 8,300,13,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 64 / 1283 | Edit |  /  | 25,297,30,14 | 已接线：终点1023，5字符。 |
| 65 / IDC_STATIC | Static | 延时(扫描) / Delay(Sweep) | 60,280,47,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 66 / 1284 | Edit |  /  | 107,277,30,14 | 已接线：Sweep延时2500ms，5字符。 |
| 67 / 1285 | Button | 扫描 / Sweep | 175,276,42,14 | 已接线：Sweep启动/停止，运行时Stop、另一模式禁用；worker序列计时。 |
| 68 / 1287 | Button | 步进 / Setp | 175,296,42,14 | 已接线：Step启动/停止，运行时Stop，恢复原Setp拼写；worker序列计时。 |
| 69 / 1286 | Edit |  /  | 107,297,30,14 | 已接线：步长4，4字符。 |
| 70 / IDC_STATIC | Static | 步数:延时 / Setp:Delay | 68,300,36,8 | 原模板保留；静态标签/组框，无独立命令。 |
| 71 / 1294 | Edit |  /  | 141,297,30,14 | 已接线：Step延时20ms，4字符。 |
| 72 / 1295 | Edit |  /  | 316,297,41,12 | 已接线：启动统计record.txt既有行数，采集时累计、停止时刷新。 |

## 103 编程/参数页：全部10个控件

| 序号 / ID | 类 | 原中文 / 英文 | 矩形x,y,w,h（DLU） | 当前覆盖 |
|---|---|---|---|---|
| 1 / 1070 | Button | 保存参数 / Save | 18,8,39,14 | 已接线：按协议DAT/XDAT/MDAT导出文件；无预填文件名；完成弹窗已接。原固定默认扩展xdat与rfd规则仍有差异。 |
| 2 / 1067 | Button | 载入参数 / Load | 66,8,39,14 | 已接线：DAT/XDAT/MDAT文件选择、解析、确认、Import及完成弹窗；当前导入过滤器合并三类，原按协议。 |
| 3 / 1068 | Button | 恢复参数 / Recovery | 162,8,39,14 | 已接线：确认→Restore、完成提示；设备清除后重新搜索。 |
| 4 / 1031 | Edit |  /  | 280,2,120,69 | 已接线：Timeout/Normal/逐行故障状态；ParameterStatus接packet flags，Modbus接命名寄存器。失败时新增保留旧值/重试文案。 |
| 5 / 1276 | SysListView32 |  /  | 0,31,274,282 | 已接线：原5列地址/内存/数值/存储区域/读写，对应Address/Memory/Value/Area/R/W；60/160/80/80/80px；5列实例化测试通过。 |
| 6 / 1277 | Edit |  /  | 287,292,51,14 | 已接线：选中寄存器当前值；r禁止，d由Ctrl+D启用；初始disabled。 |
| 7 / 1278 | Button | 保存 / Save | 353,292,35,13 | 已接线：Write/Enter、范围和权限检查；EPROM/EPROM1/DEFAULT/INFO用Save，其余Set。成功写入已接完成弹窗；原文案/标题/图标仍有差异。 |
| 8 / 1280 | Static | -- / -- | 287,273,89,8 | 已接线：当前寄存器名，初始--。 |
| 9 / 1069 | Button | 在线载入 / Online | 114,8,39,14 | 已接线：OnlineParameters→pending_import，等Done后确认再Import，避免先前busy竞态；厂商实时响应待验证。 |
| 10 / 1321 | Button | 中位校准 / Offset | 210,8,39,14 | 已接线：确认→Calibrate、完成弹窗；PWM禁用。 |

## 129 升级页：全部10个控件

| 序号 / ID | 类 | 原中文 / 英文 | 矩形x,y,w,h（DLU） | 当前覆盖 |
|---|---|---|---|---|
| 1 / IDC_STATIC | Button | 固件升级 / Firmware update | 0,164,400,149 | 原模板保留；静态标签/组框，无独立命令。 |
| 2 / 1121 | msctls_progress32 |  /  | 7,259,386,12 | 已接线：原控件子类绘制分区反色百分比，初始0/100，Progress更新；离屏GDI测试通过。通用自定义文本接口未复刻，当前业务是否使用见下文。 |
| 3 / 1122 | Button | 打开固件 / Open | 274,281,49,14 | 已接线：BIN/FBIN/MBIN/XBIN默认，B/R/M后增加HEX过滤；解析并显示文件/模式/长度。 |
| 4 / 1123 | Button | 升级固件 / Upgrade | 336,281,49,14 | 已接线：确认→Upload；只在上传时显示Cancel并可取消；升级期间禁切页，结束恢复。 |
| 5 / IDC_STATIC | Button | 通信测试 / Communication test | 0,1,396,153 | 原模板保留；静态标签/组框，无独立命令。 |
| 6 / 1263 | Edit |  /  | 6,10,286,137 | 已接线：逐设备ID/us/累计Timeout/kb/s统计；单位/累计逻辑已测，原string201完整排版未逐字对齐。 |
| 7 / 1260 | Button | 测试 / Test | 307,133,34,14 | 已接线：通信测试启停、Test/Stop标题；切页后复位。 |
| 8 / 1264 | Button | 清除 / Clear | 346,133,34,14 | 已接线：ClearStatistics清空统计且保留固件。 |
| 9 / 1124 | Button | 在线检测 / Online | 212,281,49,14 | 已接线：OnlineFirmware默认渠道，T/U/Y对应前缀；未选设备显示提示；真实厂商服务器待对照。 |
| 10 / 1266 | Edit |  /  | 6,186,389,63 | 已接线：在线型号/前后版本/文件/本地上传时间四行原格式；缺元数据回退Unknown、附加模式/长度与原有差异；本地文件及错误显示也未逐字对齐。 |

## 49条MFC显式映射逐条核对

0xFFFE=NM_CLICK、0xFDD9=TCN_SELCHANGE、0x300=EN_CHANGE。0x114=WM_HSCROLL、0x113=WM_TIMER、0x111=WM_COMMAND、0x4E=WM_NOTIFY。PreTranslateMessage和继承自框架的行为不包含在这49条中。

| 类 | 消息/通知 | ID | 原handler | 当前覆盖 / 边界 |
|---|---|---:|---|---|
| debug | 0x114/0x0 | 0 | 0x403a70 | 已接线：0..4095、初值2047，选设备后按位置倍率更新；每次scroll均可发Move；Move忙时滑块保持启用，只保留最新pending_motion，Done后发送；切页/清除设备清理待发值。真实拖动时序待硬件对照。 |
| debug | 0x111/0x0 | 1169 | 0x402160 | 已接线：Torque命令、模式及同步组；设备实际输出/状态同步待硬件验证。 |
| debug | 0x111/0x0 | 1224 | 0x401010 | 已接线：Normal，初始选中。 |
| debug | 0x111/0x0 | 1223 | 0x401040 | 已接线：Sync；筛选SC协议、相同endian/debug配置的已搜索设备；非SC禁用。真实混合型号总线待验证。 |
| debug | 0x111/0x0 | 1222 | 0x401070 | 已接线：Deferred；非SC禁用。 |
| debug | 0x111/0x0 | 1225 | 0x4010a0 | 已接线：Action；初始disabled，Deferred模式启用。 |
| debug | 0x111/0x0 | 1239 | 0x4018a0 | 已接线：位置曲线开关，默认开。 |
| debug | 0x111/0x0 | 1240 | 0x401900 | 已接线：扭矩曲线开关，默认开。 |
| debug | 0x111/0x0 | 1241 | 0x401960 | 已接线：速度曲线开关，默认开。 |
| debug | 0x111/0x0 | 1242 | 0x4019c0 | 已接线：电流曲线默认关；实际BM_CLICK通知测试通过。 |
| debug | 0x111/0x0 | 1257 | 0x401a20 | 已接线：目标曲线默认隐藏/关，Ctrl+S显示。 |
| debug | 0x111/0x0 | 1267 | 0x401a80 | 已接线：GSpeed默认隐藏/关，Ctrl+S显示。 |
| debug | 0x111/0x0 | 1243 | 0x401ae0 | 已接线：温度曲线默认关，数值乘10。 |
| debug | 0x111/0x0 | 1244 | 0x401b40 | 已接线：电压曲线默认关，0.1V单位。 |
| debug | 0x111/0x0 | 1260 | 0x402560 | 已接线：Set及非Shift Enter→Move。 |
| debug | 0x111/0x0 | 1285 | 0x4030b0 | 已接线：Sweep启动/停止，运行时Stop、另一模式禁用；worker序列计时。 |
| debug | 0x111/0x0 | 1287 | 0x4027a0 | 已接线：Step启动/停止，运行时Stop，恢复原Setp拼写；worker序列计时。 |
| debug | 0x113/0x0 | 0 | 0x4029e0 | worker序列计时替代WM_TIMER；主窗口33ms timer消费事件，计时/调度与原不同。 |
| debug | 0x111/0x300 | 1288 | 0x402c10 | 已接线：Up=0，5字符；EN_CHANGE重绘参考线，重入测试通过。 |
| debug | 0x111/0x300 | 1289 | 0x402d10 | 已接线：Low=0，5字符；EN_CHANGE重绘参考线。 |
| debug | 0x111/0x0 | 1291 | 0x403ff0 | 已接线：Export/Stop，Recording追加真实raw_csv；错误/切页/换设备时停止采集。 |
| debug | 0x111/0x0 | 1293 | 0x404290 | 已接线：清空当前文件，新增Yes/No确认；采集中禁用。 |
| main | 0x4e/0xfdd9 | 1010 | 0x405a40 | 已接线：TCN_SELCHANGE→switch_page，3页顺序与显示切换；实际隐藏窗口通知测试通过。取消时worker也同步目标页号，保持硬件停止。 |
| main | 0x10/0x0 | 0 | 0x405b20 | WM_CLOSE设置cancel和持久shutdown，等待finished后销毁；隐藏窗口退出测试通过，busy新增确认。 |
| main | 0x111/0x0 | 1176 | 0x407190 | 已接线：0..253搜索，先253；搜索中再次点击取消；进度和结果回传。 |
| main | 0x111/0x0 | 1175 | 0x406500 | 已接线：Open/Close命令及标题状态。 |
| main | 0x4e/0xfffe | 1172 | 0x407240 | 已接线：ID号/ID、型号/Model两列40/110px；LVN_ITEMCHANGED选择设备；改ID后重新加入设备表。render_devices重建时未显式恢复选中高亮。 |
| main | 0x111/0x7 | 1174 | 0x405d00 | 已接线：启动和CBN_DROPDOWN重枚举串口；保留当前选项，原刷新后选第0项。 |
| main | 0x111/0x1 | 1180 | 0x407e10 | 已接线：自身language.txt优先，其次读原HKCU Software\FD/Langu，再按系统2052判定；选择后下次启动生效，保存位置与原不同。 |
| app | 0x111/0x0 | 57670 | 0x424363 | 无业务映射；通用MFC Help，产品可达性未证实，不能标为已复刻或确定遗漏。 |
| parameters | 0x114/0x0 | 0 | 0x408cd0 | 原handler是MFC基类scroll转发thunk；Rust控件自行处理原生滚动，未附加业务操作。 |
| parameters | 0x111/0x0 | 1068 | 0x409bb0 | 已接线：确认→Restore、完成提示；设备清除后重新搜索。 |
| parameters | 0x111/0x0 | 1069 | 0x40d1d0 | 已接线：OnlineParameters→pending_import，等Done后确认再Import，避免先前busy竞态；厂商实时响应待验证。 |
| parameters | 0x111/0x0 | 1070 | 0x40cd30 | 已接线：按协议DAT/XDAT/MDAT导出文件；无预填文件名；完成弹窗已接。原固定默认扩展xdat与rfd规则仍有差异。 |
| parameters | 0x111/0x0 | 1067 | 0x40c350 | 已接线：DAT/XDAT/MDAT文件选择、解析、确认、Import及完成弹窗；当前导入过滤器合并三类，原按协议。 |
| parameters | 0x4e/0xfffe | 1276 | 0x40b7c0 | 已接线：原5列地址/内存/数值/存储区域/读写，对应Address/Memory/Value/Area/R/W；60/160/80/80/80px；5列实例化测试通过。 |
| parameters | 0x111/0x0 | 1278 | 0x40bc00 | 已接线：Write/Enter、范围和权限检查；EPROM/EPROM1/DEFAULT/INFO用Save，其余Set。成功写入已接完成弹窗；原文案/标题/图标仍有差异。 |
| parameters | 0x111/0x0 | 1321 | 0x40a5a0 | 已接线：确认→Calibrate、完成弹窗；PWM禁用。 |
| firmware | 0x111/0x0 | 1122 | 0x40ef30 | 已接线：BIN/FBIN/MBIN/XBIN默认，B/R/M后增加HEX过滤；解析并显示文件/模式/长度。 |
| firmware | 0x111/0x0 | 1123 | 0x40edd0 | 已接线：确认→Upload；只在上传时显示Cancel并可取消；升级期间禁切页，结束恢复。 |
| firmware | 0x111/0x0 | 1260 | 0x410fd0 | 已接线：通信测试启停、Test/Stop标题；切页后复位。 |
| firmware | 0x111/0x0 | 1264 | 0x40ee00 | 已接线：ClearStatistics清空统计且保留固件。 |
| firmware | 0x111/0x0 | 1124 | 0x410a60 | 已接线：OnlineFirmware默认渠道，T/U/Y对应前缀；未选设备显示提示；真实厂商服务器待对照。 |
| progress | 0x14/0x0 | 0 | 0x4110e0 | WM_ERASEBKGND返回1，绘制背景由WM_PAINT双缓冲完成。 |
| progress | 0xf/0x0 | 0 | 0x411810 | WM_PAINT→native_progress::draw，原百分比与分区系统色；离屏GDI测试通过。 |
| progress | 0x5/0x0 | 0 | 0x411140 | 默认控件尺寸处理；绘制读取当前client rect，无原专用缓存重建handler。 |
| progress | 0xc/0x0 | 0 | 0x411b90 | WM_SETTEXT交原控件过程；draw不读取自定义文字，通用接口未复刻；FD业务调用未证实。 |
| progress | 0xd/0x0 | 0 | 0x411210 | WM_GETTEXT交原控件过程；不保证原自定义文字查询语义，FD业务调用未证实。 |
| plot | 0xf/0x0 | 0 | 0x4143e0 | 已接线：原Static子类WM_PAINT→draw_with_position_scale；8曲线、设备倍率、滚动缩放、参考线；离屏GDI测试通过，整窗视觉未验收。 |

## 快捷键、文件对话框与生命周期

| 入口 | 原证据 | 当前状态 / 差异 |
|---|---|---|
| 调试Ctrl+S | 0x403000 | 显示Goal/GSpeed，不绑定保存 |
| 调试Enter/Shift+Enter | 0x403000 | 非Shift Enter且Set启用时发送；实际焦点/键盘逐项未验收 |
| 参数Ctrl+B | 0x40dc60→0x40a3b0 | 内部Backup，成功Done弹窗已接 |
| 参数Ctrl+D | 0x40dc60 | 默认区写权限开关，保留只读与范围校验 |
| 参数Enter/↑/↓ | 0x40dc60 | Enter保存，列表原生选中通知处理；尚未真实按键对照 |
| 固件B/R/M | 0x410a70 | 改HEX模式并启用HEX过滤；默认不显示HEX |
| 固件T/U/Y | 0x410a70 | 对应在线前缀；Edit焦点不触发请求，未选设备显示提示 |
| 主Ctrl+N/Ctrl+M | 0x4079b0 | 本地源/导入目录配置，已接成功弹窗；存储在独立缓存目录 |
| 文件选择 | 0x40cd30/0x40c350/0x40ef30 | rfd原生对话框；当前export空文件名、按协议过滤；import合并DAT/XDAT/MDAT，firmware默认BIN类、按键后HEX；默认后缀/过滤显示与MFC有差异 |
| 关闭 | 0x405b20 | busy确认、独立shutdown、阻止排队写入、等finished后销毁；测试证明空闲worker释放和窗口销毁，不证明设备升级任意阶段取消安全 |

## 已解决的旧报告问题

| 旧问题 | 本次确认的现状 |
|---|---|
| 只有串口启动枚举 | 已有CBN_DROPDOWN重新枚举 |
| 参数六列 / 状态框当详情 | 恢复原五列标题宽度；1031接通信/故障状态 |
| 缺输入长度 / 两个滑块0..100 | 所有列出的原输入长度已设；Zoom8..64、Horizontal0..2000 |
| 图形未传设备倍率 | draw_with_position_scale已传Runtime.position_scale |
| 没有故障文字 / Save不切换 | status_text恢复位顺序和精确标签；Save/Set按region切换 |
| 普通无文字进度条 | 原生子类百分比绘制与系统色双缓冲已接 |
| Sweep/Step/Test/Upgrade不改标题 | 状态标题与结束复位均已接；Upload独立识别并禁切页 |
| 开机采集行数固定0 | 已统计record.txt既有数据行 |
| 不读原语言偏好 / 不检查在线配置 | 已回退原HKCU及系统语言；默认启动UpdateCatalog(en)，--offline显式跳过；失败offline标题及逐文件日志 |
| 改ID丢设备行 | IdChanged删旧行后Device会更新或追加新ID，协议表同步 |
| 在线载入busy竞态 | ParameterFile暂存，消费Done后再确认并queue Import |
| 关闭不等待worker | shutdown独立于满命令队列，finished设于释放Session后；窗口等待完成 |
| 大多数完成提示缺失 | Export/Import/Restore/Calibrate/Write/OnlineFirmware/Backup/ConfigSource/ImportCatalog已加入完成弹窗 |
| 文件对话框无父窗口 | 当前DialogOwner通过raw-window-handle设置主窗口父关系；是否有此新增修改的构建证据以最新日志为准 |

## 本轮最终修复状态与剩余差异

| 项目 | 当前事实 / 验收边界 |
|---|---|
| 取消后切页同步 | 已修复：worker在cancel=true时接收Page并停止所有后台活动，只更新页号，不执行PWM进出动作、不清cancel。新增回归测试验证页号更新及恢复后按目标页轮询；完整真实UI取消→切页→选设备仍未验收 |
| 位置滑块 | 已修复：Move忙时保留最新pending_motion，完成后发送；切页/设备清除时丢弃待发值。Win32测试覆盖123→456仅保留末值及clear_device清理；该测试未执行Done→总线发包全过程，真实拖动时序待硬件验收 |
| 单参数保存 / 在线固件成功提示 | 已修复：Write和OnlineFirmware现已列入completion_popup。成功提示恢复；内容、FD Rust标题和信息图标仍不等同原0x40bc00/0x40fa80逐字文案及warning图标 |
| 错误、超时与恢复 | 参数周期读取失败保留旧值并100..1000ms退避，不反复弹窗；1031显示新增重试说明，恢复后故障状态更新。与原简单Timeout文案/时序不同。程序取消、无效输入和错误弹窗使用Rust新文案/标题/图标 |
| 调度与选择 | worker取代原MFC同步/计时器；主UI33ms消费事件。设备列表重建未显式恢复选中高亮。真实扫描、选中、持续运动/采集时序待对照 |
| 配置与语言 | 独立LOCALAPPDATA/FD_rust缓存和language.txt，先读自身再读原注册表；升级检查保存日志和新增--offline/--language选项。并非原目录/注册表写入规则完全相同 |
| 硬件操作边界 | 严格长度/CRC/地址/范围/协议检查、修改前确认、非SC模式限制、上传匹配检查和取消防护属于明确实现选择；没有真实各型号设备的逐项结果 |
| 在线固件显示 | 正常metadata四行格式已测；缺日期显示Unknown，附加模式/长度；无服务器/无固件的文字和弹窗仍非原版逐字一致。服务器当前返回未端到端对照 |
| 进度控件通用接口 | 百分比业务绘制已覆盖；WM_SETTEXT/GETTEXT自定义文字及通用隐藏文字接口未复刻，未发现当前升级业务调用证据。主题色在每次绘制读取，原构造时缓存 |
| 实物与桌面验收 | 服务器、各协议真实串口、混合型号、参数写入/恢复/校准、实际固件升级、DPI与键盘焦点未全面验证。不能用模拟串口测试替代 |

## Packet status与Page事件专项核对

SC/PWM参数状态取Bus.last_status，即校验通过的应答状态字节；Modbus按当前profile的Hardware Error Status/伺服状态寄存器地址取低字节。worker::parameter_result成功时先发ParameterStatus、再发Parameters；native::drain把前者写1031，后者更新数值。单元测试覆盖SC/PWM不误用硬件错误寄存器，以及Modbus取256而非262。没有发现状态事件丢失绑定；没有实物状态组合验证。

正常Page处理先停止poll/parameter_poll/communication/sequence，记录页号；PWM从非参数页进入参数页写配置扭矩寄存器0，离开写1；重复同页不重复写。非PWM或无该寄存器不写。失败不启动参数轮询，取消时禁止恢复扭矩，但Page仍同步页号并停止后台活动；后续重新选设备按目标页开始。新增第69项测试覆盖页号更新、取消时无轮询、解除取消后目标页轮询；它直接操作Session和Page，并未覆盖真实UI Select调用全过程。

## 截图和原始证据保留

`evidence/ui-reference/original-debug.png`与`rust-before.png`仅是用户提供的原版与旧Rust截图；复制来源、长度和哈希在`copies.json`，不是新原生UI截图。当前没有新界面截图。`native-launch.json`明确记录桌面工具启动失败：`failed to launch codex app-server: 拒绝访问。 (os error 5)`。

`evidence/ui-resources.json`保留8份应用模板原始字节、位置、字体与218控件条目；`firmware-check/message-maps.json`保留49条消息映射；`NATIVE_TEXT_EVIDENCE.md`和`NATIVE_IDLE_STATES.md`保存原文字、状态、离线控件推导来源。`native-full-tests.txt`、`native-dialog-check.json`、`native-launch.json`是不同层次的独立证据，不互相代替。
