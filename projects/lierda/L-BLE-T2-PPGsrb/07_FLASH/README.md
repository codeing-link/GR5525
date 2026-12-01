# 07_FLASH - Flash擦写测试工程

## 工程概述

本工程用于测试和开发**外部QSPI Flash**的擦写功能。

## 硬件配置

### QSPI Flash接口

**芯片**: ZB25VQ128DJSG (U6) - 128Mbit SPI NOR Flash

| 信号 | GR5525引脚 | 引脚 | 引脚号 | 功能 | 说明 |
|------|-----------|------|--------|------|------|
| CS# | XIP_CS | XQSPI_CS | 43 | 片选 | 低有效 |
| CLK | XIP_CLK | XQSPI_CLK | 45 | 时钟 | 最高80MHz |
| IO0 | XIP_IO0 | XQSPI_IO0 | 48 | 数据0 | MOSI |
| IO1 | XIP_IO1 | XQSPI_IO1 | 47 | 数据1 | MISO |
| IO2 | XIP_IO2 | XQSPI_IO2 | 46 | 数据2 | WP# |
| IO3 | XIP_IO3 | XQSPI_IO3 | 44 | 数据3 | HOLD# |

**SDK宏定义**:
```c
#define FLASH_QSPI_ID           APP_QSPI_ID_0
// XQSPI引脚固定，不可更改
#define FLASH_CS_PIN            43               // XQSPI_CS
#define FLASH_CLK_PIN           45               // XQSPI_CLK
#define FLASH_IO0_PIN           48               // XQSPI_IO0
#define FLASH_IO1_PIN           47               // XQSPI_IO1
#define FLASH_IO2_PIN           46               // XQSPI_IO2
#define FLASH_IO3_PIN           44               // XQSPI_IO3
```

**⚠️ 重要**: XQSPI引脚由芯片功能固定，**不可更改**！

**Flash参数**:
- 容量: 128Mbit = 16MB
- 页大小: 256 Bytes
- 扇区大小: 4KB
- 块大小: 64KB
- 电源: DIG_1V (1V核心)

**引脚配置参考**: `SmartBand/hw/pin_definitions.md` (第3章)

## 功能需求

根据"软件.md"要求提供以下功能：

### 1. Flash初始化API (QSPI接口)

```c
// Flash初始化
int32_t flash_init(void);

// 读取Flash ID
uint32_t flash_read_id(void);

// 读取Flash容量
uint32_t flash_get_capacity(void);

// 示例
flash_init();
uint32_t id = flash_read_id();
printf("Flash ID: 0x%06X\n", id);
```

### 2. Flash的segment、bank擦除API

```c
// 扇区擦除 (4KB)
int32_t flash_erase_sector(uint32_t addr);

// Segment擦除 (通常64KB)
int32_t flash_erase_segment(uint32_t addr);

// Bank擦除 (通常一半容量)
int32_t flash_erase_bank(uint32_t bank_id);

// 整片擦除
int32_t flash_erase_chip(void);

// 示例
flash_erase_sector(0x10000);     // 擦除64KB处的4KB扇区
flash_erase_segment(0x100000);   // 擦除1MB处的64KB段
```

### 3. Flash的字节、字写函数

```c
// 写单字节
int32_t flash_write_byte(uint32_t addr, uint8_t data);

// 写多字节
int32_t flash_write_bytes(uint32_t addr, const uint8_t *data, uint32_t len);

// 写字 (32-bit)
int32_t flash_write_word(uint32_t addr, uint32_t data);

// 写多字
int32_t flash_write_words(uint32_t addr, const uint32_t *data, uint32_t count);

// 页编程 (通常256字节)
int32_t flash_write_page(uint32_t addr, const uint8_t *data, uint32_t len);

// 示例
uint8_t buf[256] = {0x01, 0x02, ...};
flash_write_bytes(0x1000, buf, 256);
```

### 读取函数

```c
// 读单字节
uint8_t flash_read_byte(uint32_t addr);

// 读多字节
int32_t flash_read_bytes(uint32_t addr, uint8_t *data, uint32_t len);

// 读字
uint32_t flash_read_word(uint32_t addr);

// 快速读取
int32_t flash_fast_read(uint32_t addr, uint8_t *data, uint32_t len);
```

### 高级功能

```c
// Flash状态
typedef struct {
    bool busy;              // 忙标志
    bool write_enabled;     // 写使能
    bool write_protected;   // 写保护
} flash_status_t;

// 获取状态
int32_t flash_get_status(flash_status_t *status);

// 写保护控制
int32_t flash_write_protect(bool enable);

// 等待操作完成
int32_t flash_wait_busy(uint32_t timeout_ms);

// 掉电保护
int32_t flash_power_down(void);
int32_t flash_power_up(void);
```

## 配置参数

### QSPI配置

```c
// board_config.h
#define FLASH_QSPI_ID           APP_QSPI_ID_0
#define FLASH_QSPI_CLK_PIN      APP_IO_PIN_X  // 待确认
#define FLASH_QSPI_CS_PIN       APP_IO_PIN_X
#define FLASH_QSPI_IO0_PIN      APP_IO_PIN_X
#define FLASH_QSPI_IO1_PIN      APP_IO_PIN_X
#define FLASH_QSPI_IO2_PIN      APP_IO_PIN_X
#define FLASH_QSPI_IO3_PIN      APP_IO_PIN_X

// QSPI参数
#define FLASH_QSPI_CLOCK        32000000      // 32MHz
#define FLASH_QSPI_MODE         QSPI_MODE_0   // 模式0
```

### Flash参数

```c
// Flash芯片参数
#define FLASH_PAGE_SIZE         256           // 页大小
#define FLASH_SECTOR_SIZE       4096          // 扇区大小 (4KB)
#define FLASH_SEGMENT_SIZE      65536         // 段大小 (64KB)
#define FLASH_CAPACITY          (16*1024*1024)// 总容量

// 超时设置
#define FLASH_ERASE_TIMEOUT_MS  5000          // 擦除超时
#define FLASH_WRITE_TIMEOUT_MS  1000          // 写入超时
```

## 注意事项

### 硬件注意事项

1. **QSPI接口**
   - 保持信号线长度一致
   - PCB走线阻抗匹配
   - 高速信号远离干扰源

2. **电源**
   - Flash需要稳定3.3V供电
   - 去耦电容靠近Flash芯片
   - 注意上电时序

3. **写保护**
   - 注意WP引脚状态
   - 防止误操作

### 软件注意事项

1. **擦写规则**
   - 写入前必须先擦除
   - 擦除单位: 扇区(4KB)或更大
   - 写入单位: 字节或页(256B)
   - 不能跨页写入

2. **地址对齐**
   - 扇区擦除地址必须4KB对齐
   - 段擦除地址必须64KB对齐
   - 页编程地址必须256B对齐

3. **状态检查**
   - 操作前检查busy标志
   - 操作后等待完成
   - 超时处理

4. **数据完整性**
   - 写入后校验
   - CRC检查
   - 坏块管理(如需要)

## 测试验证

### 基本功能测试

- [ ] QSPI通信正常
- [ ] Flash ID读取正确
- [ ] 读写功能正常
- [ ] 擦除功能正常

### 性能测试

- [ ] 读取速度
- [ ] 写入速度
- [ ] 擦除时间
- [ ] 功耗测试

### 可靠性测试

- [ ] 擦写循环测试
- [ ] 掉电保护测试
- [ ] 长时间运行稳定性

## 交付清单

- [ ] `flash_qspi_driver.c/.h` - QSPI驱动
- [ ] `flash_ops.c/.h` - Flash操作函数
- [ ] `flash_config.h` - 配置文件
- [ ] 使用示例代码

## 技术支持

### 常见问题

**Q1: 读不到Flash ID?**
- 检查QSPI接线
- 确认电源供电
- 检查时钟配置

**Q2: 写入失败?**
- 确认已擦除
- 检查写使能
- 检查地址对齐

**Q3: 数据错误?**
- 检查时序
- 降低QSPI时钟
- 检查电源稳定性

## 参考资料

- GR5525 QSPI应用笔记
- Flash芯片数据手册
- QSPI协议规范

---

**工程状态**: 待开发  
**创建日期**: 2024-12-01  
**最后更新**: 2024-12-01
