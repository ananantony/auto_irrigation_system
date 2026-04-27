# 阳台分区自动灌溉 — STM32CubeMX 工程配置表

| 项目 | 内容 |
|------|------|
| 版本 | V1.4 |
| 依据 | `阳台灌溉系统软件设计文档.md`（V2.1 裸机+USART1+TIM2 PWM）、`阳台灌溉系统硬件设计文档.md`（§5 引脚）、`STM32F103C8T6原理图.pdf`（核心板占用引脚） |
| 芯片 | **STM32F103C8Tx**（LQFP-48，与 核心板 料单 一致） |
| 用途 | 在 **STM32CubeMX** 中按本表勾选/填参，生成 与 成册 一致 的 初始 工程；**具体 菜单 名** 以 你 安装 的 **MX 版本** 为准（6.x/7.x 类同） |

---

## 1. 新建 工程

1. **File → New Project**（或 启动 页 **ACCESS TO MCU SELECTOR**）。  
2. **Part Number** 选 **STM32F103C8**（或 直接 选 **STM32F103C8T6**）。  
3. **双 击** 目标 芯片 → 进入 引脚/外设 视图。

---

## 2. 系统 与 调试

| 项 | CubeMX 中 操作 / 目标 |
|----|------------------------|
| 调试 接口 | **SYS → Debug: Serial Wire**（保留 **PA13=SWDIO、PA14=SWCLK**；**勿** 选 **No Debug**） |
| 时基 | **Timebase Source** 对 **裸机+HAL** 时 常见 为 **SysTick**；若 选 **其他** 定时器 作 时 基 则 **与 TIM2 泵 PWM 分开**（**推荐** 保持 **SysTick**，与 软件 文档 中 **1ms tick** 一致） |
| 电源/电压 监测 | 依 板 子：若 **无** 独立 电源 管理 可 **不** 使能 低 电压 检测/VDDA 监测（**默认** 常 可） |

**不得** 把 **PA0～5、PA9/10** 挪作 **SWD 以外 冲突** 用途。

**最小外设原则（V1.4 修订）**：ioc 中**不要额外把未使用的 `PB*`、`PD*` 作为 GPIO** 勾进来；但 **`PD0/PD1` 在 F103 上是 HSE `OSC_IN/OSC_OUT` 的物理脚位**，启用 HSE 时 Cube 自动使能 `__HAL_RCC_GPIOD_CLK_ENABLE()` 属于**正常行为，不必去除**。

### 2.1 核心板已占用/默认连接的引脚（来自 `STM32F103C8T6原理图.pdf`）

- **HSE 外部晶振（8MHz）**：`OSCIN/OSCOUT` 已接 **8MHz 晶振（Y2）+ 20p 电容**。  
  - CubeMX：在 **RCC** 中选 **HSE = Crystal/Ceramic Resonator**（优先按此配置时钟）。  
- **LSE 外部晶振（32.768kHz）**：`PC14/PC15` 已接 **32.768k（Y3）+ 20p**（常用于 RTC）。  
  - 若你不启用 RTC，可不在 CubeMX 开 LSE，但 **PC14/PC15 不建议再当普通 GPIO 使用**。  
- **USB 物理连接**：`PA11/PA12` 已接到 USB Micro 口（含 20Ω 串联与上拉/配套电阻）。  
  - 本灌溉方案不需要 USB：CubeMX **不要启用 USB FS**，同时 **不建议把 PA11/PA12 用作业务 GPIO**（避免与板上 USB 电路互相影响）。  
- **板载 LED（心跳灯）**：`PC13` 接 LED。  
  - 常见接法为 **VCC3V3 → 电阻 → LED → PC13**，因此 **PC13 输出低 = 亮**、输出高 = 灭（以实测为准）。  
  - 本方案**使用 PC13 作为心跳灯**：CubeMX 配为 **GPIO_Output**（见 §4 与 §5.1.1）。
- **复位/启动**：`NRST` 有复位键；`BOOT0/BOOT1` 有上拉/下拉电阻网络。  
  - CubeMX 无需特别配置，但在下载/启动异常时优先检查 **BOOT0/BOOT1** 跳帽/电平。

---

## 3. 时钟（Clock）

| 项 | 建议 |
|----|------|
| 输入 时钟 | **按原理图：HSE=8MHz 外部晶振（Y2）**；若你这块板晶振损坏/未焊，可临时改用 **HSI** 跑通（但频率精度与串口误差需评估） |
| 系统 时钟 | **HCLK=72MHz** 为 F103 常见 最 大；在 **Clock Configuration** 页 点 **HCLK** 到 **72M**，让 MX **自 动 选 PLL** |
| APB1 | F103 上 **TIM2** 在 **APB1** 总线 上，**注意 分 频 后 定时 器 时 基**（**TIM2 计数 时钟** 在 MX 的 **Parameter Settings** 里 会 显示/可 算，见 下 节） |

**泵 PWM 8～20kHz 与 软件**（软件 成册 建议 约 **10k**、**占空 比 千 分 比 分辨率 约 1000**）：  
- 在 **APB1 定时 器 时钟 已知** 的 前 提 下：设 **ARR=999** 则 周期=1000 个 计数；由 **f_tim** 得 **f_pwm = f_cnt / 1000**。例：若 **f_cnt=10MHz** → 载 频 约 **10kHz**。（**具体 在 MX 中 填** `Prescaler+Period` 调 到 目标 频 段 即可。）

---

## 4. 外设 一览（**必 配**）

| 外设 | 引脚/模式 | CubeMX 中 主要 选择 |
|------|------------|---------------------|
| **GPIO** 泵 继电 | **PA1** = `GPIO_Output` | **Label**：`RLY_PUMP_CH1`；**低电平吸合**，初始 **High**（见 **5.1**） |
| **GPIO** 区阀 1～4 | **PA2~PA5** = `GPIO_Output` | **Label**：`RLY_VALVE_Z1`、`RLY_VALVE_Z2`、`RLY_VALVE_Z3`、`RLY_VALVE_Z4` |
| **TIM2** PWM（泵） | **PA0** = `TIM2_CH1` | **Label**：`PWM_PUMP_TIM2_CH1`；模式 **PWM Generation CH1** |
| **USART1**（日志/命令） | **PA9** = `USART1_TX`；**PA10** = `USART1_RX` | **Label**：`USART1_TX_LOG`、`USART1_RX_CMD`；模式 **Asynchronous**；**8N1 115200** |
| **GPIO** 心跳灯 | **PC13** = `GPIO_Output` | **Label**：`LED_HEARTBEAT_PC13`；多为**低电平点亮**（见 §2.1 与 §5.1.1） |
| **NVIC** | 见 第 6 节 | **USART1 全 局 中 断 使 能**（RX 中 断 用） |

**勿** 在 未 改 成册 前 开 **Remap 把 PA9/10 挪 走**。

---

## 5. 参数 细节（在 各 外设 **Parameter Settings**）

### 5.1 GPIO（PA1～PA5）

- **Output level**：继电器 **不 吸 合/释 放** 时 为 **高 电 平**（**低 电 平 吸 合**）→ 初 始 **High**。  
- **Mode**：**Push-Pull**（**推 挽**）。  
- **GPIO speed**：**Low** 或 **Medium** 可（继电器 不 是 高 速 信 号）。  
- **Pull-up/pull-down**：一 般 **No pull**（依 你 模 块 是 否 有 上 拉；**以 实 物** 为 准）。

**继电器触发极性（本项目定版）**：

- 继电器模块跳线帽：**COM–L（低电平触发 / Active-Low）**。  
- STM32 GPIO：**低电平 = 吸合**，高电平 = 释放。  
- 因此上电建议把 PA1～PA5 初始电平设为 **High**（全部继电器释放）。

### 5.1.1 GPIO（PC13 心跳灯）

- **Mode**：`GPIO_Output`，**Push-Pull**。  
- **GPIO speed**：**Low**。  
- **Output level（初始电平）**：建议 **High（灭）**，上电后由固件按节拍翻转（如 500ms 翻转一次）。  
- **极性**：若原理图为 **VCC→LED→PC13**，则 **Low 亮 / High 灭**（固件中封装 `LedHeartbeat_Set(bool on)` 时做反相更清晰）。

---

## 8A. 全引脚分配总表（按 STM32F103C8T6 LQFP48 + 核心板原理图）

> 说明：本表用于在 CubeMX 里避免“选了一个功能却碰到核心板已连外设/晶振/USB”的情况。  
> - **本项目分配**：对应灌溉系统所用功能。  
> - **未分配但可用**：给后续扩展（液位、压力、I2C 传感器等）的推荐方向。  
> - 对于核心板“仅引出到排针”的脚，本表按“可用”处理。

| 引脚 | 核心板连接/占用（原理图要点） | 本项目分配（CubeMX） | 未分配但可做什么（举例） |
|------|------------------------------|----------------------|--------------------------|
| VBAT | 引出/供 RTC 备电 | 未用 | 备电/RTC（若启用） |
| PC13 | 板载 LED（多为低电平点亮） | **GPIO Output：心跳灯** | 故障灯、状态灯 |
| PC14 | LSE 晶振 | 保留 | RTC/LSE |
| PC15 | LSE 晶振 | 保留 | RTC/LSE |
| OSCIN/OSCOUT | HSE 8MHz 晶振 | RCC：HSE Crystal | 系统时钟基准 |
| NRST | 复位键 | SYS：保留 | 复位 |
| PA0 | 引出到排针；可复用 TIM2_CH1 | **TIM2_CH1 PWM：泵** | ADC_IN0、输入捕获 |
| PA1 | 引出；GPIO | **GPIO：CH1 泵继电** | ADC_IN1、TIM2_CH2 |
| PA2 | 引出；GPIO | **GPIO：阀1** | USART2_TX（如改串口） |
| PA3 | 引出；GPIO | **GPIO：阀2** | USART2_RX |
| PA4 | 引出；GPIO | **GPIO：阀3** | SPI1_NSS、DAC（无） |
| PA5 | 引出；GPIO | **GPIO：阀4** | SPI1_SCK、ADC_IN5 |
| PA6 | 引出 | 未用 | TIM3_CH1、ADC_IN6 |
| PA7 | 引出 | 未用 | TIM3_CH2、ADC_IN7、SPI1_MOSI |
| PA8 | 引出 | 未用 | TIM1_CH1（备用 PWM） |
| PA9 | 引出；USART1_TX | **USART1_TX：日志** | 也可做 TIM1_CH2（不建议与串口混） |
| PA10 | 引出；USART1_RX | **USART1_RX：命令** | — |
| PA11 | 接 USB D- 电路 | 保留（不启用 USB） | USB FS（若未来做） |
| PA12 | 接 USB D+ 电路 | 保留（不启用 USB） | USB FS（若未来做） |
| PA13 | SWDIO | SYS：SWD | 调试 |
| PA14 | SWCLK | SYS：SWD | 调试 |
| PA15 | 引出 | 未用 | SPI1_NSS（重映射）、TIM2_CH1（重映射） |
| PB0 | 引出 | 未用 | ADC_IN8 |
| PB1 | 引出 | 未用 | ADC_IN9 |
| PB2/BOOT1 | 启动相关/引出 | 保留 | 不建议业务占用 |
| PB3 | 引出 | 未用 | SPI1_SCK（重映射）、JTDO（注意 JTAG） |
| PB4 | 引出 | 未用 | SPI1_MISO（重映射）、NJTRST（注意 JTAG） |
| PB5 | 引出 | 未用 | SPI1_MOSI（重映射）、I2C1_SMBA |
| PB6 | 引出 | 未用 | I2C1_SCL、TIM4_CH1 |
| PB7 | 引出 | 未用 | I2C1_SDA、TIM4_CH2 |
| PB8 | 引出 | 未用 | I2C1_SCL（重映射）、TIM4_CH3 |
| PB9 | 引出 | 未用 | I2C1_SDA（重映射）、TIM4_CH4 |
| PB10 | 引出 | 未用 | USART3_TX、I2C2_SCL |
| PB11 | 引出 | 未用 | USART3_RX、I2C2_SDA |
| PB12~PB15 | 引出 | 未用 | SPI2、TIM1（部分重映射） |
| BOOT0 | 启动相关跳线 | 保留 | 不建议业务占用 |
| VDD/VSS/VDDA/VSSA | 供电与模拟地 | — | — |

### 5.2 TIM2 — Channel1 PWM（PA0）

- **Channel**：**PWM Mode**（或 与 版本 相同 意 的 **PWM Output CH1**）。  
- **预 分 频 与 周 期**：在 **使 APB1 定时 器 时钟=目标** 下，调 **Prescaler、Counter Period(ARR)**，使 **PWM 频率** 落在 **8～20kHz** 软 成册 范围；**Period** 取 **999** 可 得 千 分 比 占 空 比 步 进。当前工程 `PSC=6 / ARR=999` → 约 **10.29 kHz**（APB1 定时器 72 MHz）。  
- **CH Polarity** / **CH Idle State**：**与 MOS 调 速 板** 的 **有效 高/低 电 平** 一 致（多 为 **高 有 效**；**不 一 定** 在 MX 可 看 到，**以 实 物** 在 `main` 里 反 相 为 后 手）。  
- **Pulse(初始 占 空)**：先 **0** 或 极 小，防 上 电 起 转。
- **Trigger Output (TRGO) = Disable / Reset**（**V1.4 新增**）：本设计**不**使用 TIM2 做主定时触发；当前 Cube 生成的 `TIM_TRGO_OC2REF` 属冗余，应在 ioc 的 **TIM2 → Parameter Settings → Trigger Output (TRGO) Parameters → Master/Slave Mode = Disable，Trigger Event Selection = Reset** 改回并重生成，以免他人误接 TRGO → ADC/DAC。
- **Auto-reload preload**：可保持 **Disable**（本项目不在运行中改 ARR）。

### 5.3 USART1（PA9/PA10）

- **Baud Rate**：**115200**。  
- **Word Length / Parity / Stop**：**8N1**（8 位 数 据、**无 校 验**、1 位 停 止）。  
- **模式**：**全 双 工** 异步；**不** 必 在 MX 中 开 硬件 流 控 若 未 接 **RTS/CTS**。
- **PA10（RX）GPIO 设置 = Pull-up（V1.4 新增）**：在 ioc 左侧 Pinout 视图 **右键 PA10 → GPIO mode / Pull-up**，或在 **GPIO 配置页** 把 `USART1_RX` 的 `Pull-up/Pull-down` 设为 **Pull-up**；避免 RX 在 USB 串口未连时**浮空**被外界干扰产生随机字节/ORE。Cube 生成后 `usart.c` 中应体现 `GPIO_InitStruct.Pull = GPIO_PULLUP;`。
- **PA9（TX）** 保持 **Alternate Function Push-Pull**，速度 **High**（Cube 默认即可）。

### 5.4 DMA（**可选**）

- 成册 未 强 制。若 日 后 **大 块** 收发 可 加 **USART1 TX/RX DMA**；**初 版 裸机 调试** 常 **不 开**。

---

## 6. 中断 优先级（NVIC）

| 中 断 | 建议 优先级 关系 |
|--------|-----------------|
| **SysTick**（**若** 为 HAL 时 基） | 固 有 用 于 **HAL tick**，一 般 **不** 在 用 里 **printf**（与 成册 一 致） |
| **USART1** | 设 **中 高**（保证 **不 大 面 积 丢 收**）；**不** 必 和 **TIM2** 抢 **最高 级**，依 你 **抢占 位数**（F103 常 **4 位 分组**）在 **0～15** 间 分 一 下 即 可 |
| **其他** | **勿** 关 **全局 中 断** 长时间 |

### 6.1 本项目推荐的“可直接填”数值（STM32F103C8T6）

- **NVIC Priority Group**：选 **Group 4**（**4 bits Pre-emption Priority，0 bits SubPriority**）。  
- **USART1 global interrupt**：**Enable**，**Pre-emption Priority = 6**（SubPriority 不用/无）。  
- **SysTick**：若工具允许设置优先级，建议 **Pre-emption Priority = 15**（最低）。  
- **TIM2**：PWM 输出不需要中断，**不启用** `TIM2 global interrupt`。  
- **IWDG（本版不启用；Phase 2 再评估）**：本项目**有 CH1 硬切断 + 米家插座总开关**作硬安全兜底，且开发阶段 IWDG 在断点处会误复位，**本版 ioc 不勾 IWDG**；若 Phase 2 启用，参数建议 `Prescaler=64, Reload=625` ≈ **1 s**（LSI ≈40kHz），**主循尾**喂 `HAL_IWDG_Refresh(&hiwdg)`，**禁止** ISR 内喂。

> 约束：**不要在任何中断里 `printf`**；USART1 RX ISR 仅“收字节→环形缓冲/置标志”。若后续加入“紧急停机外部中断/看门狗相关”，可把其 Pre-emption Priority 设为 **3～4**，USART1 仍保持 **6**。

---

## 7. 工程/代码 生成（Project Manager）

| 项 | 建议 |
|----|------|
| **Toolchain** | 与 你 本 地 一 致：**MDK-ARM (Keil5)** 或 **STM32CubeIDE** 或 **Makefile** 等 |
| **Project Name/Location** | 自 选 |
| **Code Generator** | **在 每 一 个 外设 产 生 一 对 `.c/.h**`（**不** 全 放 `main`）；**不** 覆 盖 用 产 的 `User` 区 代 码（**保留 `USER CODE` 节**） |
| **Library** | **HAL** 与 成册/库 一 致（**不** 强 制 LL 除 你 有 意 更 改） |
| **Heap/Stack** | 软 成册 建议 **主 栈 约 1.5～2K**、**可 0 heap**；在 **项目 链接/启动 文件 或 工程 选项** 中 设（**不** 一 定 在 **MX 单 页 写 全**） |

**生成 后 必 做**（不 是 MX 一 格）：在 **`stm32f1xx_it.c`** 里 **把 `USART1_IRQHandler` 中 的 `HAL_UART_IRQHandler` 等** 与 你 的 **环形 缓冲/回调** 对 上（或 **在 `/* USER CODE BEGIN` 中** 调 `bsp`）。

---

## 8. 引脚 与 成册 对照表（一 目 一 行）

| 引脚 | CubeMX 功能 | 推荐 Label | 成册/硬件 |
|------|-------------|-----------|-----------|
| **PA0** | TIM2_CH1 | `PWM_PUMP_TIM2_CH1` | 泵 **MOS PWM+** |
| **PA1** | GPIO Out | `RLY_PUMP_CH1` | 继电 **CH1 泵** |
| **PA2** | GPIO Out | `RLY_VALVE_Z1` | 区 **阀 1** |
| **PA3** | GPIO Out | `RLY_VALVE_Z2` | 区 **阀 2** |
| **PA4** | GPIO Out | `RLY_VALVE_Z3` | 区 **阀 3** |
| **PA5** | GPIO Out | `RLY_VALVE_Z4` | 区 **阀 4** |
| **PA9** | USART1_TX | `USART1_TX_LOG` | 串口 **发/日志** |
| **PA10** | USART1_RX | `USART1_RX_CMD` | 串口 **收/命令** |
| **PC13** | GPIO Out | `LED_HEARTBEAT_PC13` | 板载 LED **心跳灯** |
| **PA13** | **SWDIO**（**SYS-Debug: SW**） | （保留） | **ST-Link** |
| **PA14** | **SWCLK** | （保留） | **ST-Link** |

**原理图建议保留/避免复用（本项目不使用）**：

- **PC13**：板载 LED。  
- **PC14/PC15**：LSE 32.768k 晶振。  
- **PA11/PA12**：USB D-/D+ 相关电路。  
- **NRST/BOOT0/BOOT1**：启动/复位网络。

**未使用**的其它引脚：可在 **GPIO** 里设为 **输入浮空** 或 **模拟**（依你的 EMC 习惯）；不必全都强拉定值，除非成册/硬件另有要求。

---

## 9. 可 选 后 续（**非** 首 次 MX 必 开）

- **IWDG**：**独 立 看 门 狗** 若 你 在 **互锁/主 循 尾** 喂 狗。  
- **Flash**：**模拟 EEPROM** 写 **最 后 1～2 页** 在 **成册 里** 提 及，**MX 里** 只 需 知 **不 要 在 生 成 的 全 片 布 满 不 能 自 定 的 地 址 冲 突**；**分 区** 在 链 接 或 用 户 里 实 作。  
- **RTC/VBAT**：**总 设** 未 强 制 米 家 掉 电 后 定 时；**不** 必 在 首 版 开。  
- **CH6/PA6/7**：**硬件** 上 **预留** 液 位 等 时 再 在 **MX 加 GPIO**。

---

## 10. 生成 后 与 固件 的 对 应（**提醒**）

1. **TIM2 占 空 比** 在 运 行 中 **只** 经 **`__HAL_TIM_SET_COMPARE`** 等 **调 CCR**（与 **成册 泵 曲线** 一 致）。  
2. **继电/阀** 仅 经 **GPIO 写 电 平**；**互锁** 在 **`safety_check` + 状态 机** 不 是 **MX 配 一 个 就 有**。  
3. **USART** **RX 非 阻 塞**：**在 `HAL_UART` 的 回调 或 中断+环形 缓冲** 实 作（**成册 §5**），**不** 依 赖 仅 轮 询 `main` 里 没有 开 中 断。  
4. 若 **HSE 不 工** 或 板 为 **8MHz/无 外 部**，在 **实际 调 时** 改 **RCC** 为 **内部 HSI 72M** 或 按 分 路 说 明**。

---

**文档 结束。**
