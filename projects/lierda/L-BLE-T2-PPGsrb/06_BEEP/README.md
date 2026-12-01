# 06_BEEP - 蜂鸣器驱动测试工程

## 工程概述

本工程用于测试和开发**PWM驱动蜂鸣器**的程序。

## 硬件配置

### 蜂鸣器: LCM0720A

**器件**: BUZ1 (4kHz) - 无源蜂鸣器

| 信号 | GR5525引脚 | GPIO | 引脚号 | 功能 | 说明 |
|------|-----------|------|--------|------|------|
| BEEP | BEEP | MSIO_3 | 31 | PWM控制 | 4kHz PWM |

**SDK宏定义**:
```c
#define BEEP_PIN                APP_IO_PIN_3     // MSIO_3 (引脚31)
#define BEEP_TYPE               APP_IO_TYPE_MSIO
#define BEEP_PWM_FREQ           4000             // 4kHz (谐振频率)
```

**驱动电路**:
- MCU MSIO_3 → R11(50Ω) → Q1 Base (L2N7002KLT1G)
- Q1 Collector → R12(1kΩ) → D1(LMBR140ET1G) → BUZ1
- 蜂鸣器供电: VSYS

**蜂鸣器参数**:
- 型号: LCM0720A
- 谐振频率: 4kHz
- 工作电压: 3.3V
- 声压: >85dB

**引脚配置参考**: `SmartBand/hw/pin_definitions.md` (第10章)

## 功能需求

### 提供PWM驱动蜂鸣器的API

根据"软件.md"要求，提供PWM驱动蜂鸣器的API。

#### 基本控制API

```c
// 蜂鸣器初始化
int32_t beep_init(void);

// 蜂鸣器开关
int32_t beep_on(void);
int32_t beep_off(void);

// 蜂鸣指定时间
int32_t beep_pulse(uint32_t duration_ms);
```

详细功能请参考完整文档。

---

**工程状态**: 待开发  
**创建日期**: 2024-12-01
