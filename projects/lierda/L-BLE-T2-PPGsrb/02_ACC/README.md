# 02_ACC - 三轴加速度传感器测试工程

## 工程概述

本工程用于测试和开发**SCA20H三轴加速度传感器**的驱动程序和相关功能。

## 硬件配置

### 加速度计: S7CA20H

**兼容型号**: SC7A20H / MC3439AL

**通信接口**: I2C0

| 信号 | GR5525引脚 | GPIO | 引脚号 | 功能 | 说明 |
|------|-----------|------|--------|------|------|
| SCL | ACC_SCL0 | GPIO_30 | 52 | I2C时钟 | 400kHz |
| SDA | ACC_SDA0 | GPIO_26 | 53 | I2C数据 | 上拉4.7kΩ |
| INT1 | ACC_INT1 | AON_GPIO_0 | 36 | 中断1 | 运动检测 |
| INT2 | ACC_INT2 | AON_GPIO_1 | 37 | 中断2 | 点击检测 |
| VDD | 3V0 | - | - | 核心电源 | 2.4-3.6V |
| VDDIO | 3V0 | - | - | IO电源 | 1.8-3.6V |

**SDK宏定义**:
```c
#define ACC_I2C_ID              APP_I2C_ID_0
#define ACC_SCL_PIN             APP_IO_PIN_30
#define ACC_SCL_TYPE            APP_IO_TYPE_GPIOA
#define ACC_SDA_PIN             APP_IO_PIN_26
#define ACC_SDA_TYPE            APP_IO_TYPE_GPIOA
#define ACC_INT1_PIN            APP_IO_PIN_0     // AON_GPIO_0
#define ACC_INT1_TYPE           APP_IO_TYPE_AON
#define ACC_INT2_PIN            APP_IO_PIN_1     // AON_GPIO_1
#define ACC_INT2_TYPE           APP_IO_TYPE_AON
```

**引脚配置参考**: `SmartBand/hw/pin_definitions.md` (第5章)

### I2C地址

- **0x18** (SA0=GND) - 本设计默认地址
- **0x19** (SA0=VDD) - 备选地址

**说明**: SA0引脚(DOUT_A1)芯片内部默认上拉，本设计I2C地址为0x18。

## 功能需求

### 1. 三轴传感器初始化

**要求**:
- I2C接口初始化
- 传感器复位和自检
- 工作模式配置
- 中断配置

**实现步骤**:
```c
// 1. I2C初始化
sca20h_i2c_init();

// 2. 软复位
sca20h_soft_reset();

// 3. 读取芯片ID验证
uint8_t chip_id = sca20h_read_chip_id();
// 预期值: 0x11

// 4. 配置工作模式
sca20h_config();

// 5. 中断配置
sca20h_int_config();
```

### 2. 采样率、量程等参数设置

#### 采样率配置 (ODR - Output Data Rate)

```c
typedef enum {
    ACC_ODR_POWER_DOWN    = 0x00,  // 掉电模式
    ACC_ODR_1HZ           = 0x01,  // 1Hz
    ACC_ODR_10HZ          = 0x02,  // 10Hz
    ACC_ODR_25HZ          = 0x03,  // 25Hz
    ACC_ODR_50HZ          = 0x04,  // 50Hz
    ACC_ODR_100HZ         = 0x05,  // 100Hz
    ACC_ODR_200HZ         = 0x06,  // 200Hz
    ACC_ODR_400HZ         = 0x07,  // 400Hz
    ACC_ODR_1620HZ        = 0x08,  // 1.62kHz(低功耗)
    ACC_ODR_5376HZ        = 0x09,  // 5.376kHz(低功耗)
} acc_odr_t;

// 设置采样率
int32_t sca20h_set_odr(acc_odr_t odr);
```

#### 量程配置 (Full Scale Range)

```c
typedef enum {
    ACC_RANGE_2G  = 0,  // ±2g
    ACC_RANGE_4G  = 1,  // ±4g
    ACC_RANGE_8G  = 2,  // ±8g
    ACC_RANGE_16G = 3,  // ±16g
} acc_range_t;

// 设置量程
int32_t sca20h_set_range(acc_range_t range);

// 灵敏度 (LSB/g)
// ±2g:  16384 LSB/g
// ±4g:   8192 LSB/g
// ±8g:   4096 LSB/g
// ±16g:  2048 LSB/g
```

#### 工作模式配置

```c
typedef enum {
    ACC_MODE_NORMAL       = 0,  // 正常模式
    ACC_MODE_LOW_POWER    = 1,  // 低功耗模式
    ACC_MODE_HIGH_RES     = 2,  // 高分辨率模式
} acc_mode_t;

// 设置工作模式
int32_t sca20h_set_mode(acc_mode_t mode);
```

#### 带宽滤波器配置

```c
typedef enum {
    ACC_BW_50HZ   = 0,
    ACC_BW_100HZ  = 1,
    ACC_BW_200HZ  = 2,
    ACC_BW_400HZ  = 3,
} acc_bandwidth_t;

// 设置带宽
int32_t sca20h_set_bandwidth(acc_bandwidth_t bw);
```

### 3. 三轴ACC数据输出

#### 数据结构定义

```c
// 原始数据(16-bit)
typedef struct {
    int16_t x_raw;         // X轴原始值
    int16_t y_raw;         // Y轴原始值
    int16_t z_raw;         // Z轴原始值
    uint32_t timestamp;    // 时间戳(ms)
} acc_raw_data_t;

// 物理单位数据(mg)
typedef struct {
    float x_mg;            // X轴加速度(mg)
    float y_mg;            // Y轴加速度(mg)
    float z_mg;            // Z轴加速度(mg)
    uint32_t timestamp;    // 时间戳(ms)
} acc_data_t;

// 读取原始数据
int32_t sca20h_read_raw_data(acc_raw_data_t *data);

// 读取物理单位数据
int32_t sca20h_read_data(acc_data_t *data);

// 数据转换函数
float sca20h_raw_to_mg(int16_t raw_value, acc_range_t range);
```

#### 批量数据读取(FIFO)

```c
#define ACC_FIFO_SIZE  32

// FIFO数据读取
int32_t sca20h_read_fifo(acc_raw_data_t *data, uint8_t *count);

// FIFO状态
typedef struct {
    bool    fifo_full;      // FIFO满
    bool    fifo_empty;     // FIFO空
    uint8_t fifo_level;     // FIFO数据量
} acc_fifo_status_t;

int32_t sca20h_get_fifo_status(acc_fifo_status_t *status);
```

### 4. 高级功能

#### 运动检测

```c
// 运动检测配置
typedef struct {
    uint8_t  threshold;      // 阈值(mg)
    uint8_t  duration;       // 持续时间(ODR周期)
    bool     enable_x;       // X轴使能
    bool     enable_y;       // Y轴使能
    bool     enable_z;       // Z轴使能
} motion_detect_config_t;

// 配置运动检测
int32_t sca20h_config_motion_detect(motion_detect_config_t *config);

// 获取运动检测状态
bool sca20h_get_motion_detected(void);
```

#### 自由落体检测

```c
// 自由落体配置
typedef struct {
    uint8_t threshold;       // 阈值(mg)
    uint8_t duration;        // 持续时间(ms)
} freefall_config_t;

// 配置自由落体检测
int32_t sca20h_config_freefall(freefall_config_t *config);

// 获取自由落体状态
bool sca20h_get_freefall_detected(void);
```

#### 点击/双击检测

```c
// 点击检测配置
typedef struct {
    uint8_t threshold;       // 阈值(mg)
    uint8_t time_limit;      // 点击时间限制(ms)
    uint8_t time_latency;    // 延迟时间(ms)
    uint8_t time_window;     // 窗口时间(ms)
    bool    enable_x;        // X轴使能
    bool    enable_y;        // Y轴使能
    bool    enable_z;        // Z轴使能
    bool    double_click;    // 双击使能
} click_config_t;

// 配置点击检测
int32_t sca20h_config_click(click_config_t *config);

// 获取点击状态
typedef struct {
    bool single_click;       // 单击检测
    bool double_click;       // 双击检测
    bool click_x;            // X轴点击
    bool click_y;            // Y轴点击
    bool click_z;            // Z轴点击
} click_status_t;

int32_t sca20h_get_click_status(click_status_t *status);
```

## 配置参数建议

### 不同应用场景的配置

#### 计步应用

```c
// 推荐配置
acc_odr_t    odr   = ACC_ODR_50HZ;    // 50Hz采样
acc_range_t  range = ACC_RANGE_4G;    // ±4g
acc_mode_t   mode  = ACC_MODE_LOW_POWER;
```

#### 手势识别

```c
// 推荐配置
acc_odr_t    odr   = ACC_ODR_100HZ;   // 100Hz采样
acc_range_t  range = ACC_RANGE_4G;    // ±4g
acc_mode_t   mode  = ACC_MODE_NORMAL;
```

#### 震动监测

```c
// 推荐配置
acc_odr_t    odr   = ACC_ODR_400HZ;   // 400Hz采样
acc_range_t  range = ACC_RANGE_16G;   // ±16g
acc_mode_t   mode  = ACC_MODE_HIGH_RES;
```

## 注意事项

### 硬件注意事项

1. **I2C通信**
   - 外部上拉电阻4.7kΩ
   - 总线速度最高400kHz
   - 注意地址选择(SA0引脚)

2. **电源要求**
   - VDD: 2.4-3.6V
   - 去耦电容: 100nF靠近芯片
   - 避免电源噪声

3. **PCB布局**
   - 传感器远离磁场源
   - 避免机械应力
   - 注意安装方向

### 软件注意事项

1. **初始化**
   ```c
   // 推荐初始化流程
   1. I2C初始化
   2. 软复位
   3. 验证芯片ID
   4. 配置参数
   5. 使能传感器
   6. 配置中断
   ```

2. **数据读取**
   - 使用数据就绪中断
   - 避免频繁读取寄存器
   - 注意数据过时检查

3. **中断处理**
   - 在中断中只设置标志
   - 实际处理在主循环
   - 清除中断标志

4. **低功耗**
   - 不使用时进入掉电模式
   - 合理选择采样率
   - 使用运动唤醒功能

## 测试验证

### 基本功能测试

- [ ] I2C通信正常
- [ ] 芯片ID读取正确
- [ ] 寄存器读写正常
- [ ] 自检功能正常

### 数据测试

- [ ] 三轴数据读取正常
- [ ] 数据更新率正确
- [ ] 量程切换正确
- [ ] 数据精度验证

### 功能测试

- [ ] 运动检测
- [ ] 自由落体检测
- [ ] 点击检测
- [ ] FIFO功能

### 性能测试

- [ ] 功耗测试
- [ ] 噪声测试
- [ ] 灵敏度测试
- [ ] 温漂测试

## 交付清单

- [ ] `sca20h_driver.c/.h` - 驱动程序
- [ ] `sca20h_config.h` - 配置文件
- [ ] 使用示例代码
- [ ] 注意事项文档
- [ ] 测试报告

## 技术支持

### 常见问题

**Q1: 读不到芯片ID?**
- 检查I2C地址(0x18/0x19)
- 确认上拉电阻
- 检查电源

**Q2: 数据全是0或异常?**
- 检查传感器是否使能
- 确认量程配置
- 检查采样率设置

**Q3: 中断不触发?**
- 检查中断引脚配置
- 确认中断使能
- 检查阈值设置

## 参考资料

- SCA20H数据手册
- SC7A20H数据手册  
- MC3439AL数据手册
- I2C通信协议
- 三轴加速度计原理

---

**工程状态**: 待开发  
**创建日期**: 2024-12-01  
**最后更新**: 2024-12-01
