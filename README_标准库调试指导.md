# STM32F103C8T6 智能生态缸标准库工程

这是不依赖 CubeMX、HAL 和 ESP8266 的 Keil 标准库版本。可以直接打开：

`Keil/Moss_Controller_SPL.uvprojx`

工程已经加入用户代码、启动文件、CMSIS 和项目所需的精简 STM32F10x 标准库兼容驱动。
代码使用传统 `RCC_*`、`GPIO_*`、`ADC_*`、`I2C_*`、`TIM_*`、`USART_*` 接口。

## 1. 首次打开 Keil

1. 安装 Keil MDK 和 `STM32F1xx_DFP` 设备包。
2. 打开 `Keil/Moss_Controller_SPL.uvprojx`。
3. 在 Options for Target -> Debug 选择 ST-Link Debugger，接口选择 SWD。
4. 编译并下载。PB4 用作水泵 1，代码已关闭 JTAG 并保留 SWD。
5. 使用 OpenMV 串口网络作为调试串口，参数为 `115200, 8N1`：
   - H2 第 6 脚 `TX_32/PB10/USART3_TX` 接 USB 转串口模块 RX；
   - H2 第 5 脚 `RX_32/PB11/USART3_RX` 接 USB 转串口模块 TX；
   - H2 第 1 或第 2 脚 GND 接 USB 转串口模块 GND。

USB 转串口模块必须使用 3.3 V TTL 电平。建议主板单独供电，调试模块只连接 TX、RX 和 GND，
不要同时向主板接入串口模块 VCC。调试期间不要同时连接 OpenMV。

本工程不需要执行 CubeMX 配置，也不需要手动添加源文件。若 Keil 提示找不到设备，只需安装
STM32F1xx 设备包。

## 2. 默认安全模式

`User/Inc/app_config.h` 中默认：

```c
#define APP_TEST_STAGE 2U
#define CLOCK_USE_HSE  0U
```

Stage 2 只读取传感器并通过串口输出，不会自动启动水泵、风扇或灯板。首次上电建议断开水泵、
风扇和灯板负载。

默认使用内部 HSI 加 PLL，系统时钟为 64 MHz，可绕开外部晶振问题。确认晶振稳定后，将
`CLOCK_USE_HSE` 改为 `1U`，使用外部 8 MHz 晶振和 72 MHz 系统时钟。

## 3. PCB 实际引脚

| 功能 | STM32 引脚 | 控制方式 |
|---|---:|---|
| 串口调试/OpenMV 接口 | PB10 / PB11 | USART3 |
| LCD | PB6 / PB7 | I2C1，地址 0x3F |
| DHT11 | PB14 | 单总线 |
| 光照传感器 | PA5 | ADC1_IN5 |
| 土壤湿度 AO | PA6 | ADC1_IN6 |
| 冷白光 | PA8 | TIM1_CH1 PWM |
| 暖白光 | PA11 | TIM1_CH4 PWM |
| 风扇继电器 | PB1 | 开关 |
| 水泵 1 继电器 | PB4 | 开关 |
| 水泵 2 继电器 | PB5 | 开关 |
| 蜂鸣器 | PC13 | 开关 |

映射来自 PCB Gerber 包中的 `FlyingProbeTesting.json`，不是按网络名称猜测。

## 4. 分阶段测试

在 `User/Inc/app_config.h` 修改 `APP_TEST_STAGE` 后重新编译。

| 阶段 | 测试内容 | 自动动作 |
|---:|---|---|
| 1 | 主控最小系统与串口心跳 | 无 |
| 2 | DHT11、土壤湿度、光照串口输出 | 无 |
| 3 | 传感器与 128x32 LCD | 无 |
| 4 | 冷白、暖白日出日落演示 | 灯板 |
| 5 | 风扇、水泵 1、水泵 2、蜂鸣器顺序测试 | 继电器 |
| 6 | 传感器、LCD、灯光、定时风扇和水泵 1 联调 | 全部 |

建议严格按照 1 到 6 测试。Stage 5 先只观察继电器指示灯和吸合声，确认无误后再接负载和水路。

## 5. 串口输出与命令

Stage 2 正常输出示例，通过 PB10/PB11 的 USART3 输出：

```text
[DATA] T=24C H=72% DHT=OK soil=2840(30%) light=1560(66%) P1=0 P2=0 FAN=0 CW=0% WW=0%
```

可输入：

```text
status
lcd scan
led 20 80
led auto
led off
fan on
fan off
p1 on
p1 off
p2 on
p2 off
beep
```

## 6. 传感器校准

土壤湿度和光照百分比必须根据实物校准。记录土壤探针干燥、目标湿润状态以及光敏模块遮光、
明亮状态的 ADC 原始值，然后修改：

```c
#define SOIL_RAW_DRY
#define SOIL_RAW_WET
#define LIGHT_RAW_DARK
#define LIGHT_RAW_BRIGHT
```

当前土壤模块使用 AO 模拟量。LM393 电阻式土壤探针长期通电容易腐蚀，后续建议增加探头电源
开关或换用电容式湿度探头。

## 7. 电气限制

- 冷白和暖白灯板使用 AO3400A MOSFET，可进行 1 kHz PWM 调光。
- 风扇和两个水泵经过 ULN2003A 与继电器，只能定时开关，不能高频 PWM 调速。
- DHT11 数据线由 PCB 上的 4.7 k 电阻上拉至 5 V。代码仅将 PB14 配置为开漏拉低或浮空输入，
  不会推挽输出高电平。
- 旧 LCD 使用地址 `0x3F` 和特殊初始化指令，并不是常见 SSD1306 初始化流程。
- Stage 6 中水泵和风扇时间仅用于工程联调，接水测试前必须确认流量、排水和漏水风险。

## 8. 工程结构

```text
Keil/                                  可直接打开的 Keil 工程
User/Inc、User/Src                     应用和硬件驱动代码
Libraries/CMSIS                        STM32F103C8 CMSIS 与启动文件
Libraries/STM32F10x_StdPeriph_Driver   项目所需的精简标准库兼容驱动
```

精简标准库驱动只实现本项目实际使用的接口，便于阅读和调试。若后续需要 CAN、SPI、DMA 等更多
外设，可换成 ST 官方 STM32F10x Standard Peripheral Library 3.5.0 的完整驱动目录；用户层代码
所采用的接口形式保持兼容。
