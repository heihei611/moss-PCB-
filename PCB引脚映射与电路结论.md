# PCB 引脚映射与电路结论

| PCB 网络 | STM32F103C8T6 | 说明 |
|---|---:|---|
| AO2 | PA5 | GL5506 光敏电阻分压，ADC1_IN5 |
| AO3 | PA6 | 土壤湿度模块 AO，ADC1_IN6 |
| PB14 | PB14 | DHT11 数据 |
| I2C1_SCL / SDA | PB6 / PB7 | 128x32 LCD |
| LED_PWM1 | PA8 | 冷白光，TIM1_CH1 |
| LED_PWM2 | PA11 | 暖白光，TIM1_CH4 |
| FAN | PB1 | ULN2003A -> 风扇继电器 |
| PUMP1 | PB4 | ULN2003A -> 水泵 1 继电器 |
| PUMP2 | PB5 | ULN2003A -> 水泵 2 继电器 |
| BEEP | PC13 | ULN2003A -> 蜂鸣器 |
| TX_32 / RX_32 | PB10 / PB11 | USART3 调试串口，同时连接到 OpenMV 接口 |

- 土壤接口 CN8 同时引出 `AO3`，当前代码读取 AO，不使用 LM393 模块的 DO 阈值信号。
- 灯板两路由 AO3400A 低边 MOSFET 驱动，可进行 PWM。
- 水泵和风扇由继电器驱动，只能开关控制。
- PB4 默认属于 JTAG，必须调用 `GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE)`。
- 当前版本不初始化 ESP8266 和 OpenMV功能，但复用 OpenMV 的 PB10/PB11 串口网络进行调试。
- 调试时 `TX_32/PB10` 接 USB 转串口 RX，`RX_32/PB11` 接 USB 转串口 TX，并共地。
- 不可同时连接 OpenMV 与 USB 转串口模块，避免串口发送端冲突。
