# 04_PMIC - 锂电池管理测试工程

## 工程概述

本工程用于测试和开发**SGM41562A锂电池充电管理芯片**的驱动程序和相关功能。

## 硬件配置

### 电源管理芯片: SGM41562A

**通信接口**: I2C3

| 信号 | GR5525引脚 | GPIO | 引脚号 | 功能 | 说明 |
|------|-----------|------|--------|------|------|
| SCL | PMIC_SCL3 | GPIO_10 | 14 | I2C时钟 | 400kHz |
| SDA | PMIC_SDA3 | GPIO_11 | 15 | I2C数据 | 上拉4.7kΩ |
| nINT | PMIC_INT | AON_GPIO_2 | 38 | 中断输出 | 低有效 |
| NTC | PMIC_NTC | - | - | 温度检测 | ADC采样 |
| VIN | CH+ | - | - | 充电输入 | USB 5V (POGO PIN) |
| BAT | VBAT | - | - | 电池连接 | 3.7V锂电池 |
| SYS | VSYS | - | - | 系统输出 | VSYS |

**SDK宏定义**:
```c
#define PMIC_I2C_ID             APP_I2C_ID_3
#define PMIC_SCL_PIN            APP_IO_PIN_10
#define PMIC_SCL_TYPE           APP_IO_TYPE_GPIOA
#define PMIC_SDA_PIN            APP_IO_PIN_11
#define PMIC_SDA_TYPE           APP_IO_TYPE_GPIOA
#define PMIC_INT_PIN            APP_IO_PIN_2     // AON_GPIO_2
#define PMIC_INT_TYPE           APP_IO_TYPE_AON
#define PMIC_I2C_ADDR           0x6B             // 固定地址
```

**引脚配置参考**: `SmartBand/hw/pin_definitions.md` (第7章)

### I2C地址

- **0x6B** - 固定地址 (本设计)

## 功能需求

### 1. 电池管理芯片初始化

**要求**:
- I2C接口初始化
- 读取芯片ID验证
- 配置充电参数
- 中断配置

**实现步骤**:
```c
// 1. I2C初始化
sgm41562a_i2c_init();

// 2. 读取芯片ID
uint8_t part_id = sgm41562a_read_part_id();
// 预期值: 0x01

// 3. 配置充电参数
sgm41562a_config();

// 4. 中断配置
sgm41562a_int_config();

// 5. NTC温度监测配置
sgm41562a_ntc_config();
```

### 2. 电池预充、恒流、恒压阈值设置

#### 充电流程

```
[电池检测] → [预充电] → [快充(CC)] → [恒压(CV)] → [充电完成]
     ↓           ↓           ↓            ↓             ↓
   VBAT<2.8V  2.8V-3.0V   3.0V-4.2V    4.2V±1%      ITERM
```

#### 预充电配置

```c
// 预充电电流范围: 60mA - 780mA
typedef enum {
    PRECHG_60MA   = 0,
    PRECHG_120MA  = 1,
    PRECHG_180MA  = 2,
    // ...
    PRECHG_780MA  = 13,
} prechg_current_t;

// 预充电电压阈值
typedef enum {
    PRECHG_THRESHOLD_2_8V = 0,  // 2.8V
    PRECHG_THRESHOLD_3_0V = 1,  // 3.0V
} prechg_threshold_t;

// 设置预充电参数
int32_t sgm41562a_set_prechg_current(prechg_current_t current);
int32_t sgm41562a_set_prechg_threshold(prechg_threshold_t threshold);
```

#### 恒流充电(CC)配置

```c
// 快充电流范围: 0mA - 3000mA
// 步进: 60mA
typedef uint16_t charge_current_t;  // 单位: mA

// 设置快充电流
int32_t sgm41562a_set_charge_current(charge_current_t current_ma);

// 获取当前充电电流
charge_current_t sgm41562a_get_charge_current(void);

// 推荐充电电流: 电池容量的0.5C - 1C
// 例如: 200mAh电池 → 100mA - 200mA
```

#### 恒压充电(CV)配置

```c
// 充电电压范围: 3.840V - 4.608V
// 步进: 16mV
typedef enum {
    CHG_VOLT_3_840V = 0,
    CHG_VOLT_3_856V = 1,
    // ...
    CHG_VOLT_4_200V = 23,  // 常用值
    // ...
    CHG_VOLT_4_608V = 48,
} charge_voltage_t;

// 设置充电电压
int32_t sgm41562a_set_charge_voltage(charge_voltage_t voltage);

// 获取充电电压设置
charge_voltage_t sgm41562a_get_charge_voltage(void);
```

#### 终止电流配置

```c
// 终止电流范围: 60mA - 960mA
typedef enum {
    TERM_CURRENT_60MA   = 0,
    TERM_CURRENT_120MA  = 1,
    TERM_CURRENT_180MA  = 2,
    // ...
    TERM_CURRENT_960MA  = 15,
} term_current_t;

// 设置终止电流
int32_t sgm41562a_set_term_current(term_current_t current);

// 推荐: 电池容量的0.1C
// 例如: 200mAh电池 → 20mA
```

### 3. 充电时间保护设置

#### 安全定时器配置

```c
// 快充时间限制
typedef enum {
    FAST_CHG_TIMER_5H  = 0,   // 5小时
    FAST_CHG_TIMER_8H  = 1,   // 8小时
    FAST_CHG_TIMER_12H = 2,   // 12小时
    FAST_CHG_TIMER_20H = 3,   // 20小时
} fast_chg_timer_t;

// 设置快充定时器
int32_t sgm41562a_set_fast_chg_timer(fast_chg_timer_t timer);

// 使能/禁用安全定时器
int32_t sgm41562a_enable_safety_timer(bool enable);
```

#### 看门狗定时器配置

```c
// 看门狗超时时间
typedef enum {
    WDT_DISABLE = 0,  // 禁用
    WDT_40S     = 1,  // 40秒
    WDT_80S     = 2,  // 80秒
    WDT_160S    = 3,  // 160秒
} watchdog_timer_t;

// 设置看门狗定时器
int32_t sgm41562a_set_watchdog(watchdog_timer_t wdt);

// 喂狗(重置看门狗)
int32_t sgm41562a_reset_watchdog(void);
```

### 4. 船运模式设置

#### 船运模式说明

**船运模式**(Shipping Mode)也称为**运输模式**:
- 超低功耗模式(<1μA)
- 电池与系统完全隔离
- 防止运输/存储过程中电池耗电
- 只能通过充电器唤醒

#### 船运模式配置

```c
// 进入船运模式
int32_t sgm41562a_enter_shipping_mode(void);

// 注意: 进入船运模式后，芯片会关机
// 只能通过插入充电器唤醒

// 船运模式唤醒条件:
// 1. VIN插入(充电器接入)
// 2. 自动退出船运模式
```

#### 船运模式操作流程

```c
void enter_shipping_mode_procedure(void)
{
    // 1. 提示用户
    printf("即将进入船运模式，设备将关机\n");
    
    // 2. 保存重要数据
    save_critical_data();
    
    // 3. 关闭所有外设
    disable_all_peripherals();
    
    // 4. 进入船运模式
    sgm41562a_enter_shipping_mode();
    
    // 5. 此后代码不会执行，等待充电器唤醒
}
```

### 5. 电池状态监测

#### 充电状态查询

```c
// 充电状态
typedef enum {
    CHG_STATUS_NOT_CHARGING   = 0,  // 未充电
    CHG_STATUS_PRECHARGE      = 1,  // 预充电
    CHG_STATUS_FAST_CHARGING  = 2,  // 快充
    CHG_STATUS_CHARGE_DONE    = 3,  // 充电完成
} charge_status_t;

// 获取充电状态
charge_status_t sgm41562a_get_charge_status(void);
```

#### 电源状态查询

```c
// 电源状态结构
typedef struct {
    bool vin_good;          // VIN输入正常
    bool vbus_attached;     // VBUS连接
    bool battery_present;   // 电池在位
    bool thermal_regulation;// 温度调节中
} power_status_t;

// 获取电源状态
int32_t sgm41562a_get_power_status(power_status_t *status);
```

#### 故障状态查询

```c
// 故障状态
typedef struct {
    bool watchdog_fault;      // 看门狗故障
    bool input_fault;         // 输入故障
    bool thermal_shutdown;    // 过热关断
    bool battery_ovp;         // 电池过压
    bool charge_safety_timer; // 安全定时器超时
    bool ntc_fault;           // NTC故障
} fault_status_t;

// 获取故障状态
int32_t sgm41562a_get_fault_status(fault_status_t *status);
```

### 6. NTC温度监测

#### NTC配置

```c
// NTC功能
typedef enum {
    NTC_DISABLE      = 0,  // 禁用
    NTC_COOL_PROFILE = 1,  // 冷温曲线
    NTC_WARM_PROFILE = 2,  // 暖温曲线
    NTC_BOTH_PROFILE = 3,  // 双曲线
} ntc_config_t;

// 配置NTC
int32_t sgm41562a_set_ntc_config(ntc_config_t config);
```

#### 温度保护阈值

根据"软件.md"和原理图，NTC电阻值:
- **25°C**: R_NTC = 10.0kΩ → NTC_VDD = 0.500 × PMIC_VDD
- **50°C**: R_NTC = 4.29kΩ → NTC_VDD = 0.330 × PMIC_VDD
- **0°C**: R_NTC = 27.2kΩ → NTC_VDD = 0.655 × PMIC_VDD

```c
// 读取NTC电压
float sgm41562a_read_ntc_voltage(void);

// NTC温度转换
float sgm41562a_ntc_to_temperature(float ntc_voltage);
```

## 配置参数建议

### 典型充电参数配置

#### 200mAh电池

```c
// 推荐配置
prechg_current_t  prechg_i   = PRECHG_60MA;      // 预充60mA
charge_current_t  charge_i   = 200;              // 快充200mA (1C)
charge_voltage_t  charge_v   = CHG_VOLT_4_200V;  // 4.2V
term_current_t    term_i     = TERM_CURRENT_60MA;// 终止60mA
fast_chg_timer_t  timer      = FAST_CHG_TIMER_5H;// 5小时
```

#### 500mAh电池

```c
// 推荐配置
prechg_current_t  prechg_i   = PRECHG_120MA;     // 预充120mA
charge_current_t  charge_i   = 500;              // 快充500mA (1C)
charge_voltage_t  charge_v   = CHG_VOLT_4_200V;  // 4.2V
term_current_t    term_i     = TERM_CURRENT_120MA;// 终止120mA
fast_chg_timer_t  timer      = FAST_CHG_TIMER_8H;// 8小时
```

## 注意事项

### 硬件注意事项

1. **电池连接**
   - 使用合格的锂电池
   - 注意电池极性
   - 电池带保护板

2. **NTC温度检测**
   - NTC贴近电池
   - R18=7.5kΩ, NTC=10kΩ@25°C
   - 确保温度监测准确

3. **充电输入**
   - VIN输入5V±5%
   - 输入防反接保护
   - TVS浪涌保护

4. **PCB布局**
   - 大电流路径短粗
   - 电源去耦电容靠近芯片
   - 散热设计

### 软件注意事项

1. **初始化**
   ```c
   // 推荐初始化流程
   1. I2C初始化
   2. 读取芯片ID
   3. 配置充电参数
   4. 配置NTC
   5. 配置中断
   6. 使能充电
   ```

2. **充电管理**
   - 定期检查充电状态
   - 监控电池温度
   - 处理故障中断
   - 记录充电日志

3. **安全保护**
   - 过压保护
   - 过流保护
   - 温度保护
   - 定时保护

4. **看门狗**
   - 定期喂狗
   - 超时处理
   - 重启恢复

## 测试验证

### 基本功能测试

- [ ] I2C通信正常
- [ ] 芯片ID读取正确
- [ ] 寄存器读写正常
- [ ] 中断触发正常

### 充电功能测试

- [ ] 预充电功能
- [ ] 快充功能
- [ ] 恒压充电
- [ ] 充电完成检测

### 保护功能测试

- [ ] 过压保护
- [ ] 过流保护
- [ ] 温度保护
- [ ] 安全定时器

### 特殊功能测试

- [ ] 船运模式
- [ ] 看门狗功能
- [ ] NTC温度监测

## 交付清单

- [ ] `sgm41562a_driver.c/.h` - 驱动程序
- [ ] `sgm41562a_config.h` - 配置文件
- [ ] 使用示例代码
- [ ] 注意事项文档
- [ ] 测试报告

## 技术支持

### 常见问题

**Q1: 不充电?**
- 检查充电器输入
- 确认电池连接
- 检查充电使能

**Q2: 充电速度慢?**
- 检查充电电流设置
- 确认输入电流限制
- 检查温度是否过高

**Q3: 中断频繁触发?**
- 检查故障状态
- 确认NTC连接
- 检查电池状态

**Q4: 无法进入船运模式?**
- 确认电池电压
- 检查使能条件
- 确认配置正确

## 参考资料

- SGM41562A数据手册
- 锂电池充电管理应用笔记
- I2C通信协议
- 电池安全规范

---

**工程状态**: 待开发  
**创建日期**: 2024-12-01  
**最后更新**: 2024-12-01
