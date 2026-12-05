"""Regenerate the reviewed coverage snapshot from retained resources and manual review notes.
Does not execute FD, interact with the desktop, or change Rust source.
"""
from pathlib import Path
import hashlib, json, re, shutil
root=Path('FD_rust')
old=root/'docs/NATIVE_UI_COVERAGE.md'
archive=root/'evidence/native-ui-audit-before.md'
if not archive.exists(): shutil.copyfile(old,archive)
j=json.loads((root/'evidence/ui-resources.json').read_text(encoding='utf-8-sig'))
mm=json.loads((root/'evidence/firmware-check/message-maps.json').read_text(encoding='utf-8-sig'))
launch=json.loads((root/'evidence/native-launch.json').read_text(encoding='utf-8-sig'))
inst=json.loads((root/'evidence/native-dialog-check.json').read_text(encoding='utf-8-sig'))
log=(root/'evidence/native-full-tests.txt').read_text(encoding='utf-8-sig')
passed=re.search(r'test result: ok\. (\d+) passed; (\d+) failed',log)
assert passed and passed[2]=='0'
notes={
130:{
1010:'已接线：TCN_SELCHANGE→switch_page，3页顺序与显示切换；实际隐藏窗口通知测试通过。取消时worker也同步目标页号，保持硬件停止。',
1172:'已接线：ID号/ID、型号/Model两列40/110px；LVN_ITEMCHANGED选择设备；改ID后重新加入设备表。render_devices重建时未显式恢复选中高亮。',
1173:'已接线：原14项波特率、默认115200；连接或忙时锁定。',
1175:'已接线：Open/Close命令及标题状态。',
1176:'已接线：0..253搜索，先253；搜索中再次点击取消；进度和结果回传。',
1178:'已接线：搜索、Notice、Done和关闭等待状态；部分文案新增或双语，与原字符串未逐条一致。',
1174:'已接线：启动和CBN_DROPDOWN重枚举串口；保留当前选项，原刷新后选第0项。',
1177:'已接线：NONE/ODD/EVEN、默认NONE；连接或忙时锁定。',
1298:'已接线：25ms、EM_SETLIMITTEXT=3；解析拒绝非法整数。',
1180:'已接线：自身language.txt优先，其次读原HKCU Software\\FD/Langu，再按系统2052判定；选择后下次启动生效，保存位置与原不同。'},
131:{
1224:'已接线：Normal，初始选中。',1223:'已接线：Sync；筛选SC协议、相同endian/debug配置的已搜索设备；非SC禁用。真实混合型号总线待验证。',1222:'已接线：Deferred；非SC禁用。',
1239:'已接线：位置曲线开关，默认开。',1240:'已接线：扭矩曲线开关，默认开。',1241:'已接线：速度曲线开关，默认开。',1257:'已接线：目标曲线默认隐藏/关，Ctrl+S显示。',1267:'已接线：GSpeed默认隐藏/关，Ctrl+S显示。',1242:'已接线：电流曲线默认关；实际BM_CLICK通知测试通过。',1243:'已接线：温度曲线默认关，数值乘10。',1244:'已接线：电压曲线默认关，0.1V单位。',
1105:'已接线：0..4095、初值2047，选设备后按位置倍率更新；每次scroll均可发Move；Move忙时滑块保持启用，只保留最新pending_motion，Done后发送；切页/清除设备清理待发值。真实拖动时序待硬件对照。',
1165:'已接线：温度反馈，初始0。',1166:'已接线：电压反馈，初始0.0 V；保留1位小数。',1167:'已接线：扭矩反馈，初始0。',1168:'已接线：位置反馈，初始0。',1077:'已接线：速度反馈，初始0。',1169:'已接线：Torque命令、模式及同步组；设备实际输出/状态同步待硬件验证。',1225:'已接线：Action；初始disabled，Deferred模式启用。',1247:'已接线：目标反馈，初始0。',
1250:'已接线：原Static子类WM_PAINT→draw_with_position_scale；8曲线、设备倍率、滚动缩放、参考线；离屏GDI测试通过，整窗视觉未验收。',
1258:'已接线：加速度0，5字符限制。',1259:'已接线：位置2047，6字符限制。',1260:'已接线：Set及非Shift Enter→Move。',1261:'已接线：ZoomX 8..64、初值8；实际控件范围测试通过。',1262:'已接线：Horizontal 0..2000、初值0；实际控件范围测试通过。',1263:'已接线：速度0，5字符限制。',1264:'已接线：扭矩0，5字符限制。',1170:'已接线：电流反馈，初始0。',1172:'已接线：Moving反馈，初始0；与故障状态分开。',1173:'已接线：Timeout/Normal及bit1、4、8、32、2故障文字；原顺序与Heat拼写，空格分隔；单元测试通过。',
1288:'已接线：Up=0，5字符；EN_CHANGE重绘参考线，重入测试通过。',1289:'已接线：Low=0，5字符；EN_CHANGE重绘参考线。',1290:'已接线：时间0、5字符；0不限，成功采样上限=秒数×20。',1291:'已接线：Export/Stop，Recording追加真实raw_csv；错误/切页/换设备时停止采集。',1292:'已接线：record.txt；运行中修改文本不改变已打开文件句柄，原运行行为未实测。',1293:'已接线：清空当前文件，新增Yes/No确认；采集中禁用。',
1282:'已接线：起点0，5字符。',1283:'已接线：终点1023，5字符。',1284:'已接线：Sweep延时2500ms，5字符。',1285:'已接线：Sweep启动/停止，运行时Stop、另一模式禁用；worker序列计时。',1287:'已接线：Step启动/停止，运行时Stop，恢复原Setp拼写；worker序列计时。',1286:'已接线：步长4，4字符。',1294:'已接线：Step延时20ms，4字符。',1295:'已接线：启动统计record.txt既有行数，采集时累计、停止时刷新。'},
103:{
1070:'已接线：按协议DAT/XDAT/MDAT导出文件；无预填文件名；完成弹窗已接。原固定默认扩展xdat与rfd规则仍有差异。',1067:'已接线：DAT/XDAT/MDAT文件选择、解析、确认、Import及完成弹窗；当前导入过滤器合并三类，原按协议。',1068:'已接线：确认→Restore、完成提示；设备清除后重新搜索。',1031:'已接线：Timeout/Normal/逐行故障状态；ParameterStatus接packet flags，Modbus接命名寄存器。失败时新增保留旧值/重试文案。',1276:'已接线：原5列地址/内存/数值/存储区域/读写，对应Address/Memory/Value/Area/R/W；60/160/80/80/80px；5列实例化测试通过。',1277:'已接线：选中寄存器当前值；r禁止，d由Ctrl+D启用；初始disabled。',1278:'已接线：Write/Enter、范围和权限检查；EPROM/EPROM1/DEFAULT/INFO用Save，其余Set。成功写入已接完成弹窗；原文案/标题/图标仍有差异。',1280:'已接线：当前寄存器名，初始--。',1069:'已接线：OnlineParameters→pending_import，等Done后确认再Import，避免先前busy竞态；厂商实时响应待验证。',1321:'已接线：确认→Calibrate、完成弹窗；PWM禁用。'},
129:{
1121:'已接线：原控件子类绘制分区反色百分比，初始0/100，Progress更新；离屏GDI测试通过。通用自定义文本接口未复刻，当前业务是否使用见下文。',1122:'已接线：BIN/FBIN/MBIN/XBIN默认，B/R/M后增加HEX过滤；解析并显示文件/模式/长度。',1123:'已接线：确认→Upload；只在上传时显示Cancel并可取消；升级期间禁切页，结束恢复。',1263:'已接线：逐设备ID/us/累计Timeout/kb/s统计；单位/累计逻辑已测，原string201完整排版未逐字对齐。',1260:'已接线：通信测试启停、Test/Stop标题；切页后复位。',1264:'已接线：ClearStatistics清空统计且保留固件。',1124:'已接线：OnlineFirmware默认渠道，T/U/Y对应前缀；未选设备显示提示；真实厂商服务器待对照。',1266:'已接线：在线型号/前后版本/文件/本地上传时间四行原格式；缺元数据回退Unknown、附加模式/长度与原有差异；本地文件及错误显示也未逐字对齐。'}
}
classes={128:'Button',129:'Edit',130:'Static',131:'ListBox',132:'ScrollBar',133:'ComboBox'}
def esc(v): return str(v).replace('|','\\|').replace('\r','').replace('\n',' / ')
def sha(p): return hashlib.sha256(p.read_bytes()).hexdigest()
lines=['# 原生 UI 控件与事件覆盖清单\n',
'日期：2026-11-15。当前只读审查覆盖 `src/native.rs`、`worker.rs`、原生图形与进度模块，原证据来自保留的REA/IDA输出和PE资源。旧审查快照保存在 `evidence/native-ui-audit-before.md`；旧 `build_ui_coverage.py` 包含历史断言，不能用于覆盖本报告。\n',
'## 证据分层与当前结论\n',
f'现有证据不能支持“所有功能已与原版全面验收一致”。已完成静态清单、实现调用链核对、{passed[1]}项测试和进程启动；新界面截图、真人逐项操作、不同DPI、实物总线及服务器端到端对照仍未完成。\n',
'| 层次 | 实际证据 | 可下结论 / 不可外推 |\n|---|---|---|\n',
'| 静态资源与调用链 | 8份应用对话框字节一致；每语言109控件；49条MFC映射；374份应用伪代码及选定汇编 | 资源保留和源码处理路径；不是运行期等价证明。IDA适配器未提供完整函数体范围与间接调用覆盖 |\n',
f'| 测试与真实控件实例化 | `native-full-tests.txt`：{passed[1]} passed、0 failed；两语言109个控件；通知、初值、退出；图形与进度离屏GDI | 部分Win32运行测试确已执行；不等于新UI截图或全鼠标键盘验收 |\n',
f'| 进程启动 | `native-launch.json`：原版及Rust responding；Rust参数 `{launch["native"]["arguments"]}`，记录时间 `{launch["observed_at"]}` | 窗口进程存活且响应；不证明所有业务可用，也不代表当前仍在运行 |\n',
'| 新UI截图 / 硬件 | screenshot_observed=false；hardware_verified=false；桌面工具拒绝访问os error 5 | 未完成，不以资源相同、测试通过或进程启动代替 |\n',
'两个语言实例化均记录客户区915×688、窗口931×727、Tahoma字体height=-13。这是该测试环境的观察值，不代表所有DPI一致。测试创建隐藏窗口、发送原生消息并检查属性，不是完整人工点击流程。\n',
'测试具体覆盖全部控件存在和离线启用状态、3个页签切换及WS_VISIBLE、115200/25/2047、缩放范围、5列表头、输入长度、EN_CHANGE重入、BM_CLICK曲线开关、忙时滑块123→456只保留末值及clear_device清理，以及WM_CLOSE等待worker完成再销毁。\n',
'## 文件身份\n\n| 文件 / 记录 | SHA-256 |\n|---|---|\n',f'| 原FD.exe | `{j["sha256"]}` |\n']
for p in ['src/native.rs','src/worker.rs','src/native_plot.rs','src/native_progress.rs','evidence/native-full-tests.txt','evidence/native-dialog-check.json']:
    lines.append(f'| {p} | `{sha(root/p)}` |\n')
exe=Path('FD1985-250729/FD_rust.exe')
lines += [f'| 当前FD_rust.exe | `{sha(exe)}` |\n',f'| 启动记录中的FD_rust.exe | `{launch["native"]["sha256"].lower()}` |\n',
'\n源码和二进制哈希各自独立；测试日志未内置源哈希，不把后续修改自动算作已通过该次测试。构建和启动记录有变化时应重新核对。\n',
'## 页面与模板边界\n',
'原PE共10份RT_DIALOG：103/129/130/131应用模板各中英文两份；30721/2052为通用MFC“新建”5控件，30734/2052为空。0x405570只创建103/129/131三个业务子页，0x4083b0创建主130。无RT_MENU、RT_ACCELERATOR，应用模板menu均为空；未证明通用New/Help对本产品可达。Program/编程就是参数页103，没有证据支持新增第四业务页。\n',
'以下“已接线”表示已审核源码调用链。只有明确写出测试的行具有相应运行测试支持；全部硬件效果、全窗视觉和实际键盘流程仍待验收。无业务ID静态控件逐个保留，按资源顺序标识。\n']
rows=0
for page,name in [(130,'主窗口'),(131,'调试页'),(103,'编程/参数页'),(129,'升级页')]:
    en=next(d for d in j['dialogs'] if d['id']==page and d['language']==1033)
    zh=next(d for d in j['dialogs'] if d['id']==page and d['language']==2052)
    assert len(en['controls'])==len(zh['controls'])
    lines += [f'## {page} {name}：全部{en["control_count"]}个控件\n', '| 序号 / ID | 类 | 原中文 / 英文 | 矩形x,y,w,h（DLU） | 当前覆盖 |\n|---|---|---|---|---|\n']
    for i,(c,z) in enumerate(zip(en['controls'],zh['controls']),1):
        cid=c['id']; cl=c['window_class']; cls=classes.get(cl.get('ordinal'),str(cl)) if isinstance(cl,dict) else cl
        status='原模板保留；静态标签/组框，无独立命令。' if cid==0xffffffff else notes[page][cid]
        lines.append(f'| {i} / {"IDC_STATIC" if cid==0xffffffff else cid} | {esc(cls)} | {esc(z["text"])} / {esc(c["text"])} | {",".join(map(str,c["rect_dlu"]))} | {status} |\n')
        rows+=1
    lines.append('\n')
assert rows==109
lines += ['## 49条MFC显式映射逐条核对\n',
'0xFFFE=NM_CLICK、0xFDD9=TCN_SELCHANGE、0x300=EN_CHANGE。0x114=WM_HSCROLL、0x113=WM_TIMER、0x111=WM_COMMAND、0x4E=WM_NOTIFY。PreTranslateMessage和继承自框架的行为不包含在这49条中。\n',
'| 类 | 消息/通知 | ID | 原handler | 当前覆盖 / 边界 |\n|---|---|---:|---|---|\n']
map_count=0
for m in mm['maps']:
    for e in m['entries']:
        cls=m['class']; cid=e['id']; message=e['message']
        if cls=='main': status={1010:notes[130][1010],1172:notes[130][1172],1174:notes[130][1174],1175:notes[130][1175],1176:notes[130][1176],1180:notes[130][1180],0:'WM_CLOSE设置cancel和持久shutdown，等待finished后销毁；隐藏窗口退出测试通过，busy新增确认。'}[cid]
        elif cls=='debug': status=notes[131][1105] if message=='0x114' else ('worker序列计时替代WM_TIMER；主窗口33ms timer消费事件，计时/调度与原不同。' if message=='0x113' else notes[131][cid])
        elif cls=='parameters': status='原handler是MFC基类scroll转发thunk；Rust控件自行处理原生滚动，未附加业务操作。' if message=='0x114' else notes[103][cid]
        elif cls=='firmware': status=notes[129][cid]
        elif cls=='app': status='无业务映射；通用MFC Help，产品可达性未证实，不能标为已复刻或确定遗漏。'
        elif cls=='progress': status={'0x14':'WM_ERASEBKGND返回1，绘制背景由WM_PAINT双缓冲完成。','0xf':'WM_PAINT→native_progress::draw，原百分比与分区系统色；离屏GDI测试通过。','0x5':'默认控件尺寸处理；绘制读取当前client rect，无原专用缓存重建handler。','0xc':'WM_SETTEXT交原控件过程；draw不读取自定义文字，通用接口未复刻；FD业务调用未证实。','0xd':'WM_GETTEXT交原控件过程；不保证原自定义文字查询语义，FD业务调用未证实。'}[message]
        elif cls=='plot': status=notes[131][1250]
        else: raise AssertionError(cls)
        lines.append(f'| {cls} | {message}/{e["notification"]} | {cid} | {e["handler"]} | {status} |\n'); map_count+=1
assert map_count==49
lines.append('''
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
''')
text=''.join(lines)
text=re.sub(r'(#+ [^\n]+)\n(?!\n)',r'\1\n\n',text)
text=re.sub(r'([^\n|])\n(?=[#|])',r'\1\n\n',text)
old.write_text(text,encoding='utf-8')
print(json.dumps({'controls_per_language':rows,'message_maps':map_count,'tests_passed':int(passed[1]),'document_characters':len(text),'source_sha256':sha(root/'src/native.rs'),'exe_sha256':sha(exe),'launch_sha256_matches_current':sha(exe)==launch['native']['sha256'].lower()},ensure_ascii=False))
