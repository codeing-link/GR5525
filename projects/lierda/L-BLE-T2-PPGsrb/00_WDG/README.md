# 00_WDG - 外部看门狗与 RGB 指示灯测试

## 工程功能

本工程验证 L-BLE-T2-PPGsrb 的外部看门狗 **SGM706B**，并提供板级 RGB 指示灯与旧硬件兼容灯的默认测试程序。

- GPIO14 定时翻转，向 SGM706B 的 WDI 引脚喂狗。
- RGB 三合一共阳 LED 按红 → 绿 → 蓝循环，每种颜色保持 1 秒。
- 使用旧硬件时，可同时驱动 MSIO4/MSIO5 上的两个临时 LED；该功能由宏控制，默认开启。
- 主循环不再轮询喂狗：喂狗和 RGB 的 1 秒节拍均由通用定时器 0 中断产生；主循环只处理 RGB 更新并通过 `__WFI()` 等待中断。

## 硬件连接

### 外部看门狗 SGM706B

| SGM706B 引脚 | 网络 | MCU 引脚 | 用途 |
|---|---|---|---|
| WDI（6） | WDI | GPIO14（芯片脚 19） | 看门狗喂狗输入 |
| nRESET（7） | CHIP_EN | CHIP_EN（芯片脚 21） | 看门狗超时后复位 MCU |
| nPFO（5） | nPFO | AON_GPIO5（芯片脚 41） | 电源故障状态输入，当前工程未初始化或处理 |

SGM706B 的 WDI 无电平翻转时，典型约 **1.6 秒**后拉低 nRESET。工程中以 250 ms 周期翻转 WDI，留有充足余量。

### RGB LED

RGB 灯为共阳极，公共端接 VLED，因此 MCU 输出低电平时点亮。

| 颜色 | MCU 引脚 | IO 类型 | 有效电平 |
|---|---|---|---|
| 红 | MSIO1（芯片脚 33） | `APP_IO_TYPE_MSIO` | 低电平 |
| 绿 | MSIO0（芯片脚 34） | `APP_IO_TYPE_MSIO` | 低电平 |
| 蓝 | MSIO2（芯片脚 32） | `APP_IO_TYPE_MSIO` | 低电平 |

以上管脚定义位于 [`../board_config.h`](../board_config.h)。完整硬件说明见 `../SmartBand/hw/pin_definitions.md`。

## 软件时序

```text
定时器 0：每 250 ms 进入一次中断
    ├─ 翻转 GPIO14/WDI，喂 SGM706B
    └─ 累计 4 次中断后，置位 RGB 更新标志

主循环：
    ├─ 收到 RGB 更新标志：切换红 → 绿 → 蓝，并切换旧板 LED 状态
    └─ __WFI()：等待下一次中断
```

## 旧硬件 LED 兼容开关

默认使用临时旧硬件上的 MSIO4/MSIO5 两个 LED；它们每秒同步切换亮灭状态。

```c
#ifndef WDG_ENABLE_LEGACY_LEDS
#define WDG_ENABLE_LEGACY_LEDS  1
#endif
```

新板硬件到位后，将 `main.c` 中的值改为 `0`：

```c
#define WDG_ENABLE_LEGACY_LEDS  0
```

也可以在构建时追加 `-DWDG_ENABLE_LEGACY_LEDS=0` 覆盖默认值。

## 编译

在 SDK 根目录执行：

```sh
make -C projects/lierda/L-BLE-T2-PPGsrb/00_WDG/GCC clean
make -C projects/lierda/L-BLE-T2-PPGsrb/00_WDG/GCC
```

工程已在 Makefile 中加入 `drivers/src/app_tim.c`，用于通用定时器中断。

## 验证项

- 使用示波器确认 GPIO14/WDI 每 250 ms 翻转一次。
- 确认 RGB 按红、绿、蓝每秒循环；旧灯功能开启时，MSIO4/MSIO5 每秒同步闪烁。
- 暂停或停止定时器中断后，确认约 1.6 秒后 SGM706B 使 MCU 复位。

> 注意：定时器中断喂狗能够发现“定时器中断无法执行”的故障。若仅主循环卡死、而定时器中断仍可正常运行，WDI 仍会被翻转，因此外部看门狗不会触发复位。
