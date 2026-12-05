"""Create a static coverage inventory. Does not execute FD or change Rust source."""
from pathlib import Path
import json, hashlib
root=Path(__file__).resolve().parents[1]
j=json.loads((root/'evidence/ui-resources.json').read_text(encoding='utf8'))
mm=json.loads((root/'evidence/firmware-check/message-maps.json').read_text(encoding='utf8'))
source=(root/'src/native.rs').read_bytes()
notes={
130:{1010:'已接线：TCN_SELCHANGE→switch_page；3页顺序与停止离开页活动，native.rs:201–225,426–438,1166。',1172:'已接线：2列40/110px、ID/型号；LVN_ITEMCHANGED共用鼠标/键盘选择；native.rs:247,1014,1175。需真实验证选中标记在重绘后保持。',1173:'已接线：14项原波特率、默认115200；连接后禁编辑；native.rs:228–239,338,451。',1175:'已接线：Open/Close队列与状态；native.rs:446。',1176:'已接线：全范围自动搜索/第二次停止；native.rs:466。',1178:'已接线：搜索进度、数量、Notice；原其它文案显示未逐条比较。',1174:'部分：启动枚举和读取已接；缺 CBN_DROPDOWN(7)→重新枚举，原0x405d00，native.rs:226,444–495。',1177:'已接线：NONE/ODD/EVEN，默认NONE，连接后禁编辑。',1298:'部分：默认25ms已接；原EM_LIMITTEXT=3，native未设。',1180:'部分：写入本应用文件并下次启动生效；缺原系统语言首选、原HKCU/Software/FD/Langu迁移。'},
131:{1224:'已接线：Normal，初始选中；command:501–510。',1223:'已接线：Sync；目标来自sync_ids兼容组；非SC禁用。组筛选与原版全条件仍需对照。',1222:'已接线：Deferred；非SC禁用。',1239:'已接线：位置曲线开关，默认开。',1240:'已接线：扭矩曲线开关，默认开。',1241:'已接线：速度曲线开关，默认开。',1257:'已接线：目标曲线默认隐藏/关，Ctrl+S显示。',1267:'已接线：GSpeed默认隐藏/关，Ctrl+S显示。',1242:'已接线：电流曲线开关，默认关。',1243:'已接线：温度曲线开关，默认关；数据乘10。',1244:'已接线：电压曲线开关，默认关；0.1V原单位曲线。',1105:'部分：范围0..4095、初值2047；原0x403a70每次scroll发送，native.rs:1193仅TB_ENDTRACK发送。',1165:'已接线：温度反馈，初始化0；Event::Feedback。',1166:'已接线：电压反馈，初始化0.0 V；Event::Feedback保留一位小数。',1167:'已接线：扭矩反馈，初始化0。',1168:'已接线：位置反馈，初始化0。',1077:'已接线：速度反馈，初始化0。',1169:'已接线：Torque命令；原始响应/不同设备实际扭矩状态同步待硬件验收。',1225:'已接线：Action，非Deferred禁用。',1247:'已接线：目标位置反馈，初始化0。',1250:'部分：原Static已GDI子类化、8曲线真实样本；当前调用draw未传设备position_scale给左轴标签；图形像素/比例未原生验收。',1258:'已接线：加速度，初值0；原输入上限5字符未设。',1259:'已接线：位置，初值2047；原输入上限6字符未设。',1260:'已接线：Set和Enter→Move。',1261:'差异：原范围8..64、初值8；native.rs:285为0..100、初值0，传给native_plot的scale语义不匹配。',1262:'差异：原范围0..2000、初值0；native.rs:285为0..100，水平移动可达范围缩小。',1263:'已接线：速度输入，初值0；原5字符限制未设。',1264:'已接线：扭矩输入，初值0；原5字符限制未设。',1170:'已接线：电流反馈，初始化0。',1172:'已接线：Moving，初始化0；与Err分开。',1173:'部分：正常/十六进制错误码；原0x4045d0/0x4049f0组合Voltage/Heated/Current/Load等故障文字，当前未恢复。',1288:'已接线：Up初值0，EN_CHANGE重绘对称参考线；原5字符限制未设。',1289:'已接线：Low初值0，EN_CHANGE重绘对称参考线；原5字符限制未设。',1290:'已接线：采集成功样本上限=20×秒，0不限，初值0；原5字符限制未设。',1291:'已接线：Export/Stop→Recording追加与停止；用实际反馈raw_csv。',1292:'已接线：文件名初值record.txt；采集打开时仍可修改文本但已打开句柄保持原路径，原行为需实测。',1293:'已接线：真实清文件，增加Yes/No确认，采集中禁用。',1282:'已接线：Sweep/Step起点，初值0；原5字符限制未设。',1283:'已接线：终点初值1023；原5字符限制未设。',1284:'已接线：Sweep delay初值2500，直接作为ms传入Sequence；原5字符限制未设。',1285:'部分：Sweep启动/停止已接，另模式禁用；native未把启动按钮标题改Stop，只在停止事件恢复Sweep。',1287:'部分：Step启动/停止已接；native未把启动按钮标题改Stop，只在停止事件恢复Step。',1286:'已接线：步长初值4；原4字符限制未设。',1294:'已接线：Step delay初值20；原4字符限制未设。',1295:'部分：运行中显示累计行数；原启动读取record.txt既有行数，native固定0。'},
103:{1070:'已接线：参数导出文件对话框，按协议扩展名；完成提示在本页未显示。',1067:'已接线：本地文件选择/解析/确认→Import；支持DAT/XDAT/MDAT。',1068:'已接线：确认→Restore；原成功/失败专用结果弹窗仅通用错误部分保留。',1031:'部分：显示选中寄存器名称/地址/区域/权限/范围；原配置说明文字/完整描述是否相同未证明。',1276:'差异：原5列Address/Memory/Value/Area/RW，60/160/80/80/80px；native为6列且新增Size，列名宽度均不同；LVN_ITEMCHANGED选择已接。',1277:'已接线：当前行编辑值，r禁止、d由Ctrl+D控制；选择设备后清理。',1278:'部分：Write命令/Enter和权限已接；原EPROM/EPROM1/DEFAULT/INFO显示Save，其余Write，native保持资源Save。',1280:'已接线：当前寄存器名，初始--。',1069:'已接线：OnlineParameters→确认→Import；实际厂商响应未验收。',1321:'已接线：确认→Calibrate；PWM禁用；结果成功弹窗缺失。'},
129:{1121:'部分：PBM范围0..1000和Progress已接；原自绘0x411810带百分比/自定义文字，native普通进度条无文字。',1122:'已接线：文件对话框/HEX BIN FBIN MBIN XBIN；所有扩展默认可见，原HEX由B/R/M激活。',1123:'已接线：确认→Upload，busy时设置cancel；但按钮busy仍显示Upgrade，且busy可能属于非升级操作。',1263:'已接线：逐设备通信统计文本；内容含ID/us/timeout/kb/s，未逐字对齐原string201。',1260:'已接线：Communication启停与Test/Stop标题；切页后标题复位未在switch_page中找到。',1264:'已接线：ClearStatistics，保留firmware镜像。',1124:'已接线：默认OnlineFirmware空前缀；B/R/M与T/U/Y键在keyboard中接线。',1266:'已接线：固件名/模式/长度和操作状态；原完整元信息/固件版本/型号展示未证明。'}
}
classes={128:'Button',129:'Edit',130:'Static',131:'ListBox',132:'ScrollBar',133:'ComboBox'}
def esc(v):
    return str(v).replace('|','\\|').replace('\r','').replace('\n',' / ')
parts=['# 原生 UI 控件与事件覆盖清单\n',
'日期：2026-11-15。只读审查 `src/native.rs`，未使用旧 `app.rs` 判定现状。原版 SHA-256 为 `'+j['sha256']+'`。本次 Rust 源快照 SHA-256：`'+hashlib.sha256(source).hexdigest()+'`。父代理持续修改时以此快照为准；修改后需重审对应行。\n',
'“已接线”仅表示本地源码存在处理路径；“部分/差异”表示已有代码但已知不同或证据不足；均不等于硬件、原生交互或视觉验收。完整原资源字节与坐标/样式见 `evidence/ui-resources.json`；MFC 49 条绑定见 `evidence/firmware-check/message-maps.json`。\n',
'## 页面与附加模板边界\n',
'原 PE 共10份 RT_DIALOG：4个应用模板103/129/130/131各有中英文两份；另有30721/2052“新建”（5控件）和30734/2052空模板（0控件），属于MFC通用资源。0x405570明确仅创建103/129/131三子页；0x4083b0创建主130。本次范围内未发现应用调用30721/30734的证据，不能把它们自动当作遗漏产品页，也不能断言任何路径绝不进入。原app map中的57670→0x424363属于帮助入口；Rust无映射，是否对用户可达尚未证明。\n',
'没有证据支持第四个“程序列表”业务子页；Program/编程就是RT_DIALOG103参数表。progress和plot是自定义控件类消息表，不是独立弹窗。\n']
for page,name in [(130,'主窗口'),(131,'调试页'),(103,'编程/参数页'),(129,'升级页')]:
    en=next(d for d in j['dialogs'] if d['id']==page and d['language']==1033)
    zh=next(d for d in j['dialogs'] if d['id']==page and d['language']==2052)
    parts+= [f'## {page} {name}：全部 {en["control_count"]} 个控件\n',
        '中英文模板均由原始字节创建，保留原版文字（含拼写）和布局。无业务ID的组框/标签逐个列出，以资源序号区分。\n',
        '| 序号 / ID | 类 | 原中文 / 英文 | 矩形 x,y,w,h（DLU） | 当前代码覆盖 |\n|---|---|---|---|---|\n']
    for index,(c,z) in enumerate(zip(en['controls'],zh['controls']),1):
        cid=c['id']; cl=c['window_class']; cls=classes.get(cl.get('ordinal'),'ordinal'+str(cl)) if isinstance(cl,dict) else cl
        status='模板保留：静态标签/组框，不需独立命令处理。' if cid==0xffffffff else notes[page].get(cid,'待核对：尚未明确业务状态。')
        parts.append(f'| {index} / {"IDC_STATIC" if cid==0xffffffff else cid} | {esc(cls)} | {esc(z["text"])} / {esc(c["text"])} | {",".join(map(str,c["rect_dlu"]))} | {status} |\n')
    parts.append('\n')
parts+=['## 49 条 MFC 显式映射逐条核对\n',
'以下保留原消息值和处理地址。通知0xFFFE为NM_CLICK，0xFDD9为TCN_SELCHANGE，0x300为EN_CHANGE。0x114=WM_HSCROLL、0x113=WM_TIMER、0x111=WM_COMMAND、0x4E=WM_NOTIFY。原共享基类和PreTranslateMessage不在这49条中，快捷键另列。\n',
'| 类 | 消息/通知 | ID | 原handler | Native覆盖/边界 |\n|---|---|---:|---|---|\n']
for m in mm['maps']:
    for e in m['entries']:
        cls=m['class']; cid=e['id']; handler=e['handler']; message=e['message']
        if cls=='main':
            status={1010:'switch_page/TCN_SELCHANGE',1172:'LVN_ITEMCHANGED替代NM_CLICK，兼顾键盘；原生未验收',1174:'缺CBN_DROPDOWN刷新',1175:'command Open/Close',1176:'command Scan/Cancel',1180:'command Language；存储位置改变',0:'WM_CLOSE，新增busy确认'}[cid]
        elif cls=='debug':
            status= 'WM_HSCROLL已接；位置滑块发送时点不同' if message=='0x114' else ('worker序列计时替代窗口WM_TIMER；本机主timer仅drain事件' if message=='0x113' else notes[131][cid])
        elif cls=='parameters':
            status='MFC基类scroll转发，原handler是thunk；模板内控件自行处理滚动' if message=='0x114' else notes[103][cid]
        elif cls=='firmware': status=notes[129][cid]
        elif cls=='plot': status='plot_proc WM_PAINT→native_plot；图形像素与不同position_scale待验收'
        elif cls=='progress': status='普通msctls_progress32默认处理；未复刻原百分比/自定义文本绘制和Get/SetText接口'
        else: status='无映射；通用MFC Help，产品可达性未证实'
        parts.append(f'| {cls} | {message}/{e["notification"]} | {cid} | {handler} | {status} |\n')
parts.append('''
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
''')
(root/'docs/NATIVE_UI_COVERAGE.md').write_text(''.join(parts),encoding='utf8')
print('Wrote coverage:',len(''.join(parts)),'characters')
