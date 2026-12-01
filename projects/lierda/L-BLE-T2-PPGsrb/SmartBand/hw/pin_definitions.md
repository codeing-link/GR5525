# L-BLE-T2-PPGsrb 硬件引脚定义文档

> 产品型号：L-EVK-T2-GR5525I0NI  
> 版本：V1.0  
> 制图日期：2026-11-02  
> 文档说明：根据原理图（L-BLE-T2-PPGsrb-A.pdf / B.pdf）整理，按功能模块分类，方便软件开发时引用。

---

## 目录

1. [主控芯片 GR5525I0NI 引脚总览](#1-主控芯片-gr5525i0ni-引脚总览)
2. [电源系统](#2-电源系统)
3. [Flash 存储 (XQSPI/XIP)](#3-flash-存储-xqspixip)
4. [PPG 传感器 (GH3020)](#4-ppg-传感器-gh3020)
5. [加速度传感器 (SCA20H / SC7A20H)](#5-加速度传感器-sca20h--sc7a20h)
6. [温度传感器 (NST112x)](#6-温度传感器-nst112x)
7. [PMIC 电源管理 (SGM41562AXG)](#7-pmic-电源管理-sgm41562axg)
8. [RGB LED 灯](#8-rgb-led-灯)
9. [振动马达](#9-振动马达)
10. [蜂鸣器 (BEEP)](#10-蜂鸣器-beep)
11. [按键](#11-按键)
12. [触摸按键 (TK)](#12-触摸按键-tk)
13. [RF 射频 & 天线](#13-rf-射频--天线)
14. [32M 晶振](#14-32m-晶振)
15. [32.768K 低速晶振](#15-32768k-低速晶振)
16. [看门狗 (SGM706B)](#16-看门狗-sgm706b)
17. [充电接口 (POGO PIN)](#17-充电接口-pogo-pin)
18. [硬件版本识别](#18-硬件版本识别)
19. [调试/测试点 (Test Points)](#19-调试测试点-test-points)
20. [IO 分配约束说明](#20-io-分配约束说明)

---

## 1. 主控芯片 GR5525I0NI 引脚总览

芯片为 GR5525I0NI，56-pin QFN 封装。以下为完整引脚列表：

| 引脚号 | 引脚名称       | 网络/连接信号  | 功能说明                                     |
|-------:|--------------|-------------|---------------------------------------------|
| 1      | V1P0         | PWR         | PWR                                         |
| 2      | RF_TRX       | TRX_RF      | 射频收发                                     |
| 3      | VBATT_RF     | PWR         | PWR                                         |
| 4      | GPIO_0       | GPIO_0      | SWD_CLK/UART0_TX                      |
| 5      | GPIO_1       | GPIO_1      | SWD_IO/UART0_RX                       |
| 6      | GPIO_2       | CLK_TRIM    | 测试点，没有使用                              |
| 7      | GPIO_3       | SPI_CLK     | SPI 时钟 → GH3020 PPG                        |
| 8      | GPIO_4       | SPI_MOSI    | SPI 数据输出 → GH3020 PPG                    |
| 9      | GPIO_5       | SPI_MISO    | SPI 数据输入 ← GH3020 PPG                    |
| 10     | GPIO_6       | SPI_CS      | SPI 片选 → GH3020 PPG                        |
| 11     | GPIO_7       | PPG_RST     | GH3020 复位                                  |
| 12     | GPIO_8       | TEMP_SDA1   | I2C1 SDA → NST112x 温度传感器                |
| 13     | GPIO_9       | TEMP_SCL1   | I2C1 SCL → NST112x 温度传感器                |
| 14     | GPIO_10      | PMIC_SCL3   | I2C3 SCL → SGM41562 PMIC                    |
| 15     | GPIO_11      | PMIC_SDA3   | I2C3 SDA → SGM41562 PMIC                    |
| 16     | GPIO_12      | MOTO        | 振动马达控制                                  |
| 17     | VDDIO_1      | PWR         | PWR                                         |
| 18     | GPIO_13      | BOOST       | 升压 DC/DC 使能控制                           |
| 19     | GPIO_14      | WDI         | 看门狗喂狗信号                                |
| 20     | GPIO_15      | VER1        | 硬件版本识别位1                               |
| 21     | CHIP_EN      | CHIP_EN     | 芯片使能（低电平复位）                         |
| 22     | VIO_LDO_OUT  | PWR         | PWR                                         |
| 23     | DIG_1V       | PWR         | PWR                                         |
| 24     | VREG         | PWR         | PWR                                         |
| 25     | VSW          | PWR         | PWR                                         |
| 26     | VSS_BUCK     | PWR         | PWR                                         |
| 27     | VBATL        | PWR         | PWR                                         |
| 28     | 32K_N        | —           | 32.768K 晶振负端                             |
| 29     | 32K_P        | —           | 32.768K 晶振正端                             |
| 30     | MSIO_4       | BAT_AD      | 电池电压 ADC 采样                             |
| 31     | MSIO_3       | BEEP        | 蜂鸣器控制                                   |
| 32     | MSIO_2       | BLUE        | 蓝色 LED 控制                                |
| 33     | MSIO_1       | RED         | 红色 LED 控制                                |
| 34     | MSIO_0       | GREEN       | 绿色 LED 控制                                |
| 35     | TM           | —           | 测试模式                                     |
| 36     | AON_GPIO_0   | ACC_INT1    | 加速度计 中断1（Always-On GPIO）              |
| 37     | AON_GPIO_1   | ACC_INT2    | 加速度计 中断2（Always-On GPIO）              |
| 38     | AON_GPIO_2   | PMIC_INT    | PMIC 中断（Always-On GPIO）                  |
| 39     | AON_GPIO_3   | PPG_INT     | PPG 中断（Always-On GPIO）                   |
| 40     | AON_GPIO_4   | KEY1        | 实体按键（Always-On GPIO）                   |
| 41     | AON_GPIO_5   | nPFO        | 电源故障输出，接 SGM706B nPFO（Always-On GPIO）|
| 42     | AON_GPIO_6   | TK          | 触摸芯片信号返回 MCU（Always-On GPIO）        |
| 43     | XQSPI_CS     | XIP_CS      | XIP Flash 片选                               |
| 44     | XQSPI_IO3    | XIP_IO3     | XIP Flash IO3                               |
| 45     | XQSPI_CLK    | XIP_CLK     | XIP Flash 时钟                               |
| 46     | XQSPI_IO2    | XIP_IO2     | XIP Flash IO2                               |
| 47     | XQSPI_IO1    | XIP_IO1     | XIP Flash IO1                               |
| 48     | XQSPI_IO0    | XIP_IO0     | XIP Flash IO0                               |
| 49     | GPIO_24      | TX3         | 串口 UART3 TX                               |
| 50     | GPIO_25      | RX3         | 串口 UART3 RX                               |
| 51     | GPIO_16      | VER0        | 硬件版本识别位0                               |
| 52     | GPIO_30      | ACC_SCL0    | I2C0 SCL → SCA20H 加速度计                  |
| 53     | GPIO_26      | ACC_SDA0    | I2C0 SDA → SCA20H 加速度计                  |
| 54     | VDD_AMS      | PWR         | PWR                                         |
| 55     | 32M_P        | —           | 32MHz 晶振正端                               |
| 56     | 32M_N        | —           | 32MHz 晶振负端                               |
| EP     | GND          | GND         | 裸露散热焊盘                                  |

---

## 2. 电源系统

### 2.1 升压 DC/DC：SGM66099A-ADJYTDI6G (U1) → VLED (4.5V)

| 芯片引脚 | 引脚名 | 网络    | 说明                                        |
|---------|--------|-------|---------------------------------------------|
| 1       | GND    | GND   | 地                                           |
| 2       | VOUT   | VLED  | 升压输出（4.5V）                              |
| 3       | FB     | —     | 反馈（R1=287kΩ, R4=1MΩ 设置输出电压）         |
| 4       | EN     | BOOST | 使能控制，由 MCU GPIO_13 驱动                 |
| 5       | SW     | —     | 开关节点                                      |
| 6       | VIN    | VSYS  | 输入电源                                      |
| EP      | —      | GND   | 散热焊盘                                      |

> 电压配置（调整 R1/R4）：5.0V: R33=1M, R32=249K；4.5V: R33=1M, R32=287K；4.0V: R33=1M, R32=332K

**MCU 控制引脚：**

| MCU 信号 | MCU GPIO      | 功能                                       |
|---------|-------------|------------------------------------------|
| BOOST   | GPIO_13 (18) | 控制升压使能（连接 U1 SGM66099A 的 EN 脚） |

### 2.2 LDO 3.3V：SGM2047A-3.3XN5G (U3)

| 引脚 | 引脚名 | 网络  | 说明       |
|-----|--------|------|----------|
| 1   | IN     | VSYS | 输入       |
| 2   | GND    | GND  | 地        |
| 3   | EN     | —    | 使能       |
| 4   | NC     | —    | 悬空       |
| 5   | OUT    | 3V0  | 3.3V 输出 |

---

## 3. Flash 存储 (XQSPI/XIP)

**芯片：ZB25VQ128DJSG (U6)** — 128Mbit SPI NOR Flash

| 芯片引脚 | 引脚名      | 网络      | MCU 引脚          | 说明           |
|---------|-----------|---------|-----------------|--------------|
| 1       | CS#       | XIP_CS  | XQSPI_CS (43)   | 片选（低有效）  |
| 2       | SO(IO1)   | XIP_IO1 | XQSPI_IO1 (47)  | 数据 IO1      |
| 3       | WP#(IO2)  | XIP_IO2 | XQSPI_IO2 (46)  | 写保护/IO2    |
| 4       | VSS       | GND     | —               | 地            |
| 5       | SI(IO0)   | XIP_IO0 | XQSPI_IO0 (48)  | 数据 IO0      |
| 6       | SCLK      | XIP_CLK | XQSPI_CLK (45)  | 时钟           |
| 7       | HOLD#(IO3)| XIP_IO3 | XQSPI_IO3 (44)  | 保持/IO3      |
| 8       | VCC       | DIG_1V  | —               | 1V 核心电源    |
| EP      | —         | GND     | —               | 散热焊盘        |

---

## 4. PPG 传感器 (GH3020)

**芯片：GH3020 (U2)** — 心率/血氧 PPG 传感器，子板 B（L-BLE-T2-PPGsrb-B.pdf）

通信接口：**SPI**（默认）或 **I2C**（通过 IICEN 切换）

| 芯片引脚 | 引脚名         | 网络       | MCU 信号         | MCU GPIO      | 说明                     |
|---------|-------------|----------|----------------|-------------|------------------------|
| A5      | MOSI/SDA    | SPI_MOSI | SPI_MOSI       | GPIO_4 (8)  | SPI 数据输出 / I2C SDA  |
| A6      | MISO        | SPI_MISO | SPI_MISO       | GPIO_5 (9)  | SPI 数据输入             |
| B7      | SCLK/SCL    | SPI_CLK  | SPI_CLK        | GPIO_3 (7)  | SPI 时钟 / I2C SCL      |
| B6      | CSN         | SPI_CS   | SPI_CS         | GPIO_6 (10) | SPI 片选（低有效）        |
| A7      | INT         | PPG_INT  | PPG_INT        | AON_GPIO_3 (39) | 中断输出              |
| D3      | RESET       | PPG_RST  | PPG_RST        | GPIO_7 (11) | 复位（低有效）            |
| C5      | IICEN       | IICEN    | —              | —           | I2C 使能，默认拉低（高=I2C，低=SPI） |
| C4      | VDDIO       | VDDIO    | —              | —           | 数字 IO 电源（1.8V）      |
| F4      | AVDD        | AVDD     | —              | —           | 模拟电源（3.3V）          |
| D6/E6/D7/E7/F5/F6/F7 | LED1~LED7 | VLED | — | —      | LED 驱动，接 4.5V VLED  |
| D1/E2/D2/E1/C1/C2 | PD0A~PD3C | —     | —              | —           | 光电探测器               |
| F2      | VREF        | VREF     | —              | —           | 参考电压输出              |
| F3      | VBG         | VBG      | —              | —           | 带隙参考                  |
| B4      | OSCIN       | —        | —              | —           | 外部时钟输入（可悬空）     |
| B5      | SYNC        | —        | —              | —           | 同步信号（可悬空）         |
| C6/C7/E3 | DGND/LGND/SGND | GND | —             | —           | 数字/LED/模拟地           |

**MCU 侧 SPI 引脚映射（已确定）：**

| MCU 信号 | MCU GPIO      | 功能            |
|---------|-------------|---------------|
| SPI_CLK  | GPIO_3 (7)  | PPG SPI 时钟   |
| SPI_MOSI | GPIO_4 (8)  | PPG SPI 数据出  |
| SPI_MISO | GPIO_5 (9)  | PPG SPI 数据入  |
| SPI_CS   | GPIO_6 (10) | PPG SPI 片选   |
| PPG_INT  | AON_GPIO_3 (39) | PPG 中断   |
| PPG_RST  | GPIO_7 (11) | PPG 复位       |

> 注意事项：
> - LED 通道可从 LED[0:7] 中选择，需要同时点亮的 LED 需分别连到 LED[0:3] 和 LED[4:7] 中各一个。
> - AVDD 推荐 3.3V；VDDIO 推荐 1.8V；VLED 推荐 4.5V（本设计）。

---

## 5. 加速度传感器 (SCA20H / SC7A20H)

**芯片：SCA20H / SC7A20H（U2，兼容设计）** — 三轴加速度计，主板 A

通信接口：**I2C0**

| 芯片引脚 | 引脚名   | 网络      | MCU 信号  | MCU GPIO       | 说明                      |
|---------|--------|---------|---------|--------------|--------------------------|
| 12      | SCK_SCL| ACC_SCL0| ACC_SCL0| GPIO_30 (52) | I2C0 时钟                  |
| 2       | DIN_SDA| ACC_SDA0| ACC_SDA0| GPIO_26 (53) | I2C0 数据                  |
| 1      | DOUT_A1 | —       | —       | —            | 从机地址配置（芯片内部默认上拉） |
| 6      | NC/INTN1 | ACC_INT1| ACC_INT1| AON_GPIO_0 (36) | 中断1                   |
| 5       | INTN2 | ACC_INT2| ACC_INT2| AON_GPIO_1 (37) | 中断2                   |
| 10      | CSN    | —       | —       | —            | SPI 片选（芯片内部默认上拉） |
| 3       | VDDIO  | 3V0     | —       | —            | IO 电源                    |
| 4       | VPP    | —       | —       | —            | 编程电源（悬空）              |
| 7       | VDD    | 3V0     | —       | —            | 核心电源                    |
| 9       | GND    | GND     | —       | —            | 地                         |

**MCU 侧 I2C0 引脚：**

| MCU 信号  | MCU GPIO        | 说明           |
|----------|----------------|--------------|
| ACC_SCL0 | GPIO_30 (52)   | 加速度计 SCL   |
| ACC_SDA0 | GPIO_26 (53)   | 加速度计 SDA   |
| ACC_INT1 | AON_GPIO_0 (36) | 加速度计中断1  |
| ACC_INT2 | AON_GPIO_1 (37) | 加速度计中断2  |

---

## 6. 温度传感器 (NST112x)

**芯片：NST112x (U1，子板 B)** — 数字温度传感器，SOT-23-4

通信接口：**I2C1**

| 芯片引脚 | 引脚名 | 网络      | MCU 信号   | MCU GPIO     | 说明      |
|---------|-------|---------|----------|------------|---------|
| A1      | VDD   | VDDIO   | —        | —          | 电源      |
| A2      | GND   | GND     | —        | —          | 地        |
| B1      | SDA   | TEMP_SDA| TEMP_SDA1| GPIO_8 (12) | I2C1 SDA |
| B2      | SCL   | TEMP_SCL| TEMP_SCL1| GPIO_9 (13) | I2C1 SCL |

**MCU 侧 I2C1 引脚：**

| MCU 信号   | MCU GPIO     | 功能            |
|-----------|------------|---------------|
| TEMP_SDA1 | GPIO_8 (12) | 温度传感器 SDA  |
| TEMP_SCL1 | GPIO_9 (13) | 温度传感器 SCL  |

---

## 7. PMIC 电源管理 (SGM41562AXG)

**芯片：SGM41562AXG/TR (U4)** — 电池充电管理 PMIC

通信接口：**I2C3**

| 芯片引脚 | 引脚名  | 网络       | MCU 信号   | MCU GPIO      | 说明                    |
|---------|--------|----------|----------|-------------|------------------------|
| A1      | INA    | CH+      | —        | —           | 充电正极输入（POGO PIN）  |
| A2      | SYSA   | VSYS     | —        | —           | 系统电源输出              |
| A3      | BATA   | VBAT     | —        | —           | 电池正极                 |
| B1      | NTC   | PMIC_NTC | —        | —           | 电池 NTC 温度检测，接到NTC电阻 |
| B2      | nINT  | PMIC_INT | PMIC_INT | AON_GPIO_2 (38) | 中断输出（低有效）      |
| B3      | VDD    | PMIC_VDD | —        | —           | 芯片电源                 |
| C1      | SDA    | PMIC_SDA3| PMIC_SDA3| GPIO_11 (15) | I2C3 SDA               |
| C2      | SCL    | PMIC_SCL3| PMIC_SCL3| GPIO_10 (14) | I2C3 SCL               |
| C3      | GND    | GND      | —        | —           | 地                       |

**MCU 侧 I2C3 引脚：**

| MCU 信号   | MCU GPIO       | 说明       |
|-----------|--------------|----------|
| PMIC_SCL3 | GPIO_10 (14) | PMIC SCL |
| PMIC_SDA3 | GPIO_11 (15) | PMIC SDA |
| PMIC_INT  | AON_GPIO_2 (38) | PMIC 中断 |
| PMIC_NTC  | —            | NTC 分压接 PMIC |

> NTC 计算（PMIC_VDD 基准）：
> - 25°C (10kΩ): 0.500 × PMIC_VDD  
> - 50°C (4.29kΩ): 0.330 × PMIC_VDD  
> - 0°C (27.2kΩ): 0.655 × PMIC_VDD

---

## 8. RGB LED 灯

**器件：FL18-038-R6GHB1W-D01-DT (LED1)** — 三色一体 LED  
存货编码：1409005333

| 引脚  | 颜色     | 网络  | MCU 信号 | MCU GPIO     | 限流电阻    | 说明           |
|------|---------|------|---------|------------|----------|--------------|
| R    | 红色     | RED  | RED     | MSIO_1 (33) | R23(390R) | 红色 LED     |
| G    | 绿色     | GREEN| GREEN   | MSIO_0 (34) | R36(100R) | 绿色 LED     |
| B/Y  | 蓝色     | BLUE | BLUE    | MSIO_2 (32) | R22(100R) | 蓝色 LED     |
| 公共  | 公共阳极  | VLED | —       | —           | —        | 接 4.5V VLED |

**MCU 侧 LED 控制引脚：**

| MCU 信号 | MCU GPIO     | 功能          |
|---------|------------|-------------|
| RED     | MSIO_1 (33) | 红色 LED 控制 |
| GREEN   | MSIO_0 (34) | 绿色 LED 控制 |
| BLUE    | MSIO_2 (32) | 蓝色 LED 控制 |

---

## 9. 振动马达

**器件：LCM0720A (M1)** — 振动电机  
控制：NPN 三极管 Q2 (L2N7002KLT1G) 驱动

| MCU 信号 | MCU GPIO      | 说明                  |
|---------|-------------|---------------------|
| MOTO    | GPIO_12 (16) | 高电平有效，驱动振动马达 |

驱动电路：
- MCU GPIO_12 → R10 (50Ω) → Q2 Base（L2N7002KLT1G）
- Q2 Collector → R13 (1kΩ) → D2 (LMBR140ET1G) → M1 马达
- 马达供电：VSYS

---

## 10. 蜂鸣器 (BEEP)

**器件：BUZ1 (4kHz)** — 无源蜂鸣器  
控制：NPN 三极管 Q1 (L2N7002KLT1G) 驱动

| MCU 信号 | MCU GPIO      | 说明                   |
|---------|-------------|----------------------|
| BEEP    | MSIO_3 (31) | 无源蜂鸣器，需pwm驱动 |

驱动电路：
- MCU MSIO_3 → R11 (50Ω) → Q1 Base
- Q1 Collector → R12 (1kΩ) → D1 (LMBR140ET1G) → BUZ1
- 蜂鸣器供电：VSYS

---

## 11. 按键

**器件：KEY1 (TSB24411-035W341BA)** — 实体按键  
存货编码：1414000625，双稳态，4-pin

| MCU 信号 | MCU GPIO        | 上拉               | 说明        |
|---------|---------------|-------------------|-----------|
| KEY1    | AON_GPIO_4 (40) | R34(10kΩ) → 3V0  | 按下低电平  |

---

## 12. 触摸按键 (TK)

**芯片：AW93001DDNR (U4，子板 B)** — 电容触摸检测芯片

| 芯片引脚 | 引脚名 | 网络 | MCU 信号 | MCU GPIO        | 说明           |
|---------|-------|-----|---------|---------------|--------------|
| 1       | CX    | —   | —       | —             | 触摸电极输入   |
| 2       | OUT   | TK  | TK      | AON_GPIO_6 (42) | 触摸检测输出 |
| 3       | VSS   | GND | —       | —             | 地            |
| 4       | VDD   | 3V0 | —       | —             | 电源           |

**MCU 侧引脚：**

| MCU 信号 | MCU GPIO        | 说明               |
|---------|---------------|------------------|
| TK      | AON_GPIO_6 (42) | 触摸检测中断/电平输出 |

---

## 13. RF 射频 & 天线

| MCU 引脚号 | 引脚名     | 网络      | 说明                    |
|----------|----------|---------|------------------------|
| 2        | RF_TRX   | TRX_RF  | RF 收发（连接匹配网络）    |
| 1        | V1P0     | PWR     | RF 核心供电              |
| 3        | VBATT_RF | PWR     | RF 电池供电              |

**天线匹配网络：**
- L6 (2.4nH) + L7 (2.7nH)：匹配元件
- R21 / R26 (50Ω)：测试点隔离电阻
- ANT1：天线连接点
- TP1 / TP2：RF 测试点

---

## 14. 32M 晶振

**器件：X1 (32MHz)** — 主晶振

| MCU 引脚号 | 引脚名 | 说明           |
|----------|------|--------------|
| 55       | 32M_P | 32MHz 晶振正端 |
| 56       | 32M_N | 32MHz 晶振负端 |

负载电容：C23/C24/C28/C29 各 18pF

---

## 15. 32.768K 低速晶振

**器件：X2 (32.768kHz)** — RTC 晶振

| MCU 引脚号 | 引脚名 | 说明               |
|----------|------|------------------|
| 29       | 32K_P | 32.768kHz 晶振正端 |
| 28       | 32K_N | 32.768kHz 晶振负端 |

负载电容：C25 (0.8pF)、C26 (2pF)、C27 (1.5pF)

---

## 16. 看门狗 (SGM706B)

**芯片：SGM706B-RXUDW8G/TR (U7)** — 独立看门狗/复位监控

| 芯片引脚 | 引脚名  | 网络         | MCU 信号 | MCU GPIO        | 说明                             |
|---------|--------|-----------|---------|---------------|--------------------------------|
| 1       | nMR    | —         | —       | —             | 手动复位（低有效，接上拉）           |
| 2       | VCC    | 3V0       | —       | —             | 电源                             |
| 3       | GND    | GND       | —       | —             | 地                               |
| 4       | PFI    | VSYS（分压）| —       | —             | 电源故障检测输入                   |
| 5       | nPFO   | nPFO      | nPFO    | AON_GPIO_5 (41) | 电源故障输出（监控 MCU）          |
| 6       | WDI    | WDI       | WDI     | GPIO_14 (19)  | 看门狗喂狗输入                    |
| 7       | nRESET | CHIP_EN   | CHIP_EN | CHIP_EN (21)  | 复位输出（连接主控 CHIP_EN）       |
| 8       | nWDO   | —         | —       | —             | 看门狗超时输出                    |

> PFI 电压分压：R27=1.33MΩ / R30=910kΩ（1%精度），设置欠压检测阈值。

**MCU 侧引脚：**

| MCU 信号 | MCU GPIO        | 功能                        |
|---------|---------------|---------------------------|
| WDI     | GPIO_14 (19)  | 喂看门狗（需定时拉高/拉低）      |
| CHIP_EN | CHIP_EN (21)  | 被 nRESET 控制，低电平复位 MCU |
| nPFO    | AON_GPIO_5 (41) | 电源故障时输入低电平           |

---

## 17. 充电接口 (POGO PIN)

**器件：P1 (POGO_PIN)** — 4-pin 弹簧针充电座

| 引脚 | 网络   | 说明                    |
|-----|------|------------------------|
| 1   | CH- | 充电负极              |
| 2   | GPIO_0 | SWD_CLK/UART0_TX |
| 3   | GPIO_1 | SWD_IO/UART0_RX |
| 4   | CH+  | 充电正极（接 PMIC INA）    |

> TVS 保护：
> - TVS2 / TVS3 (WE3.3DF-B)：负端需尽可能靠近 CH-
> - TVS4 (WS03DPF-B) / TVS5 (WS05DPMF-BHM)：GND 靠近电池负极

---

## 18. 硬件版本识别

通过两个 GPIO 电平组合读取 PCB 硬件版本：

| VER1 | VER0 | 版本         |
| ---- | ---- | ------------ |
| 0    | 0    | Beta（默认） |
| 0    | 1    | V1.0         |
| 1    | 0    | V2.0         |
| 1    | 1    | V3.0         |

**MCU 侧引脚：**

| MCU 信号 | MCU GPIO      | 说明       |
|---------|-------------|----------|
| VER0    | GPIO_16 (51) | 版本识别位0 |
| VER1    | GPIO_15 (20) | 版本识别位1 |

---

## 19. 调试/测试点 (Test Points)

| 测试点     | 网络/说明              |
|----------|----------------------|
| TP1      | RF 测试点（天线端）      |
| TP2      | RF 测试点              |
| TP3      | 看门狗相关              |
| TP4      | FLASH 相关            |
| TP5      | FLASH 相关            |
| TP6      | FLASH 相关            |
| TP7      | FLASH 相关            |
| TP8      | FLASH 相关            |
| TP9      | 充电/电源相关           |
| TP18~TP28 | 子板 B（PPG 板）测试点  |

PCB 预留测试点区域：ANT / TP / HW_ver / FLASH / LED

---

## 20. IO 分配约束说明

> 来自原理图注释：

| 颜色       | 约束规则                                      |
|---------|---------------------------------------------|
| 🔵 蓝色 NET | **不能移动**，固定分配（如 XIP Flash、晶振等）|
| 🔴 红色 NET | 可在红色之间任意调换，也可选悬空 IO              |
| 🩷 粉色 NET | 只能在粉色 NET 之间互调                        |
| 🟣 紫色 NET | 只能在紫色 NET 之间互调                        |

### 固定 IO 映射（蓝色 NET，不可更改）

| 信号                | MCU 引脚号      | 说明           |
|-------------------|--------------|--------------|
| XIP_CS            | XQSPI_CS (43) | Flash 片选    |
| XIP_IO0           | XQSPI_IO0 (48) | Flash IO0   |
| XIP_IO1           | XQSPI_IO1 (47) | Flash IO1   |
| XIP_IO2           | XQSPI_IO2 (46) | Flash IO2   |
| XIP_IO3           | XQSPI_IO3 (44) | Flash IO3   |
| XIP_CLK           | XQSPI_CLK (45) | Flash 时钟   |
| 32M_P/N           | Pin 55/56     | 主晶振         |
| 32K_P/N           | Pin 29/28     | RTC 晶振      |
| RF_TRX            | Pin 2         | 射频收发        |
| DIG_1V            | Pin 23        | 1V 数字核心    |
| CHIP_EN           | Pin 21        | 芯片复位使能    |
| VREG/VSW/VSS_BUCK | Pin 24/25/26  | DC/DC 电源节点 |

### AON GPIO 分配（已确定）

| AON GPIO          | 信号      | MCU 引脚号 | 功能                   |
|------------------|---------|----------|----------------------|
| AON_GPIO_0 (36)  | ACC_INT1 | 36       | 加速度计中断1           |
| AON_GPIO_1 (37)  | ACC_INT2 | 37       | 加速度计中断2           |
| AON_GPIO_2 (38)  | PMIC_INT | 38       | PMIC 中断              |
| AON_GPIO_3 (39)  | PPG_INT  | 39       | PPG 中断               |
| AON_GPIO_4 (40)  | KEY1     | 40       | 实体按键               |
| AON_GPIO_5 (41)  | nPFO     | 41       | SGM706B 电源故障输出监控 |
| AON_GPIO_6 (42)  | TK       | 42       | 触摸芯片信号输入         |

---

## 附录 A：I2C 总线汇总

| 总线  | 信号                        | MCU GPIO                        | 挂载器件             |
|-----|--------------------------|-------------------------------|-------------------|
| I2C0 | ACC_SCL0 / ACC_SDA0     | GPIO_30 (52) / GPIO_26 (53)   | SCA20H 加速度计     |
| I2C1 | TEMP_SCL1 / TEMP_SDA1   | GPIO_9 (13) / GPIO_8 (12)     | NST112x 温度传感器  |
| I2C3 | PMIC_SCL3 / PMIC_SDA3   | GPIO_10 (14) / GPIO_11 (15)   | SGM41562 PMIC     |

## 附录 B：SPI 总线汇总

| 总线 | 信号      | MCU GPIO      | 挂载器件           |
|----|---------|-------------|-----------------|
| SPI | SPI_CLK  | GPIO_3 (7)  | GH3020 PPG 传感器 |
| SPI | SPI_MOSI | GPIO_4 (8)  | GH3020 PPG 传感器 |
| SPI | SPI_MISO | GPIO_5 (9)  | GH3020 PPG 传感器 |
| SPI | SPI_CS   | GPIO_6 (10) | GH3020 PPG 传感器 |

## 附录 C：UART 串口汇总

| 总线    | 信号 | MCU GPIO      | 说明      |
|-------|-----|-------------|---------|
| UART3 | TX3 | GPIO_24 (49) | 串口发送  |
| UART3 | RX3 | GPIO_25 (50) | 串口接收  |

## 附录 D：MSIO 专用功能汇总

| MSIO 引脚    | 网络信号 | MCU 引脚号 | 功能          |
|------------|--------|----------|-------------|
| MSIO_0 (34) | GREEN  | 34       | 绿色 LED 控制 |
| MSIO_1 (33) | RED    | 33       | 红色 LED 控制 |
| MSIO_2 (32) | BLUE   | 32       | 蓝色 LED 控制 |
| MSIO_3 (31) | BEEP   | 31       | 蜂鸣器控制    |
| MSIO_4 (30) | BAT_AD | 30       | 电池电压 ADC  |

---

*文档版本：V1.1 | 更新日期：2026-11-30*
