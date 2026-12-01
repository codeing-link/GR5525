/**
 *****************************************************************************************
 * @file board_config.h
 * @brief L-BLE-T2-PPGsrb 硬件配置定义
 *
 * 本文件根据 SmartBand/hw/pin_definitions.md 整理
 * 包含所有外设的引脚定义和配置参数
 *
 *****************************************************************************************
 */

#ifndef __BOARD_CONFIG_H__
#define __BOARD_CONFIG_H__

#include "app_io.h"
#include "app_i2c.h"
#include "app_spi.h"
#include "app_uart.h"
#include "app_pwm.h"
#include "app_adc.h"
#include "app_qspi.h"

/*
 * 产品信息
 ****************************************************************************************
 */
#define PRODUCT_NAME            "L-BLE-T2-PPGsrb"
#define HARDWARE_VERSION        "V1.0"
#define PCB_DATE                "2026-11-02"

/*
 * PPG传感器 GH3020 (SPI接口)
 ****************************************************************************************
 */
#define PPG_SPI_ID              APP_SPI_ID_0

// SPI引脚: GPIO_3/4/5/6
#define PPG_SPI_CLK_PIN         APP_IO_PIN_3     // GPIO_3 (引脚7)
#define PPG_SPI_CLK_TYPE        APP_IO_TYPE_GPIOA

#define PPG_SPI_MOSI_PIN        APP_IO_PIN_4     // GPIO_4 (引脚8)
#define PPG_SPI_MOSI_TYPE       APP_IO_TYPE_GPIOA

#define PPG_SPI_MISO_PIN        APP_IO_PIN_5     // GPIO_5 (引脚9)
#define PPG_SPI_MISO_TYPE       APP_IO_TYPE_GPIOA

#define PPG_SPI_CS_PIN          APP_IO_PIN_6     // GPIO_6 (引脚10)
#define PPG_SPI_CS_TYPE         APP_IO_TYPE_GPIOA

// 控制引脚
#define PPG_INT_PIN             APP_IO_PIN_3     // AON_GPIO_3 (引脚39)
#define PPG_INT_TYPE            APP_IO_TYPE_AON

#define PPG_RST_PIN             APP_IO_PIN_7     // GPIO_7 (引脚11)
#define PPG_RST_TYPE            APP_IO_TYPE_GPIOA

// SPI配置
#define PPG_SPI_CLOCK           10000000         // 10MHz
#define PPG_SPI_MODE            SPI_MODE_0

/*
 * 加速度计 SCA20H / SC7A20H (I2C0接口)
 ****************************************************************************************
 */
#define ACC_I2C_ID              APP_I2C_ID_0

// I2C引脚: GPIO_30/26
#define ACC_SCL_PIN             APP_IO_PIN_30    // GPIO_30 (引脚52)
#define ACC_SCL_TYPE            APP_IO_TYPE_GPIOA

#define ACC_SDA_PIN             APP_IO_PIN_26    // GPIO_26 (引脚53)
#define ACC_SDA_TYPE            APP_IO_TYPE_GPIOA

// 中断引脚
#define ACC_INT1_PIN            APP_IO_PIN_0     // AON_GPIO_0 (引脚36)
#define ACC_INT1_TYPE           APP_IO_TYPE_AON

#define ACC_INT2_PIN            APP_IO_PIN_1     // AON_GPIO_1 (引脚37)
#define ACC_INT2_TYPE           APP_IO_TYPE_AON

// I2C配置
#define ACC_I2C_ADDR            0x18             // SA0=GND, 或0x19(SA0=VDD)
#define ACC_I2C_SPEED           400000           // 400kHz

/*
 * 温度传感器 NST112x (I2C1接口)
 ****************************************************************************************
 */
#define TEMP_I2C_ID             APP_I2C_ID_1

// I2C引脚: GPIO_8/9
#define TEMP_SDA_PIN            APP_IO_PIN_8     // GPIO_8 (引脚12)
#define TEMP_SDA_TYPE           APP_IO_TYPE_GPIOA

#define TEMP_SCL_PIN            APP_IO_PIN_9     // GPIO_9 (引脚13)
#define TEMP_SCL_TYPE           APP_IO_TYPE_GPIOA

// I2C配置
#define TEMP_I2C_ADDR           0x48             // A0=GND, A1=GND
#define TEMP_I2C_SPEED          400000           // 400kHz

/*
 * 电源管理 SGM41562A (I2C3接口)
 ****************************************************************************************
 */
#define PMIC_I2C_ID             APP_I2C_ID_3

// I2C引脚: GPIO_10/11
#define PMIC_SCL_PIN            APP_IO_PIN_10    // GPIO_10 (引脚14)
#define PMIC_SCL_TYPE           APP_IO_TYPE_GPIOA

#define PMIC_SDA_PIN            APP_IO_PIN_11    // GPIO_11 (引脚15)
#define PMIC_SDA_TYPE           APP_IO_TYPE_GPIOA

// 中断引脚
#define PMIC_INT_PIN            APP_IO_PIN_2     // AON_GPIO_2 (引脚38)
#define PMIC_INT_TYPE           APP_IO_TYPE_AON

// I2C配置
#define PMIC_I2C_ADDR           0x6B             // 固定地址
#define PMIC_I2C_SPEED          400000           // 400kHz

/*
 * 振动马达
 ****************************************************************************************
 */
#define MOTOR_PIN               APP_IO_PIN_12    // GPIO_12 (引脚16)
#define MOTOR_TYPE              APP_IO_TYPE_GPIOA
#define MOTOR_ACTIVE_LEVEL      APP_IO_PIN_SET   // 高电平有效

// PWM配置(可选，用于强度控制)
#define MOTOR_PWM_ID            APP_PWM_ID_0
#define MOTOR_PWM_CHANNEL       APP_PWM_ACTIVE_CHANNEL_A
#define MOTOR_PWM_FREQ          1000             // 1kHz

/*
 * 蜂鸣器 (PWM驱动)
 ****************************************************************************************
 */
#define BEEP_PIN                APP_IO_PIN_3     // MSIO_3 (引脚31)
#define BEEP_TYPE               APP_IO_TYPE_MSIO

// PWM配置
#define BEEP_PWM_ID             APP_PWM_ID_1
#define BEEP_PWM_CHANNEL        APP_PWM_ACTIVE_CHANNEL_A
#define BEEP_PWM_FREQ           4000             // 4kHz (谐振频率)

/*
 * RGB LED灯
 ****************************************************************************************
 */
// 红色LED
#define LED_RED_PIN             APP_IO_PIN_1     // MSIO_1 (引脚33)
#define LED_RED_TYPE            APP_IO_TYPE_MSIO

// 绿色LED
#define LED_GREEN_PIN           APP_IO_PIN_0     // MSIO_0 (引脚34)
#define LED_GREEN_TYPE          APP_IO_TYPE_MSIO

// 蓝色LED
#define LED_BLUE_PIN            APP_IO_PIN_2     // MSIO_2 (引脚32)
#define LED_BLUE_TYPE           APP_IO_TYPE_MSIO

// PWM配置(用于呼吸灯效果)
#define LED_PWM_FREQ            1000             // 1kHz
#define LED_ACTIVE_LEVEL        APP_IO_PIN_RESET // 低电平点亮(共阳极)

/*
 * Flash存储 ZB25VQ128D (XQSPI接口, 固定引脚)
 ****************************************************************************************
 */
#define FLASH_QSPI_ID           APP_QSPI_ID_0

// XQSPI引脚 (固定，不可更改)
#define FLASH_CS_PIN            43               // XQSPI_CS
#define FLASH_CLK_PIN           45               // XQSPI_CLK
#define FLASH_IO0_PIN           48               // XQSPI_IO0
#define FLASH_IO1_PIN           47               // XQSPI_IO1
#define FLASH_IO2_PIN           46               // XQSPI_IO2
#define FLASH_IO3_PIN           44               // XQSPI_IO3

// Flash参数
#define FLASH_SIZE              (16 * 1024 * 1024)  // 128Mbit = 16MB
#define FLASH_PAGE_SIZE         256
#define FLASH_SECTOR_SIZE       4096             // 4KB
#define FLASH_BLOCK_SIZE        65536            // 64KB
#define FLASH_QSPI_CLOCK        32000000         // 32MHz

/*
 * 实体按键
 ****************************************************************************************
 */
#define KEY1_PIN                APP_IO_PIN_4     // AON_GPIO_4 (引脚40)
#define KEY1_TYPE               APP_IO_TYPE_AON
#define KEY1_ACTIVE_LEVEL       APP_IO_PIN_RESET // 低电平有效(按下)

/*
 * 触摸按键
 ****************************************************************************************
 */
#define TK_PIN                  APP_IO_PIN_6     // AON_GPIO_6 (引脚42)
#define TK_TYPE                 APP_IO_TYPE_AON

/*
 * 调试串口 (通过POGO PIN复用)
 ****************************************************************************************
 */
#define DEBUG_UART_ID           APP_UART_ID_0
#define DEBUG_TX_PIN            APP_IO_PIN_0     // GPIO_0 (引脚4) - UART0_TX/SWD_CLK
#define DEBUG_TX_TYPE           APP_IO_TYPE_GPIOA
#define DEBUG_RX_PIN            APP_IO_PIN_1     // GPIO_1 (引脚5) - UART0_RX/SWD_IO
#define DEBUG_RX_TYPE           APP_IO_TYPE_GPIOA
#define DEBUG_UART_BAUDRATE     115200

/*
 * 电源控制
 ****************************************************************************************
 */
// 升压DC/DC使能 (VLED 4.5V)
#define BOOST_EN_PIN            APP_IO_PIN_13    // GPIO_13 (引脚18)
#define BOOST_EN_TYPE           APP_IO_TYPE_GPIOA
#define BOOST_ACTIVE_LEVEL      APP_IO_PIN_SET   // 高电平使能

// 电池电压ADC采样
#define BAT_AD_PIN              APP_IO_PIN_4     // MSIO_4 (引脚30)
#define BAT_AD_TYPE             APP_IO_TYPE_MSIO
#define BAT_AD_CHANNEL          ADC_INPUT_SRC_IO4

/*
 * 看门狗相关
 ****************************************************************************************
 */
// 喂狗信号
#define WDI_PIN                 APP_IO_PIN_14    // GPIO_14 (引脚19)
#define WDI_TYPE                APP_IO_TYPE_GPIOA

// 电源故障输入
#define nPFO_PIN                APP_IO_PIN_5     // AON_GPIO_5 (引脚41)
#define nPFO_TYPE               APP_IO_TYPE_AON

/*
 * 硬件版本识别
 ****************************************************************************************
 */
#define VER0_PIN                APP_IO_PIN_16    // GPIO_16 (引脚51)
#define VER0_TYPE               APP_IO_TYPE_GPIOA

#define VER1_PIN                APP_IO_PIN_15    // GPIO_15 (引脚20)
#define VER1_TYPE               APP_IO_TYPE_GPIOA

// 版本定义
#define HW_VER_BETA             0x00             // VER1=0, VER0=0
#define HW_VER_1_0              0x01             // VER1=0, VER0=1
#define HW_VER_2_0              0x02             // VER1=1, VER0=0
#define HW_VER_3_0              0x03             // VER1=1, VER0=1

/*
 * BLE配置
 ****************************************************************************************
 */
#define BLE_DEVICE_NAME         "GR5525_Band"
#define BLE_ADV_INTERVAL_MIN    160              // 100ms
#define BLE_ADV_INTERVAL_MAX    160              // 100ms
#define BLE_CONN_INTERVAL_MIN   6                // 7.5ms
#define BLE_CONN_INTERVAL_MAX   6                // 7.5ms
#define BLE_SLAVE_LATENCY       0
#define BLE_CONN_TIMEOUT        400              // 4s
#define BLE_MAX_MTU             247

/*
 * OTA配置
 ****************************************************************************************
 */
#define OTA_FIRMWARE_A_ADDR     0x00202000       // 固件区A
#define OTA_FIRMWARE_A_SIZE     0x00200000       // 2MB
#define OTA_FIRMWARE_B_ADDR     0x00402000       // 固件区B
#define OTA_FIRMWARE_B_SIZE     0x00200000       // 2MB
#define OTA_BOOTLOADER_ADDR     0x00000000       // Bootloader
#define OTA_BOOTLOADER_SIZE     0x00202000

/*
 * 辅助函数声明
 ****************************************************************************************
 */
// 读取硬件版本
uint8_t board_read_hw_version(void);

// 电池电压读取 (mV)
uint16_t board_read_battery_voltage(void);

// 板级初始化
void board_init(void);

#endif /* __BOARD_CONFIG_H__ */
