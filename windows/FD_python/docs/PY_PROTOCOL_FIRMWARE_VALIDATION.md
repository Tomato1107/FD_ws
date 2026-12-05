# Python 协议与固件验证

实现：`protocol.py`、`firmware.py`。独立 Python 实现，运行时不启动 Rust 子进程。调用接口见 `PY_PROTOCOL_API.md`。

## 已执行的原版对照

原版 `FD1985-250729/FD.exe` SHA-256：`8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`。每个脚本在仿真前核验该散列。

| 对照 | 原版执行范围 | 用例 | 结果 |
|---|---|---:|---|
| 串口报文 | 0x415B00 / 0x415BC0 / 0x414FB0 / 0x414E50 | 215 | 8493 字节逐字节相同 |
| 固件帧 | 0x40E930 与 0x411D50 / 0x411D10 / 0x411C50 | 288 | 20160 字节逐字节相同 |
| 升级循环 | 0x40EC00 与上述帧、CRC函数 | 96 | 4358 次交换内容及结束状态相同 |

脚本使用 Unicorn 2.1.4 执行原版 x86 指令，再与实际 Python 模块输出比较。协议替换串口虚函数；固件循环替换 UART、boot准备、设置恢复、进度和窗口函数。固件矩阵覆盖四种模式、binary/HEX标志、1/65/16448字节、ACK、首包NAK重发、异常回复、起始超时，以及序号回绕。仿真结果不是设备验收。

## 单元检查

25 项全部通过。覆盖分段读写、帧损坏、长度与地址边界、广播、非零设备状态、Modbus异常与写回显、串口配置失败关闭、发送排空超时、boot命令、PWM返回字节、取消、回调异常、重试上限、设置恢复、Open准备、HTTP长度和截止时间、HTTP读完后的关闭socket。

`Bus` 保存并恢复波特率、校验、读取和写入超时、DTR、RTS及内部超时。某一属性恢复失败后仍尝试恢复其他属性，并报告失败。Windows pyserial 的无界 `flush()` 被有界 `out_waiting` 排空替代。

## 复现

在工作区根目录运行：

```powershell
python -m unittest FD_python.tests.test_protocol FD_python.tests.test_firmware -v
```

机器码对照只需 Python、pefile 2024.8.26、Unicorn 2.1.4，不需 Rust。环境安装依赖后运行：

```powershell
python FD_python/evidence/protocol-check/compare_original.py FD1985-250729/FD.exe FD_python/evidence/protocol-check/differential-result.json
python FD_python/evidence/firmware-check/compare.py FD1985-250729/FD.exe FD_python/evidence/firmware-check/frame-results.json
python FD_python/evidence/firmware-check/compare_loop.py FD1985-250729/FD.exe FD_python/evidence/firmware-check/loop-results.json
```

当前机器复用已有临时依赖目录，通过 `$env:PYTHONPATH = Join-Path $env:TEMP 'fd-firmware-emulator/packages'` 选择；该目录不属于交付依赖，换机请按 `evidence/firmware-check/requirements.txt` 安装验证依赖。生产串口依赖为 pyserial。

## 有意保留的健壮性差异

拒绝越界长度、重复同步ID和无效站号；Modbus多写上限27寄存器，避免原版28寄存器路径的64字节内部数组越界。解析回应时额外验证功能码、字节数与回显；限定总读写时间和4096字节噪声。升级限制NAK重试，Open未收到C则退出；取消与失败尝试恢复全部串口设置。HTTP禁用重定向、限制单段标识符和2MiB大小，socket操作3秒，回应读取总期限10秒。

## 尚未验证

未连接真实串口或设备，未调用厂商在线端点；没有验证Windows驱动、电气时序、真实固件烧写、全部型号反馈、PWM7字节包装的校验语义。HTTP使用模拟socket与模拟响应测试，系统DNS解析耗时由操作系统控制；10秒计时器覆盖响应头和响应体阶段，不声称DNS解析具有严格10秒上限。本组件任务没有操作GUI。不能据此宣称整个FD所有功能已完成设备验收。
