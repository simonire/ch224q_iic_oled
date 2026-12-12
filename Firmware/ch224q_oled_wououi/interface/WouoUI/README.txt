WouoUI 128x64 — CH32V305 C 移植
================================
上游作者：RQNG
上游源码：https://github.com/RQNG/WouoUI/blob/main/WouoUI-128_64/WouoUI-128_64.ino
移植日期：2026-12-11
保留原源码中的作者说明。中文点阵与 ASCII 字模复用当前工程 OLED_Fonts.c。

文件
----
WouoUI.c       原版 v2.3 菜单、图标、缓动、列表、窗口、转场的 C 移植。
WouoUI_gfx.c   U8g2 所需绘图子集适配，带坐标裁剪、XOR 和 UTF-8 解码。
WouoUI_font.h  当前菜单需要的 12x12 中文点阵子集，Unicode 索引。
WouoUI_port.c  CH32V305 GPIO、TIM6 毫秒时钟、OLED 初始化和可覆盖的扩展接口。

已接入
------
main.c 上电调用 WouoUI_Init()，循环调用 WouoUI_Process(WouoUI_PortMillis())。
PA7：上一项；PA6：下一项；PA5：短按确认，长按返回。
关屏后短按或长按 PA5 唤醒。上电直接显示主菜单。
按键为上拉输入、低电平有效；扫描无延时等待，长按不会阻塞动画。
TIM6 独占用于 1 ms 时基，TIM6_IRQHandler 位于 WouoUI_port.c。
OLED 复用 interface/WouoUI/oled_phy，保持 PB10/PB11、I2C2 和原地址 0x7A。
菜单以 16 像素行高显示，中文使用原生 12x12 点阵、无缩放和抗锯齿。
英文列表使用 6x8，数字大字使用 10x20。尚未翻译的项目保留原有英文。

工程配置
--------
.cproject 和 ch224q_oled.wvproj 均添加 interface/WouoUI 头文件路径。
Debug / Release 均排除旧 oled_prot / oled_user、旧 interface/oled / key，
继续编译 oled_phy。保留旧文件，避免旧 UI 与新 UI 同时占用按键和定时器。
Release 中旧 Ld/Link.ld 路径改为实际存在的 board/Link.ld。
在 MounRiver Studio 中刷新工程后执行 Clean / Rebuild；不要沿用复制过来的
obj/makefile，其中仍可能含有原工程的绝对路径。

扩展接口与当前限制
------------------
1. WouoUI_PortReadADC(channel, &raw12)：默认返回 false，测试页显示 N/A。
   channel 0..9 对应原示例 A0..A7、B0、B1。若接入 ADC，返回 0..4095 原始值。
   显示按 3.3 V 参考电压换算，不代表 CH224Q 的输出电压；板级分压需另行适配。
   默认不修改这些引脚，避免与 PA5..PA7 按键及 PA8 PD 信号冲突。
2. WouoUI_PortLoad/Save：默认返回 false，参数仅在当前上电期间有效。
   保存时机沿用原版进入关屏页；实际 Flash 存储由应用提供强符号覆盖，
   需分配独立存储区，并实现版本、CRC 和掉电原子性。长度为 20 字节。
3. WouoUI_PortHID：默认无动作，保留原版功能配置页供后续接入。
   当前 PA5 用于唤醒；睡眠时左右键可调用音量/亮度 hook。
4. Editor 的 Function 0..9 是原版示例占位项。CH224A/Q 调压已接入独立的第二个主菜单入口。
5. 原版 Spot Ani 设置保留，但 128x64 上游未使用对应聚光绘图逻辑。
6. 本接口面向主循环调用；不从 ISR 调用绘图或 WouoUI_Input。
7. OLED I2C 发送仍采用原工程的轮询驱动，硬件缺席时的超时行为沿用原驱动。

验证
----
WCH RISC-V GCC 8.2，rv32imacxw / ilp32，完整启动文件和板级驱动链接成功。
新增模块通过 -Wall -Wextra -Werror（忽略原版有意的 switch fallthrough）。
主机模拟通过：菜单进入/返回、亮度上下限、关屏唤醒、重复初始化、UTF-8 宽度、
裁剪及 XOR 对称性，以及 2500 次确定性伪随机菜单操作。
从真实帧缓冲生成并检查了主菜单、设置、弹窗和 N/A 测试页像素预览。
尚未烧录硬件；需上板确认 OLED 地址、按键方向、刷新速度和显示效果。


CH224A/Q 诱骗页（2026-12-11 更新）
---------------------------------
主菜单顺序：关屏 → CH224A/Q 诱骗 → 菜单 → 测试 → 设置。
进入时调用 IIC_ReadSrcCap() 读取能力；上一项/下一项滚动，首行 Refresh SrcCap
短按重新读取，长按返回。SPR 最多 7 个 PDO；缓存扩展到 11 个，兼容 EPR 能力快照。
固定 PDO 显示电压和最大电流；PPS、EPR AVS、Battery、Variable 显示电压范围。
未知 APDO 保留为 view only，不把它误解为 PPS。

列表底部不再重复显示选中 PDO 电压详情，仅显示请求状态与 VBUS 实测值。
短按已选固定 PDO 会先重读能力，确认档位未变化后按电压映射 VOLT_ENUM：
5/9/12/15/20/28 V，而不是把 PDO 序号当作电压控制字节。
固定档位可直接确认请求；PPS、SPR AVS 和 EPR AVS 打开电压申请弹窗。
左右键按 0.10 V 调整，短按确认发送，长按取消且不发送请求。
Battery、Variable 和未知 APDO 仍提示 VIEW ONLY。
SENT 仅说明 I2C 命令得到 ACK，不代表 PD 合同成功或 VBUS 已到位。
读取列表不再调用 IIC_WriteVolt(Req_Cnt)，也不依赖旧 key.c 的 Req_Cnt。
无 ACK、无能力、非法报文分别显示 I2C ERROR / NO SRC CAP / INVALID CAP，清除旧缓存。
当前 SRCCAP 起始寄存器沿用原工程 CH224_SRCCAP_BUF=0x60，连续读 48 字节。

VBUS 测量扩展：
在应用中提供同名强符号（不要改为返回 PDO 目标值）：
    bool WouoUI_PortReadVBUS(uint16_t *millivolts);
返回 true 并填写经过分压补偿、校准后的毫伏值；失败或无有效读数返回 false。
界面每 200 ms 采样一次，统一显示 V，保留两位小数，例如 8920 mV -> 8.92 V。
默认弱实现返回 false，显示 VBUS:--.-- V。
该接口必须快速返回；实际 ADC 初始化、引脚和分压系数由板级实现指定。

新增模块 WouoUI_pd.c/h。主页面中文字仍为 12x12 黑白点阵，新增“诱骗”字模。
本次交叉编译/链接以及主机模拟通过：7 PDO、固定电压映射、PPS/AVS范围、
列表滚动、显式确认、源能力变化拒绝、I2C NACK、空/非法报文、VBUS有效/无效和返回。
主机预览使用测试 PDO 与模拟 8.92 V，不是硬件实测。仍需上板验证。

PPS / AVS（2026-12-12 更新）
---------------------------
采用 CH224DS1 V2.1 寄存器定义：
https://aithinker-static.oss-cn-shenzhen.aliyuncs.com/docs/media/AiPi/9Mod_MCP/doc/CH224.pdf
PPS：0x53 写目标电压 / 100 mV，然后 0x0A 写模式 6。
AVS：先 0x52 低字节，再 0x51 高字节（bit7 使能），最后 0x0A 写模式 7。
目标限制为源公布范围与芯片 5..30 V 范围的交集，且只能为 100 mV 整数倍。
PPS 8 位寄存器最高表示 25.5 V。列表仍显示源公布的原始范围。
确认前重新读取能力，若选中项变化则拒绝发送。每个字节检查 ACK；NACK 后停止。
多寄存器写入不具备原子性，后续写入失败无法撤回已写入的寄存器。
弹窗保留该项最近写入的目标值，不表示当前 PD 合同或实测 VBUS。
芯片接口按模式和电压请求，不提供按 APDO 序号指定合同或配置电流的接口。
EPR 读取按 48 字节窗口中的完整扩展报文快照解析，最多 11 个对象，跳过空槽。
拒绝不完整、超长或非首块快照；不主动切换 28 V 来获取 EPR 能力。
EPR 实际缓存布局、芯片版本以及电源兼容性仍需上板验证。
主机测试通过：PPS/AVS 上下限、每一步 NACK、写入顺序、确认/取消、源变化、
SPR AVS 解析和合成 EPR 快照；完整 WCH 交叉编译、链接通过。未烧录硬件。

左右键连发：短按一次移动/调整一步；按住 400 ms 后每 100 ms 重复一步，
松手停止。适用于菜单、列表及电压编辑；PPS/AVS 每步仍为 0.10 V，
到上下限停止增加/减少，调整期间不发送请求，仍需短按确认。

PPS/AVS 电压申请采用居中弹窗，背景保留能力列表并弱化显示。
左右键（支持长按连发）调整电压，短按确认键执行 OK 并发送请求，
长按返回取消弹窗、不发送请求；关闭后保留原列表选择位置。

调压弹窗与设置窗口采用相同的 102x32 外框和 92x7 进度条，
按源能力允许范围映射进度，显示当前目标电压；按确认键发送，长按取消。
列表底部删除 PDO/SET 电压详情，保留 SENT/错误等状态与 VBUS。
