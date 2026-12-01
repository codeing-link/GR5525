# 05_MOTOR - 振动马达驱动测试工程

## 工程概述

本工程用于测试和开发**振动马达**的驱动程序。

## 硬件配置

### 振动马达驱动

**器件**: LCM0720A (M1) - 振动电机

| 信号 | GR5525引脚 | GPIO | 引脚号 | 功能 | 说明 |
|------|-----------|------|--------|------|------|
| MOTO | MOTO | GPIO_12 | 16 | 马达控制 | 高电平有效 |

**SDK宏定义**:
```c
#define MOTOR_PIN               APP_IO_PIN_12    // GPIO_12 (引脚16)
#define MOTOR_TYPE              APP_IO_TYPE_GPIOA
#define MOTOR_ACTIVE_LEVEL      APP_IO_PIN_SET   // 高电平有效
```

**驱动电路**:
- MCU GPIO_12 → R10(50Ω) → Q2 Base (L2N7002KLT1G)
- Q2 Collector → R13(1kΩ) → D2(LMBR140ET1G) → M1马达
- 马达供电: VSYS

**引脚配置参考**: `SmartBand/hw/pin_definitions.md` (第9章)

### 电源

| 电源 | 电压 | 说明 |
|------|------|------|
| VSYS | 3.0-4.2V | 系统电源 |

## 功能需求

### 提供马达驱动(IO开关通断)

#### 基本IO控制

```c
// 马达初始化
int32_t motor_init(void);

// 马达开关控制
int32_t motor_on(void);   // 打开马达
int32_t motor_off(void);  // 关闭马达

// 延时震动
int32_t motor_pulse(uint32_t duration_ms);  // 震动指定时间

// 示例
motor_pulse(100);  // 震动100ms
```

#### PWM强度控制

```c
// 设置震动强度 (0-100%)
int32_t motor_set_intensity(uint8_t intensity);

// 渐变震动
int32_t motor_fade_in(uint32_t duration_ms);   // 渐强
int32_t motor_fade_out(uint32_t duration_ms);  // 渐弱

// 示例
motor_set_intensity(50);   // 50%强度震动
motor_fade_in(200);        // 200ms渐强到100%
```

### 震动模式

#### 预定义模式

```c
typedef enum {
    MOTOR_MODE_SHORT_PULSE   = 0,  // 短脉冲 (50ms)
    MOTOR_MODE_MEDIUM_PULSE  = 1,  // 中脉冲 (100ms)
    MOTOR_MODE_LONG_PULSE    = 2,  // 长脉冲 (200ms)
    MOTOR_MODE_DOUBLE_PULSE  = 3,  // 双脉冲
    MOTOR_MODE_TRIPLE_PULSE  = 4,  // 三脉冲
    MOTOR_MODE_CONTINUOUS    = 5,  // 持续震动
} motor_mode_t;

// 播放震动模式
int32_t motor_play_mode(motor_mode_t mode);
```

#### 自定义模式

```c
// 震动模式定义
typedef struct {
    uint32_t on_time;      // 开启时间(ms)
    uint32_t off_time;     // 关闭时间(ms)
    uint8_t  repeat;       // 重复次数
    uint8_t  intensity;    // 强度(0-100%)
} motor_pattern_t;

// 播放自定义模式
int32_t motor_play_pattern(motor_pattern_t *pattern);

// 示例: 双脉冲震动
motor_pattern_t double_pulse = {
    .on_time   = 100,  // 震动100ms
    .off_time  = 50,   // 停止50ms
    .repeat    = 2,    // 重复2次
    .intensity = 80,   // 80%强度
};
motor_play_pattern(&double_pulse);
```

### 高级功能

#### 震动队列

```c
#define MOTOR_QUEUE_SIZE  8

// 添加震动到队列
int32_t motor_queue_add(motor_pattern_t *pattern);

// 清空队列
int32_t motor_queue_clear(void);

// 开始播放队列
int32_t motor_queue_play(void);

// 停止播放
int32_t motor_queue_stop(void);

// 获取队列状态
typedef struct {
    uint8_t count;        // 队列中模式数量
    bool    is_playing;   // 是否正在播放
    uint8_t current_index;// 当前播放索引
} motor_queue_status_t;

int32_t motor_get_queue_status(motor_queue_status_t *status);
```

#### 定时震动

```c
// 定时器触发震动
int32_t motor_schedule(uint32_t delay_ms, motor_pattern_t *pattern);

// 取消定时震动
int32_t motor_cancel_schedule(void);
```

## 配置参数

### GPIO配置

```c
// board_config.h
#define MOTOR_PIN            APP_IO_PIN_X     // 待确认
#define MOTOR_TYPE           APP_IO_TYPE_GPIOX
#define MOTOR_ACTIVE_LEVEL   APP_IO_PIN_SET   // 高电平有效
```

### PWM配置

```c
// PWM参数
#define MOTOR_PWM_ID         APP_PWM_ID_X     // 待确认
#define MOTOR_PWM_FREQ       1000             // 1kHz
#define MOTOR_PWM_CHANNEL    APP_PWM_CHANNEL_X
```

### 时序配置

```c
// 震动时序参数
#define MOTOR_MIN_PULSE_MS   20   // 最小脉冲时间
#define MOTOR_MAX_PULSE_MS   2000 // 最大脉冲时间
#define MOTOR_FADE_STEP_MS   10   // 渐变步进时间
```

## 应用场景配置

### 通知震动

```c
void notification_vibrate(void)
{
    motor_pattern_t notify = {
        .on_time   = 50,
        .off_time  = 100,
        .repeat    = 2,
        .intensity = 70,
    };
    motor_play_pattern(&notify);
}
```

### 来电震动

```c
void incoming_call_vibrate(void)
{
    motor_pattern_t call = {
        .on_time   = 200,
        .off_time  = 200,
        .repeat    = 0,  // 持续震动
        .intensity = 100,
    };
    motor_play_pattern(&call);
}
```

### 闹钟震动

```c
void alarm_vibrate(void)
{
    motor_pattern_t alarm = {
        .on_time   = 100,
        .off_time  = 100,
        .repeat    = 10,
        .intensity = 100,
    };
    motor_play_pattern(&alarm);
}
```

### 触摸反馈

```c
void haptic_feedback(void)
{
    motor_pulse(30);  // 30ms短震动
}
```

## 注意事项

### 硬件注意事项

1. **驱动电路**
   - MOS管要求: N-MOSFET
   - 确保VGS满足导通条件
   - 注意续流二极管保护

2. **电源考虑**
   - 马达启动瞬间电流较大
   - 电源去耦电容要足够
   - 避免电压跌落影响系统

3. **机械设计**
   - 马达固定要牢固
   - 避免共振
   - 注意散热

### 软件注意事项

1. **初始化**
   ```c
   // 推荐初始化流程
   1. GPIO初始化
   2. PWM初始化(如使用)
   3. 定时器初始化
   4. 关闭马达(默认状态)
   ```

2. **功耗管理**
   - 不用时确保关闭
   - 避免长时间震动
   - 合理设置强度

3. **用户体验**
   - 震动时间不宜过长
   - 强度适中
   - 避免频繁震动

4. **线程安全**
   - 多线程访问需加锁
   - 中断中只设置标志
   - 避免竞态条件

## 测试验证

### 基本功能测试

- [ ] GPIO控制正常
- [ ] 马达能正常震动
- [ ] 开关响应及时
- [ ] 延时震动准确

### PWM功能测试

- [ ] PWM输出正常
- [ ] 强度调节有效
- [ ] 渐变效果流畅

### 模式测试

- [ ] 预定义模式正常
- [ ] 自定义模式正常
- [ ] 队列功能正常
- [ ] 定时功能正常

### 性能测试

- [ ] 功耗测试
- [ ] 响应时间
- [ ] 长时间运行稳定性

## 交付清单

- [ ] `motor_driver.c/.h` - 驱动程序
- [ ] `motor_config.h` - 配置文件
- [ ] 使用示例代码

## 技术支持

### 常见问题

**Q1: 马达不震动?**
- 检查GPIO配置
- 确认电源供电
- 检查MOS管

**Q2: 震动无力?**
- 检查电源电压
- 确认PWM强度设置
- 检查马达型号

**Q3: 功耗偏高?**
- 确认马达已关闭
- 检查漏电流
- 降低PWM频率

## 参考资料

- GR5525 GPIO应用笔记
- PWM控制原理
- 振动马达选型指南

---

**工程状态**: 待开发  
**创建日期**: 2024-12-01  
**最后更新**: 2024-12-01
