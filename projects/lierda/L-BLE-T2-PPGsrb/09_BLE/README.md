# 09_BLE - BLE基本通讯测试工程

## 工程概述

本工程用于测试和开发**BLE基本通讯**功能。

**注意**: 本模块**不负责手机APP端软件**，仅提供设备端BLE通讯功能。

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

根据"软件.md"要求提供以下功能：

### 1. 基本串口透传案例

#### 透传服务定义

```c
// 透传服务UUID
#define UART_SERVICE_UUID       0xXXXX    // 自定义16-bit UUID

// 透传特征值
#define UART_TX_CHAR_UUID       0xXXXX    // TX特征(设备→手机)
#define UART_RX_CHAR_UUID       0xXXXX    // RX特征(手机→设备)
```

#### 数据透传API

```c
// 初始化串口透传服务
int32_t ble_uart_service_init(void);

// 发送数据到手机(TX)
int32_t ble_uart_send(const uint8_t *data, uint16_t length);

// 接收数据回调(RX)
typedef void (*ble_uart_rx_callback_t)(const uint8_t *data, uint16_t length);

// 注册接收回调
int32_t ble_uart_register_rx_callback(ble_uart_rx_callback_t callback);

// 示例
void uart_rx_handler(const uint8_t *data, uint16_t len)
{
    printf("收到数据: ");
    for (int i = 0; i < len; i++) {
        printf("%02X ", data[i]);
    }
    printf("\n");
    
    // 回显数据
    ble_uart_send(data, len);
}
```

#### 透传流控

```c
// 检查是否可以发送
bool ble_uart_can_send(void);

// 获取发送队列剩余空间
uint16_t ble_uart_get_tx_free_space(void);

// 等待发送完成
int32_t ble_uart_wait_tx_complete(uint32_t timeout_ms);
```

### 2. 传统配对、绑定、加密

#### 安全模式

```c
typedef enum {
    BLE_SEC_MODE_NO_SECURITY    = 0,  // 无安全
    BLE_SEC_MODE_UNAUTHENTICATED= 1,  // 未认证加密
    BLE_SEC_MODE_AUTHENTICATED  = 2,  // 认证加密
} ble_security_mode_t;

// 设置安全模式
int32_t ble_set_security_mode(ble_security_mode_t mode);
```

#### 配对(Pairing)

```c
// 配对参数
typedef struct {
    bool    bonding;            // 是否绑定
    bool    mitm;               // 中间人保护
    bool    secure_connection;  // 安全连接
    uint8_t io_capability;      // IO能力
} ble_pairing_config_t;

// IO能力定义
typedef enum {
    BLE_IO_DISPLAY_ONLY       = 0,  // 仅显示
    BLE_IO_DISPLAY_YESNO      = 1,  // 显示+确认
    BLE_IO_KEYBOARD_ONLY      = 2,  // 仅键盘
    BLE_IO_NO_INPUT_NO_OUTPUT = 3,  // 无IO
    BLE_IO_KEYBOARD_DISPLAY   = 4,  // 键盘+显示
} ble_io_capability_t;

// 配置配对参数
int32_t ble_config_pairing(ble_pairing_config_t *config);

// 发起配对
int32_t ble_start_pairing(uint16_t conn_handle);

// 配对事件回调
typedef void (*ble_pairing_callback_t)(uint16_t conn_handle, 
                                        bool success);
int32_t ble_register_pairing_callback(ble_pairing_callback_t callback);
```

#### 绑定(Bonding)

```c
// 绑定信息存储
typedef struct {
    uint8_t  peer_addr[6];      // 对端地址
    uint8_t  peer_addr_type;    // 地址类型
    uint8_t  ltk[16];           // 长期密钥
    uint8_t  irk[16];           // 身份解析密钥
    uint8_t  csrk[16];          // 连接签名解析密钥
} ble_bond_info_t;

// 保存绑定信息
int32_t ble_save_bond_info(ble_bond_info_t *info);

// 加载绑定信息
int32_t ble_load_bond_info(const uint8_t *peer_addr, 
                            ble_bond_info_t *info);

// 删除绑定信息
int32_t ble_delete_bond_info(const uint8_t *peer_addr);

// 删除所有绑定信息
int32_t ble_delete_all_bonds(void);

// 获取绑定设备数量
uint8_t ble_get_bond_count(void);
```

#### 加密(Encryption)

```c
// 使用默认密码(Pass Key)
#define BLE_DEFAULT_PASSKEY     123456

// 设置密码
int32_t ble_set_passkey(uint32_t passkey);

// 密码显示回调(用于显示密码给用户)
typedef void (*ble_passkey_display_callback_t)(uint32_t passkey);
int32_t ble_register_passkey_display_callback(
    ble_passkey_display_callback_t callback);

// 密码输入回调(用于接收用户输入的密码)
typedef void (*ble_passkey_input_callback_t)(void);
int32_t ble_register_passkey_input_callback(
    ble_passkey_input_callback_t callback);

// 输入密码
int32_t ble_input_passkey(uint16_t conn_handle, uint32_t passkey);

// 加密状态回调
typedef void (*ble_encryption_callback_t)(uint16_t conn_handle, 
                                           bool encrypted);
int32_t ble_register_encryption_callback(ble_encryption_callback_t callback);
```

### 3. BLE基本功能

#### 广播(Advertising)

```c
// 广播参数
typedef struct {
    uint16_t interval_min;      // 最小间隔(单位:0.625ms)
    uint16_t interval_max;      // 最大间隔(单位:0.625ms)
    uint8_t  type;              // 广播类型
    uint8_t  channel_map;       // 信道映射
    uint8_t  filter_policy;     // 过滤策略
} ble_adv_params_t;

// 开始广播
int32_t ble_start_advertising(ble_adv_params_t *params);

// 停止广播
int32_t ble_stop_advertising(void);

// 设置广播数据
int32_t ble_set_adv_data(const uint8_t *data, uint8_t length);

// 设置扫描响应数据
int32_t ble_set_scan_rsp_data(const uint8_t *data, uint8_t length);
```

#### 连接管理

```c
// 连接参数
typedef struct {
    uint16_t conn_interval_min; // 最小连接间隔
    uint16_t conn_interval_max; // 最大连接间隔
    uint16_t slave_latency;     // 从机延迟
    uint16_t conn_timeout;      // 连接超时
} ble_conn_params_t;

// 更新连接参数
int32_t ble_update_conn_params(uint16_t conn_handle, 
                                ble_conn_params_t *params);

// 断开连接
int32_t ble_disconnect(uint16_t conn_handle);

// 连接事件回调
typedef void (*ble_connect_callback_t)(uint16_t conn_handle);
typedef void (*ble_disconnect_callback_t)(uint16_t conn_handle, 
                                           uint8_t reason);

int32_t ble_register_connect_callback(ble_connect_callback_t callback);
int32_t ble_register_disconnect_callback(ble_disconnect_callback_t callback);
```

#### 设备信息服务

```c
// 设置设备名称
int32_t ble_set_device_name(const char *name);

// 设置制造商信息
int32_t ble_set_manufacturer_name(const char *manufacturer);

// 设置硬件版本
int32_t ble_set_hardware_version(const char *hw_version);

// 设置固件版本
int32_t ble_set_firmware_version(const char *fw_version);

// 设置序列号
int32_t ble_set_serial_number(const char *serial);
```

## 配置参数

### BLE基本配置

```c
// board_config.h

// 设备名称
#define BLE_DEVICE_NAME         "GR5525_Band"

// 广播参数
#define BLE_ADV_INTERVAL_MIN    160     // 100ms
#define BLE_ADV_INTERVAL_MAX    160     // 100ms

// 连接参数
#define BLE_CONN_INTERVAL_MIN   6       // 7.5ms
#define BLE_CONN_INTERVAL_MAX   6       // 7.5ms
#define BLE_SLAVE_LATENCY       0
#define BLE_CONN_TIMEOUT        400     // 4s

// 安全参数
#define BLE_DEFAULT_PASSKEY     123456
#define BLE_IO_CAPABILITY       BLE_IO_NO_INPUT_NO_OUTPUT
```

### 性能配置

```c
// MTU大小
#define BLE_MAX_MTU             247

// 连接数
#define BLE_MAX_CONNECTIONS     1

// TX功率
#define BLE_TX_POWER            6       // +6dBm
```

## 应用示例

### 透传测试

```c
void ble_uart_test(void)
{
    // 初始化
    ble_uart_service_init();
    ble_uart_register_rx_callback(uart_rx_handler);
    
    // 开始广播
    ble_adv_params_t adv_params = {
        .interval_min = BLE_ADV_INTERVAL_MIN,
        .interval_max = BLE_ADV_INTERVAL_MAX,
    };
    ble_start_advertising(&adv_params);
    
    // 等待连接...
    
    // 发送测试数据
    const char *test_msg = "Hello BLE!";
    ble_uart_send((uint8_t*)test_msg, strlen(test_msg));
}
```

### 配对绑定示例

```c
void ble_pairing_test(void)
{
    // 配置配对参数
    ble_pairing_config_t config = {
        .bonding = true,
        .mitm = true,
        .secure_connection = true,
        .io_capability = BLE_IO_NO_INPUT_NO_OUTPUT,
    };
    ble_config_pairing(&config);
    
    // 设置默认密码
    ble_set_passkey(BLE_DEFAULT_PASSKEY);
    
    // 注册回调
    ble_register_pairing_callback(pairing_callback);
    ble_register_encryption_callback(encryption_callback);
    
    // 开始广播，等待连接和配对...
}
```

## 注意事项

### 软件注意事项

1. **数据传输**
   - 注意MTU大小限制
   - 实现流控机制
   - 避免发送队列溢出

2. **安全性**
   - 使用加密连接
   - 定期更换密钥
   - 安全存储绑定信息

3. **用户体验**
   - 快速响应连接请求
   - 合理的超时设置
   - 友好的错误提示

4. **功耗优化**
   - 合理设置广播间隔
   - 使用从机延迟
   - 空闲时断开连接

## 测试验证

### 基本功能测试

- [ ] 广播正常
- [ ] 连接正常
- [ ] 数据收发正常
- [ ] 断开连接正常

### 安全功能测试

- [ ] 配对流程
- [ ] 绑定功能
- [ ] 加密通信
- [ ] 密码验证

### 性能测试

- [ ] 传输速率
- [ ] 连接稳定性
- [ ] 射频性能
- [ ] 功耗测试

## 交付清单

- [ ] `ble_service.c/.h` - BLE服务
- [ ] `ble_uart.c/.h` - 串口透传
- [ ] `ble_security.c/.h` - 安全管理
- [ ] `ble_config.h` - 配置文件
- [ ] 使用示例代码

## 技术支持

### 常见问题

**Q1: 无法连接?**
- 检查广播是否开启
- 确认设备名称
- 检查信号强度

**Q2: 配对失败?**
- 检查IO能力配置
- 确认密码正确
- 删除旧的绑定信息

**Q3: 数据丢失?**
- 检查MTU大小
- 实现流控
- 降低发送速率

## 参考资料

- GR5525 BLE协议栈文档
- BLE Core Specification
- BLE安全最佳实践

---

**工程状态**: 待开发  
**创建日期**: 2024-12-01  
**最后更新**: 2024-12-01
