# 设备层行为与原版对照

实现文件：`src/device.rs`。目标：FD.exe 1.9.8.5，SHA-256 `8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`。

## 身份与自动扫描

- `identify`对应0x405B40：SCServo读地址0长度5，身份为[固件主,次,端序,型号主,次]；PWM读0长度4，映射为[b2,b1,255,b0,255]；Modbus读0计数4，将两个little-endian寄存器的/100、%100作为版本字段，初始端序255。
- 型号匹配0x4163D0：端序255时按主型号首次匹配并回填端序，忽略次型号；端序已知时同时匹配主/次范围/端序。重复型号范围保持原配置的首次匹配规则。未知型号、固件内存分区或调试配置报错。
- `identify_auto`对应0x406C60：先SCServo读0长度9，普通型号命中则按SC解析；型号Unknown时直接重新解释前4字节为PWM，不重复读；SC读失败才试Modbus0计数4（ID>247不试）。自动扫描Modbus端序设1，因而型号次版本参与匹配。成功后更新bus.protocol，失败恢复之前协议。上层应保持每台设备的协议及扫描顺序253、0..252。

## 运动命令、比例与动作

0x402560 → 0x401BA0 → 0x4161A0/0x416240/0x4162E0：SCServo从debug.control_start写7字节：[加速度u8,位置word,扭矩word,速度word]。位置/速度负数使用bit15符号幅度，扭矩负数在原版UI固定使用bit10；word按设备端序。普通写03、延后写04、同步写83共享此布局。位置UI限制-30719..30719；Rust越界报错，不截断。扭矩幅度≥1024拒绝，避免与原bit10符号重叠。

0x401BA0 PWM分支只在debug.target_position写位置word，忽略加速度/速度/扭矩；不支持同步/延后模式。对25.60配置，target_position=65但寄存器表将65命名“按键时间”，Rust保留该明确原配置，未偷偷改为62。

Modbus 0x413040：速度或加速度为0时只用FC6写寄存器128=位置；两者非0时FC16写128..131=[位置,1,加速度,速度]。位置/速度为二补码。此运动路径不写132扭矩限制。`torque()`对应0x401E10：Modbus129=0/1，SC/PWM使用debug.torque_switch；同步/延后仅SCServo。

**不把图表比例乘入运动命令。** position_scale只控制原版滑块最大4095/n、默认中位(4095/n)/2和位置曲线缩放。speed_scale只影响速度及目标速度曲线：原值×n/10（整数除法）；数字读数仍原值。温度曲线×10，电压曲线用0.1V整数值，UI电压显示V。原图纵坐标由绘图函数另行变换。

## 实时反馈与采集

0x401490、0x4045D0、0x4049F0、0x414B60、0x414C30决定布局。下表偏移相对配置feedback_start返回数据；word宽2字节。Modbus API已经转换little-endian，不再按设备端序交换。

| 字段 | SCServo | PWM | Modbus |
|---|---|---|---|
| 位置 | word0 bit15 | word0 i16 | word2 i16 |
| 目标位置 | word11 bit15 | word6 i16 | word16 i16 |
| 扭矩 | word4 bit10 | word4 i16 | word6 i16 |
| 速度 | word2 bit15 | word2 i16 | word4 i16 |
| 电流 | word13 bit15 | word10 i16 | word14 i16 |
| 温度 | byte7 | byte8 | u16@10 |
| 电压V | byte6/10 | byte9/10 | u16@8/10 |
| 移动 | byte10 | byte12 | u16@12 |
| 目标速度 | word15 bit15 | word14 i16 | word18 i16 |
| 故障状态 | 通讯包status | 通讯包status | byte0 |

`Feedback.values`顺序位置、目标、扭矩、速度、电流、温度、V、移动；`goal_speed`是第8条曲线，移动不是曲线。`raw_csv: Option<[i16;8]>`提供原版采集整数列：位置/目标/扭矩/速度/电流/温度/电压(0.1V)/状态。SC的CSV状态取byte9，PWM取byte13，Modbus取word0，**与显示用通讯包status不是同一个源**。字符串资源207有序号+8列标题，数据行还有END末列，所以共10列：序号,8值,END。未导出目标速度。

0x401410：采集开关开且max_count=0无限；否则仅当成功样本计数<max_count时计数+1并记录，到限后关闭。0x403FF0设置max_count=20×时间秒，0x404F50周期50ms；失败采样不计数。停止需刷剩余缓存。原版每10行追加，文件序号从行数-1续号。

部分PWM配置只读5字节；原版转换函数却读取16字节栈缓冲，包括未初始化内容。Rust不复刻该错误，缺失字段为NaN，`raw_csv=None`。UI应显示“—”、过滤非有限曲线点，采集应报告缺字段，不能伪造0或旧值。原配置范围仍保持，不额外读未经配置的寄存器。

## 参数恢复、中位校准、内部备份

恢复0x409BB0：SC/PWM按资源名称“Torque Enable/扭矩开关”“Lock/锁标志”查地址，先扭矩=0、锁=0，再op06。Modbus133=64后134=8。备份0x40A3B0同一解锁顺序后op09；Modbus133=64后134=16。中位校准0x40A5A0：PWM无此功能；SC扭矩/锁=0、op0B、扭矩=128；Modbus134=4。以上临时500ms超时，每个返回路径恢复原值。Rust逐步传播通讯错误，不复刻原版某些组合失败仍显示成功的逻辑。

## Sweep / Step 精确时序（供上层实现）

- Sweep启动0x4030B0读取端点first/last、周期，然后SetTimer(id1,输入数字)，禁用Step按钮并立即调用0x4029E0(1)。更新规则为current==first ? last : first。current不在Sweep启动时重置，所以默认current=0且first=0时，**首发last**；若current不同于first则首发first。随后每tick切换。停止KillTimer并恢复Step。
- Step启动0x4027A0设current=first、direction=向上、step=输入步长，SetTimer(id2,输入周期)，禁用Sweep。**启动时不发送**。每tick先加step；current>=last改向下；向下先减step；current<=first改向上；然后发送current。因此首发first+step，端点不夹紧，非整除步长会越过端点后折返。上层可拒绝不合法区间，但不得声称夹紧版与原版相同。
- 两种模式每tick重新读取速度/扭矩/加速度输入并做原符号转换；模式读取当前普通/同步/延后选项。原版无循环次数上限。SetTimer的Windows API参数单位为毫秒；系统可能限制极小间隔，真实时序未验收。

## 验证

4项设备纯测试覆盖三种身份、型号端序选择、未知配置、三种运动布局、零速度/加速度分支、反馈偏移和符号、V与CSV原始单位、缺失反馈。

独立Unicorn x86模拟执行原EXE机器码，与实际Rust模块比较：**315/315运动案例一致，128/128反馈案例一致**。运动覆盖普通/延后/同步打包、两种端序、正负和边界位置/速度/扭矩、Modbus零分支。反馈执行0x401490、0x411D70、0x411DC0，64组SC和64组PWM完整反馈，逐字段比较读数、目标速度和CSV。结果为`evidence/protocol-check/device-differential.json`，脚本`compare_device.py`；测试只替换串口和锁调用，不接硬件。

原版PWM转换函数局部缓冲只有16字节，模拟时必须提供配置实际使用的最多16字节，17字节会覆盖原版栈内容。上述128组对照均使用SC17/PWM16有效长度。GUI、Windows定时器实际抖动、真实串口与设备动作均未验收。
