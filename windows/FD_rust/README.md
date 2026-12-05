# FD Rust 原生重建版

交付：../FD1985-250729/FD_rust.exe；构建输出target/release/FD_rust.exe。Rust独立实现，Win32加载原版中英文对话框资源，GDI绘制曲线与升级百分比。旧eframe仅归档，不参与构建。原FD.exe未改动。

## 运行与构建

~~~powershell
& './FD1985-250729/FD_rust.exe' --offline --language zh
& './FD_rust/build.ps1' -Test
& './FD_rust/build.ps1'
~~~

默认启动按原版规则检查厂家配置。--offline仅跳过该检查；--language覆盖本次语言。语言下拉保存HKCU Software\FD/Langu；配置缓存恢复Windows临时目录、HKCU日期、二次请求与部分成功规则。配置检查日志另存LOCALAPPDATA/FD_rust/catalog-check.log。

## 本次修正与验证

完整100项测试通过。涵盖中英文218个真实控件、页签通知、原生GDI、协议/固件/文件、参数局部失败保留旧值、100ms轮询、取消和退出。恢复原标题、语言设置、端口刷新、列表选中高亮、手动Set滑块同步和原版在线检测成功/无更新/无返回文字。无效本地固件不再保留旧升级镜像；忙时停止不再产生污染新任务的完成事件；满队列切页会保留原页面。

交付摘要和源哈希：evidence/DELIVERY.json；测试日志native-full-tests.txt；逐控件记录docs/NATIVE_UI_COVERAGE.md；与Python共享验收清单../FD_python/docs/PARITY_MATRIX.md。

**尚未通过全部功能等价验收。** 桌面控制服务报拒绝访问os error5，真实逐页截图与键鼠操作未完成；用户确认未连接硬件（2026-11-16）；各协议物理设备、升级/恢复、全部型号、在线服务、高DPI仍未实测。原模板一致、机器码仿真与进程响应不能替代这些检查。

已知差异：严格边界/损坏数据检查、额外危险操作确认、缺失缓存时随附表回退、后台线程调度；15种双语原文及文件过滤/默认扩展已修正，失败框追加诊断和损坏固件提示仍有差异；失败参数区内部部分字节覆写与通用进度自定义文字接口未确认。参数写入不能回滚。历史版本EXE保留于evidence/release-history。

本轮补齐Vista COM文件选择、原操作结果标题/图标、范围校验、缓存ID冲突检查与导入不兼容提示。原ID机器码535组输入、三协议1605次比较一致。SC中位校准失败判定比原版严格；模态窗口实际操作尚未验收。
