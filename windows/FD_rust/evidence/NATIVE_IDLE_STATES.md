# 原版离线启动控件状态

目标FD.exe SHA-256：`8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`。本轮只读原PE资源、已保存REA/IDA伪代码与局部汇编；没有驱动UI，没有修改源码。逐控件推导表见`native-idle-controls.json`。

## 结论

原版界面不是“没有选设备就整体置灰”。在正常离线初始化完成、尚未开始搜索/运动/采集的状态，只有以下4个有业务ID的控件处于disabled：

| 页 | 控件 | 初始状态来源 |
|---|---|---|
| 调试131 | 1225 Action/异步执行 | 原资源本为enabled；0x404f80在0x40509e显式EnableWindow(0) |
| 参数103 | 1277单参数编辑框 | 原RT_DIALOG style=0x58810080，含WS_DISABLED=0x08000000 |
| 参数103 | 1278单参数保存 | 原RT_DIALOG style=0x58010000，含WS_DISABLED |
| 升级129 | 1123 Upgrade/升级固件 | 原资源本为enabled；0x40e8f0在0x40e8fd显式禁用对象+116；0x40ee90 DDX_Control(1123)证明对象绑定 |

其余控件资源没有WS_DISABLED；已检查的四个应用OnInitDialog没有将它们禁用。主对话框和子对话框本身也没有WS_DISABLED。1257 Goal与1267 GSpeed没有WS_VISIBLE，因此是**隐藏**，不是disabled。

## 主窗口130

| 控件组 | 离线初始状态 | 证据和行为边界 |
|---|---|---|
| 串口1174、波特率1173、校验1177、超时1298、语言1180 | enabled | 资源无disabled；0x405570初始化值和选项，无禁用调用 |
| Open1175 | enabled，标题Open/打开 | 初始资源；0x406500打开成功后才切换Close并禁用四个通信设置 |
| Search1176 | enabled | 资源、0x405570；0x407190机器码在0x407193检查对象+0xDE8，未打开直接跳0x407234返回，不通过disabled表达 |
| Servo list1172 | enabled，可聚焦但空列表 | Report列初始化、无disabled；无设备时自然无可选行 |
| Tab1010及状态框1178 | enabled | 可离线切页；1178是read-only edit，不等于disabled |

0x406500关闭分支把波特率/串口/校验重新EnableWindow(1)，超时同样按开关状态恢复。Search没有在该函数里按connected做disabled切换。

## 调试页131

| 控件组 | 离线初始状态 | 证据和行为边界 |
|---|---|---|
| Write1224、Sync1223、Reg1222 | enabled；Write选中 | 资源均enabled；0x40508c设Write checked。构造器未选择设备不等于屏蔽模式选择 |
| Action1225 | disabled | 唯一明确初始化禁用；选择Reg模式后独立模式逻辑可再启用 |
| Set1260、位置滑块1105、Torque1169 | enabled | 资源和0x404f80无禁用；Set/滑块最终进入0x401ba0，0x401bbe检查选中ID!= -1才发运动；原未选设备允许编辑并无设备写入 |
| 位置/加速度/速度/扭矩输入 | enabled | 资源和初始化；受字符长度限制，详见NATIVE_UI_COVERAGE.md |
| Sweep1285、Step1287及其输入 | enabled | 资源和初始化；点击Sweep会改变标题、设置timer并禁用Step；动作发送仍有选中状态守卫。不能把“启用按钮”当作必须向未选设备发送命令 |
| Export1291、Empty1293、时间1290、文件1292 | enabled | 资源和初始化；离线也可以打开/创建采集文件，未收到样本不追加数据；Export运行后Empty被禁用，Stop时恢复（0x403ff0） |
| 曲线复选框、缩放/水平滑块1261/1262、Up/Low | enabled | 资源和初始化；位置/扭矩/速度默认选中；Goal/GSpeed默认隐藏但未disabled |
| 反馈静态文本 | enabled | 静态值初始化为0及0.0 V；1173瞬间写Normal，50ms反馈循环在未选ID时改Timeout |

最后一项状态时序已静态闭环：0x404f80末尾调用0x404f50，timeSetEvent(50ms)→0x404df0→0x401490；0x4014be检查this+1600=-1，0x4014cd写资源158 Timeout/通信超时。所以离线稳定截图出现超时符合原版，不能只截取OnInitDialog瞬时Normal作为最终状态。

## 参数页103

| 控件组 | 离线初始状态 | 证据和行为边界 |
|---|---|---|
| Save file1070、Load1067、Recovery1068、Online1069、Offset1321 | enabled | 资源无disabled；0x409ab0只设置列与状态，没有统一disable |
| Register list1276 | enabled但空 | 资源enabled；有grid/fullrowselect，无设备无需置灰 |
| 编辑1277、单项Save1278 | disabled | 资源明确WS_DISABLED；选中合法可写行时0x40b7c0才改变权限 |
| 状态1031、参数名1280 | enabled；分别Timeout、-- | 1031是readonly edit，初始化通信超时；1280原Static -- |

按钮入口内部守卫：Save file0x40cd30检查this[2982]!=0；Load0x40c350同样检查this[2982]；Online0x40d1d0同时要求this[2982]!=0及this[2981]!=-1；Recovery0x409bb0和Offset0x40a5a0检查this[2981]!=-1。Offset还检查不是PWM。这些守卫证明“按钮可点”与“允许执行设备动作”是两层行为，不能因为要保留设备检查而必须把整个离线UI禁用。

## 升级页129

| 控件 | 离线初始状态 | 证据和行为边界 |
|---|---|---|
| Open1122 | enabled | 本地文件选择不要求已选设备；0x40ef30 |
| Upgrade1123 | disabled | 0x40e8f0/0x40ee90；有效文件加载后0x40ef30才决定启用；在线检测成功0x4104d3亦启用 |
| Online1124 | enabled | 资源enabled、init未禁用；0x40fa80在没有选设备时在固件信息框1266显示`Please select the servo!`/中文对应提示并返回，不发请求 |
| Test1260 | enabled | 资源enabled；0x410fd0本身切换测试标志和线程；线程读取连接/设备组条件。不应无条件把offline设置disabled |
| Clear1264 | enabled | 可清空统计，无设备依赖 |
| 输出1263、固件信息1266、Progress1121 | enabled | 输出框read-only；0x40e8f0清空两框；不是disabled |

## 参数保存文件对话框精确配置

证据0x40cd30(0x40ce1b..0x40ce6f)：

| 协议 | 原过滤器完整MFC字符串 |
|---|---|
| PWM（原类型1） | `Servo Files (*.dat)|*.dat||` |
| Modbus（原类型2） | `Servo Files (*.mdat)|*.mdat||` |
| SCServo（其它） | `Servo Files (*.xdat)|*.xdat||` |

CFileDialog参数：bOpenFileDialog=0（保存），默认扩展名始终`xdat`（即便PWM/Modbus过滤器不同），初始文件名NULL、flags=6（OFN_HIDEREADONLY|OFN_OVERWRITEPROMPT）、parent=this、structure size0、Vista-style=1。原没有预填`parameters.xdat`文件名。若Rust按协议修正默认扩展，这是合理兼容修复，但不是原字节行为。双竖线是MFC的终止符，不应显示给用户。

## 升级进度初值

升级构造器0x40f5b0调用0x411250(this+200)。CTextProgressCtrl的初值为position=0、step=1、max=100、min=0、show_text=1、custom text空、上次状态-1。0x411810因max>min开始绘制，空custom text时显示`0%`。

颜色来自构造时GetSysColor(13)与GetSysColor(5)：填充=COLOR_HIGHLIGHT，剩余=COLOR_WINDOW，文本在两区域反色；不是默认系统progress控件的无文字空条。控件资源没有显式border。父任务现有native_progress模块已按该证据实现；初始化绘图参数应传0/100，传0/0会走无绘制分支而失去0%。

## 验证边界与实现指引

以上是原资源WS_DISABLED/WS_VISIBLE和所检查初始化/入口调用链的静态结论。用户截图的离线外观与“多数按钮enabled”一致，但本子任务没有新运行验收。父任务可恢复初始可见状态，同时在命令处理或worker中保留原本的设备/连接守卫；运行时busy、升级和取消的互斥仍需单独实现与验证。不要为外观一致而移除设备检查，也不要把所有动作在离线时自动排队执行。

