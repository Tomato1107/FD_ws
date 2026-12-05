# 原版操作结果消息框（离线证据）

目标 `FD1985-250729/FD.exe`，SHA-256：`8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`。只读原PE及已保留REA伪代码，没有启动原版、硬件、网络或消息框。

已确定15种应用消息，覆盖单参数写入、参数导入、恢复、校准、内部备份和固件升级失败。参数导出、本地固件打开、升级成功路径没有观察到应用自定义MessageBox；不能据此排除MFC/Windows错误框。

## 原文和标志

以下标志均为MB_OK；`0x10`是MB_ICONERROR，`0x30`是MB_ICONWARNING/EXCLAMATION。成功消息也用黄色警告图标，不是信息图标。参数页语言标志为this+220，固件页为this+600：非零中文、零英文。

| 分支键 | 中文标题 / 内容 | 英文标题 / 内容 | flags |
|---|---|---|---|
| `parameter_write_below_minimum` | 参数错误 / `%s不能少于%d` | Parameter error / `%s Cannot less than %d` | `0x10` |
| `parameter_write_above_maximum` | 参数错误 / `%s不能大于%d` | Parameter error / `%s Cannot be greater than %d` | `0x10` |
| `parameter_write_success` | 参数保存 / `参数保存成功` | Parameter saving / `Parameters saved successfully` | `0x30` |
| `parameter_write_failure` | 参数保存 / `参数保存失败` | Parameter saving / `Parameter save failed` | `0x10` |
| `parameter_write_duplicate_id` | 参数保存 / `总线已经存在当前ID舵机` | Parameter save / `The current ID servo already exists in the bus` | `0x10` |
| `parameter_import_success` | 参数载入 / `参数载入成功` | Parameter loading / `Parameters loaded successfully` | `0x30` |
| `parameter_import_failure` | 参数载入 / `参数载入失败` | Parameter loading / `Parameter loading failed` | `0x10` |
| `parameter_import_mismatch` | 参数载入 / `参数不适配当前舵机请更换参数文件` | Parameter loading / `The parameter does not fit this servo. Please replace the parameter file` | `0x10` |
| `restore_failure` | 参数恢复 / `参数恢复失败` | Parameter recovery / `Parameter recovery failed` | `0x10` |
| `restore_success` | 参数恢复 / `参数恢复成功` | Parameter recovery / `Parameters recovered successfully` | `0x30` |
| `backup_failure` | 参数备份 / `参数备份失败` | Parameter backup / `Parameter backup failed` | `0x10` |
| `backup_success` | 参数备份 / `参数备份成功` | Parameter backup / `Parameter backup successful` | `0x30` |
| `calibration_failure` | 中位校准 / `中位校准失败` | Median calibration / `Median calibration failed` | `0x10` |
| `calibration_success` | 中位校准 / `中位校准成功` | Median calibration / `Median calibration successfully` | `0x30` |
| `firmware_upgrade_failure` | 固件升级 / `固件升级失败` | Firmware upgrade / `Firmware upgrade failed` | `0x10` |

`%s`为所选参数名称，`%d`为该参数配置的最小/最大值。保留英文原文语法（例如Cannot less than、Median calibration successfully）。中文原文没有额外标点；英文ID冲突标题是**Parameter save**，普通写入结果是**Parameter saving**。

## 触发条件和证据

| 操作 | 确定的控制流 | 证据位置 |
|---|---|---|
| 单参数范围 | min!=-1且输入小于min，或max!=-1且输入大于max；发生在写入前。范围格式串由RT_STRING194/193装入this[3020]/[3019]。 | 0x40BF7F、0x40BF9C、0x40C021、0x40C035；构造0x40AF7F、0x40AF9E |
| 单参数结果 | helper=-2失败；=-1为ID冲突；其它结果成功。Modbus未知存储区进入失败。EPROM/SRAM都用Parameter saving结果标题。 | 0x40C0D5..0x40C247；0x40A0D0在ID已存在时返回-1 |
| DAT导入 | 0x409DA0返回-2失败，其他值成功。 | 0x40C677..0x40C6BB |
| XDAT/MDAT兼容 | 0x405C40返回2显示不适配，返回1显示载入失败；返回0继续。该helper比对文件配置和重新识别设备配置。 | 0x40C756、0x40C777/0x40C783、0x40CAC6；0x405C40 |
| XDAT/MDAT写入 | 区域写入失败或最后内部备份失败显示载入失败；全部成功后发重启，然后显示载入成功。失败可能出现在部分区域已写之后。 | XDAT 0x40C824..0x40C9EA；MDAT 0x40CB04..0x40CC54 |
| 恢复/备份 | this[2981]==-1时静默返回。Modbus结果0失败；SC/PWM命令结果0且应答等级非0才显示失败，否则成功。 | 0x409BB0、0x40A3B0 |
| 中位校准 | 无设备或PWM直接返回；Modbus结果0失败。SC仅在校准命令失败、后续Torque Enable=128写入也失败、应答等级非0三条件同时成立时显示失败。 | 0x40A5B0..0x40A7B7，重点0x40A79E |
| 升级失败 | 必要握手或01交换返回-1，或数据块回应既不是ACK6也不是NAK21。NAK21重试；原循环无重试上限。 | 0x40EC00：0x40EC85、0x40ED20 |

校准SC分支原版用AND，而非OR；原版“成功”是该实现的分支选择，并不能证明每项设备状态已成功改变。复刻若使用更严格错误判定，应作为有意差异说明，不应伪称原版也如此。

## 无自定义弹窗的路径

| 操作/路径 | 已观察行为 | 边界 |
|---|---|---|
| 参数导出0x40CD30 | Save文件对话框后调用CFile::Write并Close；已读handler没有CWnd::MessageBox。 | 不把复刻新增Saved消息当作原版证据；MFC文件异常另计。 |
| 参数导入取消/文件打开失败/文件状态查询失败 | 直接清理并返回，没有本handler的自定义结果框。 | 不声明系统文件对话框无提示。 |
| 本地固件0x40EF30 | 选择路径后清旧镜像长度。打开失败、HEX解析失败或binary长度>0x20000禁用Upgrade；成功重设进度并启用。没有MessageBox。 | 原uint16传输长度会截断更大文件；0x20000不是安全容量承诺。 |
| 升级入口0x40EDD0 | 禁用Upgrade，启动0x40ED60线程入口，再转0x40EC00；没有前置确认框。 | 该入口伪代码缺失，结论来自原PE 0x40EDD0..0x40EDF1反汇编。 |
| 升级成功0x40EC00 | 推进进度、重新启用Upgrade、恢复波特率；没有自定义成功框。 | 未观察设备真实刷机结果。 |

本轮已检查的恢复、校准、备份、单写和导入handler中未见操作前Yes/No确认。复刻保留用户要求的破坏性操作确认属于明确差异，不能为追求弹窗一致而移除。

## 来源与复查

`original-action-messages.json`逐条保存中英文原始地址/文件偏移/字节、资源ID和语言、flags、分支条件、伪代码位置与源码散列。`original-action-handlers.asm.txt`是原PE指定范围的Capstone x86静态反汇编，覆盖所需handler。两处范围格式来自RT_STRING193/194；其余上述消息正文和标题来自原PE的GBK/ASCII常量。

REA来源位于 `FD_rust/evidence/application-code/functions/`。已有伪代码是provider输出而非原源码，缺少完整函数体范围及间接调用覆盖；已在JSON保留限制。部分伪代码地址标注落在共用MessageBox调用之前的跳转上，机器码才是实际指令角色。对应用MessageBox的限定搜索不能证明没有系统异常弹窗。

复查最小步骤：打开JSON按action筛选，再查看对应伪代码分支和原PE字节。没有连接设备的情况下，不能把这些静态路径标成真实硬件操作成功。
