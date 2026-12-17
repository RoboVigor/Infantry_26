# 硬件资料入口

本目录提供**官方原件 + 可追溯的硬件事实摘要**，服务开发者及 Agent；不替代实物核验、器件数据手册或当前工程配置。

- **板卡资料**：[RoboMaster A 型目录](robomaster-a/README.md) → [核心事实](robomaster-a/board-facts.md) / [常用引脚](robomaster-a/pin-map.md)。
- **电源/CAN 扩展**：[RoboMaster 电调中心板 2](robomaster-esc-center-board-2/README.md)，官方原件、额定参数、接口图阅读提示与单独哈希；不等同电调协议或电机兼容性证明。
- **电机与电调**：[GM6020 内置驱动电机](robomaster-gm6020/README.md)、[M3508 P19 / C620 电调](robomaster-m3508/README.md)，含官方原件、接线/拨码索引、协议单位及[混合总线冲突](robomaster-m3508/README.md#混合总线冲突)。
- **芯片行为**：[STM32F427 / RM0090 导航](stm32f427/README.md)，只按问题查相关章节，不默认通读。
- **固件操作与实测证据**：[firmware 文档](../../firmware/README.md)；与本目录的硬件事实分开。

## 原件来源与许可记录

- 来源：用户从 DJI / ST 官网下载并提供的 5 份 PDF；原始文件名、版本、页数和字节数见 [原件目录](robomaster-a/README.md#原件与来源代号)。归档按原始字节复制，未修改 PDF 内容或版权声明。
- DJI 官方下载入口：[开发板套件](https://www.robomaster.com/zh-CN/products/components/general/development-board#downloads)；ST 官方原件入口：[RM0090](https://www.st.com/resource/en/reference_manual/dm00031020.pdf)。用户下载时的独立 DJI 文件直链未记录，不声称已按 URL 重新下载校验。
- 许可确认：发现 M PDF p4、Q PDF p3 的复制限制后，已向用户明确提示并暂停；**用户确认“我已经向他们确认过，是可以复制的”**，据此按批准方案归档。此为用户确认记录，未附独立书面许可；不扩大解释为可任意再许可、改作或商用。
- 所有第三方原件保留原权利人的版权，**不自动继承仓库代码的许可证**。RM0090 p1741 的 ST 声明保留原样；不声称原件采用开源许可证。后续对外分发应遵守所获许可的适用范围。
- 上述初始归档仅含 A 型原理图/位号图、A 型使用说明、合订用户手册及 RM0090；不收 B 型/OLED 独立图纸，不因合订手册包含 B 型章节就将其引脚用于 A 型。
- 2026-10-18 新增用户提供的电调中心板 2 官方手册，来源、版本、版权边界与哈希独立记录在[该目录](robomaster-esc-center-board-2/README.md)。前述五份原件的许可确认不自动扩大到新增资料。

- 2026-10-18 按用户要求新增 GM6020、M3508、C620 三份官方手册；来源直链、版本差异与权利声明分别见上述设备目录。原件未修改；不将旧资料许可扩大解释为这些文件的对外分发授权。

## 完整性验证

初始五份 PDF 总计 **27,106,895 bytes（约 27.1 MB）**，直接纳入 Git，不依赖 LFS。摘要和哈希仅锁定这套原件；更新 PDF 必须同步核对摘要、页码和哈希。

在仓库根目录执行：

```sh
(cd docs/hardware && shasum -a 256 -c SHA256SUMS)
```

[SHA256SUMS](SHA256SUMS) 用相对路径，可在 macOS/Linux 上校验；下载目录不属于仓库依赖。新增中心板 PDF 使用[独立 SHA256SUMS](robomaster-esc-center-board-2/SHA256SUMS)，不计入上述五份的数量和字节数：

```sh
(cd docs/hardware/robomaster-esc-center-board-2 && shasum -a 256 -c SHA256SUMS)
```

电机/电调新增三份 PDF 合计 **6,292,674 bytes**，各目录使用独立清单，不计入初始五份：

```sh
(cd docs/hardware/robomaster-gm6020 && shasum -a 256 -c SHA256SUMS)
(cd docs/hardware/robomaster-m3508 && shasum -a 256 -c SHA256SUMS)
```

## 已知冲突与验证边界

- IMU 器件标签 MPU6500 / MPU6600 冲突，IST8310 地址 0x0E / 0x0F 冲突：[详情与出处](robomaster-a/board-facts.md#必须保留的来源冲突)。**未裁决，不作为确定运行参数。**
- USER 串口 5 V 电源域命名在丝印图与原理图间不一致：[引脚表说明](robomaster-a/pin-map.md#can-与串口)。不据此合并供电网络。
- GM6020 与 C620 的部分反馈标识符、`0x1FF` 控制帧/槽位重叠；GM 电流模式另有版本和配置前提，不能仅凭数字设备 ID 决定混接。两者 CAN 失联停止时间及行为在本次手册中未明确，见[混合总线与未知项](robomaster-m3508/README.md#混合总线冲突)。
- 核对方式：PDF 有界文本提取，电路相关页单独渲染看图；没有执行 OCR 全文转写、全量引脚审计或整本 RM0090 正文复核。
- 已核实的 12 MHz 是 X1 原理图标注，不是频率测量；已核对的连接关系不是电路板通断测试。
- 位号图已归档，未逐个元件与实物核对。板卡修订、NC/XXX 位置实物贴装仍未确认。
- 本次仅资料归档、摘要和阅读指引，不修改 `.ioc`、固件或调试配置，不执行编译、烧录或硬件测试。

## 维护契约

摘要仅写**硬件事实**，不规定 CubeMX AF 编号、初始化代码或应用策略。每条保留来源文件与 PDF 页序，必要时补 Sheet/元件位号。发现来源冲突明确标注；更新原件或修改相关硬件配置时核对受影响条目。未知内容回查原件，不能以旧代码或模型记忆填空，更不能为了匹配代码改写事实。
