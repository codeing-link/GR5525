# 01_PPG - PPG心率传感器模块测试工程

## 工程概述

本工程用于测试和开发**GH3020 PPG心率传感器**的驱动程序和相关功能。

## 硬件配置

### PPG传感器: GH3020

**通信接口**: SPI模式 (默认)

| 信号 | GR5525引脚 | GPIO | 引脚号 | 功能 | 说明 |
|------|-----------|------|--------|------|------|
| SCLK | SPI_CLK | GPIO_3 | 7 | SPI时钟 | 10MHz |
| MOSI | SPI_MOSI | GPIO_4 | 8 | SPI数据输出 | 主→从 |
| MISO | SPI_MISO | GPIO_5 | 9 | SPI数据输入 | 从→主 |
| CS | SPI_CS | GPIO_6 | 10 | SPI片选 | 低有效 |
| INT | PPG_INT | AON_GPIO_3 | 39 | 中断输出 | 下降沿触发 |
| RST | PPG_RST | GPIO_7 | 11 | 复位 | 低电平复位 |

**SDK宏定义**:
```c
#define PPG_SPI_ID              APP_SPI_ID_0
#define PPG_SPI_CLK_PIN         APP_IO_PIN_3
#define PPG_SPI_CLK_TYPE        APP_IO_TYPE_GPIOA
#define PPG_SPI_MOSI_PIN        APP_IO_PIN_4
#define PPG_SPI_MOSI_TYPE       APP_IO_TYPE_GPIOA
#define PPG_SPI_MISO_PIN        APP_IO_PIN_5
#define PPG_SPI_MISO_TYPE       APP_IO_TYPE_GPIOA
#define PPG_SPI_CS_PIN          APP_IO_PIN_6
#define PPG_SPI_CS_TYPE         APP_IO_TYPE_GPIOA
#define PPG_INT_PIN             APP_IO_PIN_3     // AON_GPIO_3
#define PPG_INT_TYPE            APP_IO_TYPE_AON
#define PPG_RST_PIN             APP_IO_PIN_7
#define PPG_RST_TYPE            APP_IO_TYPE_GPIOA
```

**引脚配置参考**: `SmartBand/hw/pin_definitions.md` (第4章)

### 电源要求

| 电源 | 电压 | 电流 | 说明 |
|------|------|------|------|
| AVDD | 3.3V | >20mA | 模拟电源 (本设计) |
| VDDIO | 1.8V | >20mA | IO电源 (本设计) |
| VLED | 4.5V | >400mA | LED驱动 (本设计，由DC-DC升压) |

**电源控制**:
```c
// 升压DC/DC使能 (VLED 4.5V)
#define BOOST_EN_PIN            APP_IO_PIN_13    // GPIO_13 (引脚18)
#define BOOST_EN_TYPE           APP_IO_TYPE_GPIOA
```

## 功能需求

### 1. PPG传感器初始化

**要求**:
- I2C接口初始化
- 传感器复位和配置
- LED驱动配置
- 中断配置

**实现步骤**:
```c
// 1. I2C初始化
gh3020_i2c_init();

// 2. 复位传感器
gh3020_reset();

// 3. 读取芯片ID验证
uint16_t chip_id = gh3020_read_chip_id();

// 4. 配置工作模式
gh3020_config();
```

### 2. 各功能启停API

**心率检测**:
```c
// 启动心率检测
int32_t gh3020_start_heart_rate(void);

// 停止心率检测
int32_t gh3020_stop_heart_rate(void);

// 获取心率数据
int32_t gh3020_get_heart_rate(uint8_t *hr_value);
```

**血氧检测**:
```c
// 启动血氧检测
int32_t gh3020_start_spo2(void);

// 停止血氧检测
int32_t gh3020_stop_spo2(void);

// 获取血氧数据
int32_t gh3020_get_spo2(uint8_t *spo2_value);
```

**HRV检测**:
```c
// 启动HRV检测
int32_t gh3020_start_hrv(void);

// 停止HRV检测
int32_t gh3020_stop_hrv(void);

// 获取HRV数据
int32_t gh3020_get_hrv(uint16_t *hrv_data);
```

### 3. 获取数据API

**原始数据获取**:
```c
// 获取PPG原始数据
typedef struct {
    int32_t green_data;    // 绿光数据
    int32_t red_data;      // 红光数据
    int32_t ir_data;       // 红外数据
    uint32_t timestamp;    // 时间戳
} ppg_raw_data_t;

int32_t gh3020_get_raw_data(ppg_raw_data_t *raw_data);
```

**处理后的数据获取**:
```c
// 心率数据结构
typedef struct {
    uint8_t heart_rate;      // 心率值(BPM)
    uint8_t quality;         // 信号质量(0-100)
    bool    wear_detected;   // 佩戴检测
} hr_data_t;

// 血氧数据结构
typedef struct {
    uint8_t spo2;           // 血氧值(%)
    uint8_t quality;        // 信号质量(0-100)
    bool    valid;          // 数据有效标志
} spo2_data_t;

int32_t gh3020_get_hr_data(hr_data_t *hr_data);
int32_t gh3020_get_spo2_data(spo2_data_t *spo2_data);
```

### 4. 采样参数配置

**采样率配置**:
```c
typedef enum {
    PPG_SAMPLE_RATE_25HZ  = 25,
    PPG_SAMPLE_RATE_50HZ  = 50,
    PPG_SAMPLE_RATE_100HZ = 100,
    PPG_SAMPLE_RATE_200HZ = 200,
} ppg_sample_rate_t;

int32_t gh3020_set_sample_rate(ppg_sample_rate_t rate);
```

**LED电流配置**:
```c
// LED电流范围: 0-255 (对应实际电流)
int32_t gh3020_set_led_current(uint8_t green_current, 
                                uint8_t red_current, 
                                uint8_t ir_current);
```

**增益配置**:
```c
typedef enum {
    PPG_GAIN_1X  = 0,
    PPG_GAIN_2X  = 1,
    PPG_GAIN_4X  = 2,
    PPG_GAIN_8X  = 3,
} ppg_gain_t;

int32_t gh3020_set_gain(ppg_gain_t gain);
```

## 配置文件和工具

### 配置文件格式

**gh3020_config.h**:
```c
// 默认配置参数
#define GH3020_DEFAULT_SAMPLE_RATE    PPG_SAMPLE_RATE_100HZ
#define GH3020_DEFAULT_GREEN_CURRENT  128
#define GH3020_DEFAULT_RED_CURRENT    128
#define GH3020_DEFAULT_IR_CURRENT     128
#define GH3020_DEFAULT_GAIN           PPG_GAIN_4X

// I2C配置
#define GH3020_I2C_ADDR              0xXX  // 待确认
#define GH3020_I2C_SPEED             400000
```

### 配置工具

**要求提供**:
1. **参数配置工具** (Windows/Mac GUI工具)
   - 实时查看PPG波形
   - 调整LED电流、增益等参数
   - 保存配置到文件

2. **教学视频**
   - 传感器安装位置说明
   - 配置工具使用教程
   - 参数调优方法
   - 常见问题排查

## 注意事项

### 硬件注意事项

1. **电源设计**
   - VLED需要足够的电流供应(>400mA)
   - 电源去耦电容靠近芯片放置
   - AVDD需要10μF+1μF组合电容

2. **I2C通信**
   - 外部上拉电阻4.7kΩ必须有
   - 信号线长度控制在20cm以内
   - 避免与强干扰源并行

3. **光路设计**
   - LED与PD间距按推荐值
   - 绿光-PD: 3.5mm
   - 红光/红外-PD: 4.7mm
   - 避免环境光干扰

4. **佩戴检测**
   - 确保传感器与皮肤紧密接触
   - 避免漏光影响测量精度

### 软件注意事项

1. **初始化流程**
   ```c
   // 推荐初始化顺序
   1. I2C初始化
   2. 复位传感器
   3. 验证芯片ID
   4. 加载配置参数
   5. 启动传感器
   6. 配置中断
   ```

2. **数据采集**
   - 中断方式读取数据(推荐)
   - 轮询方式作为备选
   - 注意FIFO溢出处理

3. **错误处理**
   - I2C通信超时检测
   - 数据有效性校验
   - 佩戴状态检测

4. **低功耗模式**
   - 不使用时关闭LED
   - 使用低功耗采样模式
   - 合理配置采样率

## 测试验证

### 基本功能测试

- [ ] I2C通信正常
- [ ] 芯片ID读取正确
- [ ] LED能够正常点亮
- [ ] 中断触发正常

### 功能测试

- [ ] 心率检测功能
- [ ] 血氧检测功能
- [ ] 佩戴检测功能
- [ ] 参数配置生效

### 性能测试

- [ ] 心率测量精度
- [ ] 血氧测量精度
- [ ] 响应时间
- [ ] 功耗测试

## 交付清单

- [ ] `gh3020_driver.c/.h` - 驱动程序
- [ ] `gh3020_config.h` - 配置文件
- [ ] `gh3020_algorithm.c/.h` - 算法库(如有)
- [ ] 配置工具可执行文件
- [ ] 配置工具源代码(可选)
- [ ] 教学视频文件
- [ ] 技术支持文档
- [ ] 测试报告

## 技术支持

### 常见问题

**Q1: 读不到芯片ID?**
- 检查I2C接线
- 确认上拉电阻
- 检查电源供电

**Q2: PPG信号质量差?**
- 调整LED电流
- 检查佩戴位置
- 检查光路设计

**Q3: 功耗过高?**
- 降低采样率
- 减小LED电流
- 使用低功耗模式

### 联系方式

技术支持: 待提供

## 参考资料

- GH3020数据手册
- GR5525 SDK文档
- I2C通信协议
- PPG原理介绍

---

**工程状态**: 待开发  
**创建日期**: 2024-12-01  
**最后更新**: 2024-12-01
