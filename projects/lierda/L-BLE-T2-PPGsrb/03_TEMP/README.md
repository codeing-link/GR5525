# 03_TEMP - 温度传感器测试工程

## 工程概述

本工程用于测试和开发**NST112x温度传感器**的驱动程序和相关功能。

**注意**: 本模块**不包含温补算法**，仅提供芯片温度数据读取功能。

## 硬件配置

### 温度传感器: NST112x

**通信接口**: I2C1

| 信号 | GR5525引脚 | GPIO | 引脚号 | 功能 | 说明 |
|------|-----------|------|--------|------|------|
| SDA | TEMP_SDA1 | GPIO_8 | 12 | I2C数据 | 上拉4.7kΩ |
| SCL | TEMP_SCL1 | GPIO_9 | 13 | I2C时钟 | 400kHz |
| VDD | VDDIO | - | - | 电源 | 2.4-5.5V (本设计3.3V) |
| GND | GND | - | - | 地 | - |

**SDK宏定义**:
```c
#define TEMP_I2C_ID             APP_I2C_ID_1
#define TEMP_SDA_PIN            APP_IO_PIN_8
#define TEMP_SDA_TYPE           APP_IO_TYPE_GPIOA
#define TEMP_SCL_PIN            APP_IO_PIN_9
#define TEMP_SCL_TYPE           APP_IO_TYPE_GPIOA
#define TEMP_I2C_SPEED          400000           // 400kHz
```

**引脚配置参考**: `SmartBand/hw/pin_definitions.md` (第6章)

### I2C地址

根据A0/A1引脚配置(本设计默认A0=GND, A1=GND):

- **0x48** (A0=GND, A1=GND) - 本设计默认地址
- **0x49** (A0=VDD, A1=GND)
- **0x4A** (A0=GND, A1=VDD)
- **0x4B** (A0=VDD, A1=VDD)

## 功能需求

### 1. 温度传感器初始化

**要求**:
- I2C接口初始化
- 传感器复位
- 读取芯片ID验证
- 配置工作模式

**实现步骤**:
```c
// 1. I2C初始化
nst112x_i2c_init();

// 2. 软复位
nst112x_soft_reset();

// 3. 读取制造商ID和设备ID
uint16_t manufacturer_id = nst112x_read_manufacturer_id();
uint16_t device_id = nst112x_read_device_id();

// 4. 配置工作模式
nst112x_config();
```

### 2. 温度工作模式选择

#### 工作模式

```c
typedef enum {
    TEMP_MODE_SHUTDOWN        = 0,  // 关机模式
    TEMP_MODE_ONE_SHOT        = 1,  // 单次测量模式
    TEMP_MODE_CONTINUOUS      = 2,  // 连续测量模式
} temp_mode_t;

// 设置工作模式
int32_t nst112x_set_mode(temp_mode_t mode);
```

**模式说明**:
- **关机模式**: 最低功耗，不进行测量
- **单次测量**: 触发一次测量后自动进入关机模式
- **连续测量**: 按设定的采样间隔连续测量

#### 单次测量流程

```c
// 1. 触发单次测量
nst112x_trigger_one_shot();

// 2. 等待测量完成
while (!nst112x_is_ready()) {
    delay_ms(10);
}

// 3. 读取温度
float temperature = nst112x_read_temperature();
```

### 3. 温度采集间隔设置

#### 转换速率配置

```c
typedef enum {
    TEMP_RATE_0_25HZ   = 0,  // 0.25Hz (4秒)
    TEMP_RATE_1HZ      = 1,  // 1Hz (1秒)
    TEMP_RATE_4HZ      = 2,  // 4Hz (250ms)
    TEMP_RATE_8HZ      = 3,  // 8Hz (125ms) - 默认
} temp_conversion_rate_t;

// 设置转换速率
int32_t nst112x_set_conversion_rate(temp_conversion_rate_t rate);
```

**转换时间 vs 功耗**:

| 速率 | 间隔 | 功耗 | 应用场景 |
|------|------|------|----------|
| 0.25Hz | 4s | 最低 | 低功耗应用 |
| 1Hz | 1s | 低 | 一般应用 |
| 4Hz | 250ms | 中 | 快速响应 |
| 8Hz | 125ms | 高 | 实时监测 |

### 4. 温度数据转换

#### 原始数据读取

```c
// 读取12位原始温度值
int16_t nst112x_read_raw_temperature(void);

// 温度数据格式：
// - 12-bit分辨率
// - 范围: -55°C ~ +125°C
// - LSB: 0.0625°C
```

#### 转换为摄氏度

```c
// 方法1: 直接读取摄氏度
float nst112x_read_temperature(void);

// 方法2: 手动转换
float nst112x_raw_to_celsius(int16_t raw_value);

// 转换公式:
// temperature(°C) = raw_value × 0.0625
```

#### 温度数据结构

```c
typedef struct {
    float    temperature_c;    // 摄氏度
    int16_t  raw_value;        // 原始值
    uint32_t timestamp;        // 时间戳(ms)
    bool     valid;            // 数据有效标志
} temp_data_t;

// 读取完整温度数据
int32_t nst112x_read_data(temp_data_t *data);
```

### 5. 高级功能

#### 温度告警功能

```c
// 温度告警配置
typedef struct {
    float high_limit;      // 高温阈值(°C)
    float low_limit;       // 低温阈值(°C)
    bool  enable;          // 使能告警
} temp_alarm_config_t;

// 配置温度告警
int32_t nst112x_config_alarm(temp_alarm_config_t *config);

// 获取告警状态
typedef struct {
    bool high_alarm;       // 高温告警
    bool low_alarm;        // 低温告警
} temp_alarm_status_t;

int32_t nst112x_get_alarm_status(temp_alarm_status_t *status);
```

#### 告警引脚配置

```c
typedef enum {
    TEMP_ALERT_MODE_COMPARATOR = 0,  // 比较器模式
    TEMP_ALERT_MODE_INTERRUPT  = 1,  // 中断模式
} temp_alert_mode_t;

typedef enum {
    TEMP_ALERT_POLARITY_LOW  = 0,    // 低电平有效
    TEMP_ALERT_POLARITY_HIGH = 1,    // 高电平有效
} temp_alert_polarity_t;

// 配置告警引脚
int32_t nst112x_config_alert_pin(temp_alert_mode_t mode, 
                                  temp_alert_polarity_t polarity);
```

## 配置参数建议

### 不同应用场景配置

#### 体温监测

```c
// 推荐配置
temp_mode_t mode = TEMP_MODE_CONTINUOUS;
temp_conversion_rate_t rate = TEMP_RATE_1HZ;  // 1秒更新

// 告警设置
temp_alarm_config_t alarm = {
    .high_limit = 38.0,  // 38°C高温报警
    .low_limit  = 36.0,  // 36°C低温报警
    .enable     = true,
};
```

#### 环境温度监测

```c
// 推荐配置
temp_mode_t mode = TEMP_MODE_CONTINUOUS;
temp_conversion_rate_t rate = TEMP_RATE_0_25HZ;  // 4秒更新

// 低功耗应用
```

#### 实时温度监控

```c
// 推荐配置
temp_mode_t mode = TEMP_MODE_CONTINUOUS;
temp_conversion_rate_t rate = TEMP_RATE_8HZ;  // 125ms更新

// 快速响应
```

## 温度精度和校准

### 温度精度

| 温度范围 | 典型精度 | 最大误差 |
|---------|---------|---------|
| -55°C ~ 0°C | ±1.0°C | ±3.0°C |
| 0°C ~ +65°C | ±0.5°C | ±2.0°C |
| +65°C ~ +125°C | ±1.0°C | ±3.0°C |

### 校准方法

```c
// 单点校准
typedef struct {
    float measured_temp;   // 实测温度
    float offset;          // 偏移量
} temp_calibration_t;

// 设置校准参数
int32_t nst112x_set_calibration(float offset);

// 获取校准后的温度
float nst112x_read_calibrated_temperature(void);
```

## 注意事项

### 硬件注意事项

1. **I2C通信**
   - 上拉电阻4.7kΩ
   - 总线速度100-400kHz
   - 注意I2C地址配置

2. **电源**
   - VDD范围: 2.4-5.5V
   - 去耦电容: 100nF
   - 电源稳定性影响精度

3. **热设计**
   - 传感器远离发热器件
   - 良好的热传导路径
   - 避免气流影响

4. **PCB布局**
   - 传感器靠近测量点
   - 避免铜箔散热影响
   - 注意环境温度影响

### 软件注意事项

1. **初始化**
   ```c
   // 推荐初始化流程
   1. I2C初始化
   2. 读取设备ID验证
   3. 配置工作模式
   4. 设置转换速率
   5. 配置告警(如需要)
   ```

2. **数据读取**
   - 等待转换完成
   - 检查数据有效性
   - 注意数据更新率

3. **功耗优化**
   - 不使用时关机
   - 降低采样率
   - 使用单次测量模式

4. **错误处理**
   - I2C通信超时
   - 数据越界检查
   - 告警处理

## 测试验证

### 基本功能测试

- [ ] I2C通信正常
- [ ] 设备ID读取正确
- [ ] 寄存器读写正常
- [ ] 模式切换正常

### 功能测试

- [ ] 单次测量模式
- [ ] 连续测量模式
- [ ] 转换速率配置
- [ ] 温度告警功能

### 精度测试

- [ ] 室温精度测试
- [ ] 高温精度测试
- [ ] 低温精度测试
- [ ] 长期稳定性

### 性能测试

- [ ] 响应时间
- [ ] 功耗测试
- [ ] 温度范围
- [ ] 噪声水平

## 交付清单

- [ ] `nst112x_driver.c/.h` - 驱动程序
- [ ] `nst112x_config.h` - 配置文件
- [ ] 使用示例代码
- [ ] 注意事项文档
- [ ] 测试报告

## 技术支持

### 常见问题

**Q1: 读不到设备ID?**
- 检查I2C地址
- 确认上拉电阻
- 检查电源

**Q2: 温度读数不准?**
- 检查热设计
- 进行校准
- 确认参考温度

**Q3: 告警不触发?**
- 检查阈值设置
- 确认告警使能
- 检查引脚配置

**Q4: 功耗偏高?**
- 使用关机模式
- 降低采样率
- 检查I2C上拉

## 参考资料

- NST112x数据手册
- I2C通信协议
- 温度传感器应用笔记
- 热设计指南

---

**工程状态**: 待开发  
**创建日期**: 2024-12-01  
**最后更新**: 2024-12-01
