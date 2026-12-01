# 08_OTA - BLE OTA升级测试工程

## 工程概述

本工程用于测试和开发**BLE OTA (Over-The-Air)固件升级**功能。

**注意**: 本模块**不负责手机APP端软件**，仅提供设备端OTA功能。

## 硬件配置

### BLE无线通信

**射频**: GR5525内置BLE 5.3

| 功能 | 说明 |
|------|------|
| 射频芯片 | GR5525内置 |
| 射频引脚 | RF_TRX (引脚2) - 内部连接 |
| 天线 | 板载天线 (ANT1) |
| BLE版本 | BLE 5.3 |
| 发射功率 | 最高+6dBm |
| 接收灵敏度 | -97dBm@1Mbps |
| 传输速率 | 最高2Mbps |

**无需GPIO配置** - BLE使用芯片内置射频模块

**调试串口** (POGO PIN复用):
```c
#define DEBUG_UART_ID           APP_UART_ID_0
#define DEBUG_TX_PIN            APP_IO_PIN_0     // GPIO_0 (引脚4) - UART0_TX/SWD_CLK
#define DEBUG_RX_PIN            APP_IO_PIN_1     // GPIO_1 (引脚5) - UART0_RX/SWD_IO
#define DEBUG_UART_BAUDRATE     115200
```

**引脚配置参考**: `SmartBand/hw/pin_definitions.md` (第13章 RF射频)

## 功能需求

根据"软件.md"要求：**提供双区升级案例**

### OTA升级原理

```
Flash分区布局:
┌─────────────────┐ 0x00000000
│   Bootloader    │ 引导程序
├─────────────────┤ 0x00202000
│   固件区A       │ 运行区 (当前固件)
│   (Primary)     │
├─────────────────┤ 0x00402000
│   固件区B       │ 下载区 (新固件)
│   (Secondary)   │
├─────────────────┤ 0x00602000
│   用户数据区    │ 配置、日志等
└─────────────────┘
```

### 1. 双区升级流程

```
[正常运行] → [接收新固件] → [写入区B] → [校验] → [重启] → [Bootloader交换] → [运行新固件]
   区A           BLE传输        区B       CRC      复位     A↔B切换         区A
```

#### 升级状态机

```c
typedef enum {
    OTA_STATE_IDLE          = 0,  // 空闲
    OTA_STATE_READY         = 1,  // 准备就绪
    OTA_STATE_RECEIVING     = 2,  // 接收中
    OTA_STATE_VERIFYING     = 3,  // 校验中
    OTA_STATE_COMPLETE      = 4,  // 完成
    OTA_STATE_ERROR         = 5,  // 错误
} ota_state_t;

// 获取OTA状态
ota_state_t ota_get_state(void);
```

### 2. OTA服务定义

```c
// OTA服务UUID (128-bit)
#define OTA_SERVICE_UUID        0x01, 0x02, 0x03, ...

// OTA特征值
#define OTA_CHAR_CONTROL_UUID   // 控制特征
#define OTA_CHAR_DATA_UUID      // 数据特征
#define OTA_CHAR_STATUS_UUID    // 状态特征
```

#### 控制命令

```c
typedef enum {
    OTA_CMD_START       = 0x01,  // 开始升级
    OTA_CMD_STOP        = 0x02,  // 停止升级
    OTA_CMD_VERIFY      = 0x03,  // 校验固件
    OTA_CMD_ACTIVATE    = 0x04,  // 激活新固件
    OTA_CMD_RESET       = 0x05,  // 复位设备
} ota_command_t;

// 发送OTA命令
int32_t ota_send_command(ota_command_t cmd);
```

### 3. 固件接收

```c
// OTA固件信息
typedef struct {
    uint32_t firmware_version;  // 固件版本
    uint32_t firmware_size;     // 固件大小
    uint32_t crc32;             // CRC32校验值
    uint32_t block_size;        // 块大小
    uint32_t total_blocks;      // 总块数
} ota_firmware_info_t;

// 开始OTA升级
int32_t ota_start(ota_firmware_info_t *info);

// 接收数据块
int32_t ota_receive_block(uint32_t block_index, 
                           const uint8_t *data, 
                           uint16_t length);

// 完成接收
int32_t ota_finish(void);
```

### 4. 数据写入Flash

```c
// 写入固件数据到区B
int32_t ota_write_firmware(uint32_t offset, 
                            const uint8_t *data, 
                            uint32_t length);

// 擦除固件区B
int32_t ota_erase_secondary(void);

// 读取固件数据
int32_t ota_read_firmware(uint32_t offset, 
                           uint8_t *data, 
                           uint32_t length);
```

### 5. 固件校验

```c
// CRC32校验
uint32_t ota_calculate_crc32(uint32_t addr, uint32_t size);

// 校验固件完整性
int32_t ota_verify_firmware(ota_firmware_info_t *info);

// 签名验证(可选)
int32_t ota_verify_signature(const uint8_t *signature);
```

### 6. 固件切换

```c
// 标记新固件为待激活
int32_t ota_mark_new_firmware(void);

// Bootloader将在重启时切换固件
int32_t ota_trigger_update(void);

// 回滚到旧固件
int32_t ota_rollback(void);
```

### 7. 进度通知

```c
// OTA进度回调
typedef void (*ota_progress_callback_t)(uint32_t percent);

// 注册进度回调
int32_t ota_register_progress_callback(ota_progress_callback_t callback);

// 获取当前进度
uint32_t ota_get_progress(void);
```

## 配置参数

### Flash分区配置

```c
// board_config.h
#define OTA_FIRMWARE_A_ADDR     0x00202000    // 固件区A起始地址
#define OTA_FIRMWARE_A_SIZE     0x00200000    // 固件区A大小 (2MB)

#define OTA_FIRMWARE_B_ADDR     0x00402000    // 固件区B起始地址
#define OTA_FIRMWARE_B_SIZE     0x00200000    // 固件区B大小 (2MB)

#define OTA_BOOTLOADER_ADDR     0x00000000    // Bootloader地址
#define OTA_BOOTLOADER_SIZE     0x00202000    // Bootloader大小
```

### OTA参数配置

```c
// OTA块大小
#define OTA_BLOCK_SIZE          512           // 每块512字节

// 超时设置
#define OTA_RECEIVE_TIMEOUT_MS  60000         // 接收超时60秒
#define OTA_VERIFY_TIMEOUT_MS   10000         // 校验超时10秒

// 重试次数
#define OTA_MAX_RETRY           3             // 最大重试次数
```

### BLE连接参数

```c
// OTA时的BLE参数
#define OTA_CONN_INTERVAL_MIN   6             // 7.5ms
#define OTA_CONN_INTERVAL_MAX   6             // 7.5ms
#define OTA_SLAVE_LATENCY       0
#define OTA_CONN_TIMEOUT        400           // 4秒
```

## OTA升级流程示例

### 完整流程代码

```c
void ota_upgrade_procedure(void)
{
    int32_t ret;
    
    // 1. 接收固件信息
    ota_firmware_info_t info;
    ret = ota_receive_info(&info);
    if (ret != 0) {
        printf("接收固件信息失败\n");
        return;
    }
    
    // 2. 擦除固件区B
    printf("擦除目标区域...\n");
    ret = ota_erase_secondary();
    if (ret != 0) {
        printf("擦除失败\n");
        return;
    }
    
    // 3. 开始OTA
    ret = ota_start(&info);
    if (ret != 0) {
        printf("OTA启动失败\n");
        return;
    }
    
    // 4. 接收固件数据
    printf("接收固件数据...\n");
    uint32_t block_index = 0;
    while (block_index < info.total_blocks) {
        uint8_t block_data[OTA_BLOCK_SIZE];
        uint16_t block_len;
        
        // 接收一块数据
        ret = ota_receive_block(block_index, block_data, &block_len);
        if (ret != 0) {
            printf("接收块 %d 失败\n", block_index);
            ota_stop();
            return;
        }
        
        // 显示进度
        uint32_t percent = (block_index * 100) / info.total_blocks;
        printf("进度: %d%%\r", percent);
        
        block_index++;
    }
    
    // 5. 完成接收
    ret = ota_finish();
    if (ret != 0) {
        printf("完成失败\n");
        return;
    }
    
    // 6. 校验固件
    printf("\n校验固件...\n");
    ret = ota_verify_firmware(&info);
    if (ret != 0) {
        printf("校验失败\n");
        return;
    }
    
    // 7. 标记新固件
    ret = ota_mark_new_firmware();
    if (ret != 0) {
        printf("标记失败\n");
        return;
    }
    
    // 8. 重启设备
    printf("升级完成，即将重启...\n");
    delay_ms(1000);
    ota_trigger_update();
}
```

## 注意事项

### 硬件注意事项

1. **Flash空间**
   - 确保Flash足够存放双份固件
   - 预留Bootloader和用户数据空间

2. **电源稳定性**
   - OTA过程中确保电源稳定
   - 建议电量>30%时才允许升级
   - 充电时可以升级

### 软件注意事项

1. **数据完整性**
   - 每个数据块校验
   - 整体CRC校验
   - 签名验证(可选)

2. **错误处理**
   - 传输中断恢复
   - 校验失败回滚
   - 超时处理

3. **用户体验**
   - 显示升级进度
   - 升级时禁止其他操作
   - 低电量提示

4. **版本管理**
   - 记录当前版本号
   - 防止降级(可选)
   - 版本兼容性检查

5. **Bootloader要求**
   - 实现固件切换逻辑
   - 实现回滚机制
   - 保护Bootloader自身

## 测试验证

### 基本功能测试

- [ ] BLE连接正常
- [ ] OTA服务发现
- [ ] 数据接收正常
- [ ] Flash写入正常

### 升级流程测试

- [ ] 完整升级流程
- [ ] 固件校验
- [ ] 固件切换
- [ ] 回滚功能

### 异常场景测试

- [ ] 传输中断恢复
- [ ] 校验失败处理
- [ ] 掉电保护
- [ ] 低电量处理

### 性能测试

- [ ] 传输速度
- [ ] 升级总时间
- [ ] 功耗测试

## 交付清单

- [ ] `ota_service.c/.h` - OTA BLE服务
- [ ] `ota_manager.c/.h` - OTA管理器
- [ ] `ota_flash.c/.h` - Flash操作
- [ ] `ota_bootloader.c/.h` - Bootloader接口
- [ ] 使用示例代码
- [ ] Bootloader工程(如需要)

## 技术支持

### 常见问题

**Q1: 升级失败?**
- 检查电量
- 检查BLE连接
- 查看错误日志

**Q2: 升级后无法启动?**
- 检查固件完整性
- 尝试回滚
- 检查Bootloader

**Q3: 传输速度慢?**
- 优化BLE连接参数
- 增大数据块大小
- 检查射频环境

## 参考资料

- GR5525 BLE OTA应用笔记
- Bootloader设计指南
- BLE数据传输优化

---

**工程状态**: 待开发  
**创建日期**: 2024-12-01  
**最后更新**: 2024-12-01
