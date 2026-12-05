# FD Ubuntu 22.04 · 0.1.3 候选验收

2026-12-05。原版三页布局已恢复，并已在独立 Ubuntu 22.04.5 / GNOME X11 虚拟机实际安装和操作。**这是可复核候选；不表示与原版完整等价或实物验收全部通过。**

1. 打开 `GUI_COMPARE.html`，查看原版 Windows 与 Ubuntu 最终包的调试、编程、升级三页并排截图。
2. 阅读 `ACCEPTANCE_MATRIX.md`，区分最终包、前一个构建和未验项目。
3. 在 Ubuntu 22.04 安装 `fd-ubuntu_0.1.3_amd64.deb`，执行下方命令启动。

```bash
sha256sum -c SHA256SUMS
sudo apt install ./fd-ubuntu_0.1.3_amd64.deb
fd-ubuntu --offline --language zh
```

最终 ELF SHA256：`5b1d587bbb5810dcbb97e021bc2f7042b0ee0d5a3980497f1abef27dca26d563`。

106 项 Cargo 测试、fmt、Clippy 通过；deb 已在普通用户桌面实际运行。原版中英文资源218项（含静态标签和容器）与Ubuntu布局资产逐项核对，不代表218项功能全部通过。Windows基线45个文件摘要零变化。

已验证的GUI操作经过真实界面、生产工作线程和独立模拟UART：目标/参数写入与回读、同步/异步写、只读/重复ID保护、文件选择与中文路径、导入/覆盖取消、坏参数和坏HEX、故障详情、中英文小窗口、GNOME200%三页、CSV、通信统计与固件数据传输。逐项证据和构建摘要以矩阵为准。

尚未验收：实物USB适配器、舵机扭矩/运动、物理刷机/恢复、全部型号、厂家服务、Wayland、其他机器及完整原版行为等价。Linux字体、窗口边框、eframe控件皮肤和系统文件选择框与Win32/GDI存在差异；200%根桌面截图的标题边缘受窗口位置影响。厂家HTTP来源认证风险保留，默认不请求厂家服务。

程序运行不需要Windows、Wine或Python。`FD-Ubuntu-0.1.3-source.tar.gz`为独立Ubuntu源码；Windows原件不在交付包中。`evidence/`内有实际截图和验证日志；对照网页仅嵌入原版截图。
