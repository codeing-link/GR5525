# GR5525 SDK 编译和烧录完整指南

## 📋 目录

- [环境要求](#环境要求)
- [快速开始](#快速开始)
- [详细步骤](#详细步骤)
- [测试示例](#测试示例)
- [常见问题](#常见问题)
- [文件说明](#文件说明)

---

## 环境要求

### 硬件要求
- ✅ GR5525开发板
- ✅ J-Link调试器（已测试：J-Link OB-STM32F072-CortexM）
- ✅ USB连接线
- ✅ macOS开发环境

### 软件要求
- ✅ ARM GCC工具链
- ✅ J-Link软件（V9.78或更高版本）
- ✅ Python 3（系统自带）

### 检查工具安装

```bash
# 检查GCC工具链
arm-none-eabi-gcc --version

# 检查J-Link
JLinkExe -version

# 检查Python
python3 --version
```

如果GCC未安装：
```bash
brew install --cask gcc-arm-embedded
```

---

## 快速开始

### 1. 连接硬件

连接J-Link到GR5525开发板的SWD接口：
```
J-Link    →    GR5525板
------         -------
SWDIO     →    SWDIO
SWCLK     →    SWCLK  
GND       →    GND
VTref     →    3.3V (仅检测)
```

连接USB线为板子供电，并连接J-Link到电脑。

### 2. 编译示例项目

```bash
# 编译LED闪烁示例
./build_gr5525.sh projects/peripheral/gpio/app_gpio
```

**预期输出**：
```
>>> Using: arm-none-eabi-gcc (Arm GNU Toolchain 15.3.Rel1)
>>> Building app_gpio for GR5525...
   text    data     bss     dec     hex filename
  52396       0    5224   57620    e114 out/lst/app_gpio.elf

>>> Build succeeded.
    HEX : .../app_gpio/GCC/out/app_gpio.hex  (147KB)
    BIN : .../app_gpio/GCC/out/app_gpio.bin  (52KB)
```

### 3. 烧录到板子

```bash
# 烧录固件
./flash_gr5525.sh projects/peripheral/gpio/app_gpio/GCC/out/app_gpio.hex
```

**预期输出**：
```
>>> Flashing GR5525
    Firmware : app_gpio.hex (52396 bytes @ 0x00202000)
    Erase    : 0x00202000 .. 0x0020FFFF (4KB aligned)
    Device   : GR5525_Jflash via SWD @ 1000kHz

...
Erasing flash     [100%] Done.
Programming flash [100%] Done.
Verify successful.

>>> Flash & Verify OK.
```

### 4. 验证运行

如果是LED闪烁示例，你应该能看到：
- ✅ MSIO4和MSIO5上的LED以1秒间隔同步闪烁
- ✅ 串口输出LED状态信息（115200波特率）

---

## 详细步骤

### 步骤1：克隆或下载SDK

```bash
# 进入SDK目录
cd /path/to/GR5525.SDK
```

### 步骤2：了解项目结构

```
GR5525.SDK/
├── build_gr5525.sh          # 编译脚本
├── flash_gr5525.sh          # 烧录脚本
├── diagnose_jlink.sh        # J-Link诊断工具
├── projects/                # 示例项目
│   └── peripheral/
│       └── gpio/
│           └── app_gpio/    # GPIO/LED示例
│               ├── Src/
│               │   └── main.c
│               └── GCC/
│                   ├── Makefile
│                   └── out/  # 编译输出
├── platform/                # SDK平台文件
└── build/gcc/               # Flash loader文件
```

### 步骤3：编译项目

**基本用法**：
```bash
./build_gr5525.sh <项目路径>
```

**示例**：
```bash
# 编译GPIO示例
./build_gr5525.sh projects/peripheral/gpio/app_gpio

# 编译其他示例（根据SDK中的项目）
./build_gr5525.sh projects/ble/ble_basic/app_ble_basic
```

**编译输出位置**：
```
projects/<项目>/GCC/out/
├── <项目名>.hex   # Intel HEX格式（推荐烧录）
├── <项目名>.bin   # 二进制格式
└── lst/
    ├── <项目名>.elf
    └── <项目名>.map
```

### 步骤4：烧录固件

**使用HEX文件（推荐）**：
```bash
./flash_gr5525.sh projects/peripheral/gpio/app_gpio/GCC/out/app_gpio.hex
```

**使用BIN文件**：
```bash
./flash_gr5525.sh projects/peripheral/gpio/app_gpio/GCC/out/app_gpio.bin 0x01002000
```

**调整SWD速度（如果连接不稳定）**：
```bash
# 降低到100kHz
JLINK_SPEED=100 ./flash_gr5525.sh <固件路径>

# 降低到50kHz
JLINK_SPEED=50 ./flash_gr5525.sh <固件路径>
```

### 步骤5：串口监控（可选）

连接UART0查看程序输出：
```bash
# 串口参数
波特率: 115200
数据位: 8
停止位: 1
校验位: 无
流控: 无

# 使用screen
screen /dev/tty.usbserial-* 115200

# 使用minicom
minicom -D /dev/tty.usbserial-* -b 115200
```

---

## 测试示例

### LED闪烁示例（已验证）

这是一个修改后的app_gpio示例，演示MSIO4和MSIO5的LED闪烁。

**硬件连接**：
- LED1连接到MSIO4
- LED2连接到MSIO5

**编译和烧录**：
```bash
./build_gr5525.sh projects/peripheral/gpio/app_gpio && \
./flash_gr5525.sh projects/peripheral/gpio/app_gpio/GCC/out/app_gpio.hex
```

**预期现象**：
1. 两个LED同时点亮
2. 延时1秒
3. 两个LED同时熄灭
4. 延时1秒
5. 循环执行

**串口输出**：
```
************************************************************
*                LED Blink Example                         *
*           LED1  ----->   MSIO4                           *
*           LED2  ----->   MSIO5                           *
*  Both LEDs will blink with 1 second interval.            *
************************************************************

LED1 (MSIO4) init success.
LED2 (MSIO5) init success.
Starting LED blink...
LEDs ON
LEDs OFF
LEDs ON
LEDs OFF
...
```

### 修改闪烁速度

编辑`projects/peripheral/gpio/app_gpio/Src/main.c`：

```c
// 在main()函数的while(1)循环中修改delay_ms()参数

// 500ms闪烁（快速闪烁）
delay_ms(500);

// 2000ms闪烁（慢速闪烁）
delay_ms(2000);
```

然后重新编译和烧录。

---

## 文件说明

### 核心脚本

#### build_gr5525.sh
GR5525编译脚本，使用GCC Makefile编译系统。

**用法**：
```bash
./build_gr5525.sh <项目目录>
```

**功能**：
- ✅ 检查GCC工具链
- ✅ 清理旧的编译输出
- ✅ 并行编译（使用所有CPU核心）
- ✅ 显示固件大小和输出路径

**关键特性**：
- 支持相对路径和绝对路径
- 自动检测项目名称
- 彩色输出便于查看状态

#### flash_gr5525.sh
GR5525烧录脚本，使用J-Link烧录固件。

**用法**：
```bash
# HEX文件
./flash_gr5525.sh <路径>.hex

# BIN文件（需指定地址）
./flash_gr5525.sh <路径>.bin 0x01002000
```

**功能**：
- ✅ 自动配置J-Link设备定义
- ✅ 解析HEX/BIN文件地址
- ✅ 擦除Flash（4KB对齐）
- ✅ 编程Flash
- ✅ 校验烧录结果
- ✅ 复位并运行

**环境变量**：
```bash
# 自定义SWD速度
JLINK_SPEED=100 ./flash_gr5525.sh <固件>

# 自定义Flash loader
GR5525_FLM=/path/to/loader.FLM ./flash_gr5525.sh <固件>
```

**关键配置**：
- Flash基地址: 0x00000000
- WorkRAM地址: 0x20004000（GR5525实际RAM）
- 默认SWD速度: 1000kHz

### 配置文件

#### build/gcc/GR5xxx_16MB_Flash_Jflash.FLM
J-Link Flash loader文件，用于编程GR5525的QSPI Flash。

**位置**：由flash_gr5525.sh自动配置到：
```
~/Library/Application Support/SEGGER/JLinkDevices/GR5525/
```

#### projects/peripheral/gpio/app_gpio/GCC/gcc_linker.lds
链接脚本，定义GR5525的内存映射。

**内存配置**：
```
FLASH: 0x00202000, 长度: ~8MB
RAM:   0x20004000, 长度: 240KB
```

---

## 一键编译和烧录

创建快捷脚本（可选）：

```bash
# 创建 build_and_flash.sh
cat > build_and_flash.sh <<'EOF'
#!/bin/bash
PROJECT="${1:-projects/peripheral/gpio/app_gpio}"
./build_gr5525.sh "$PROJECT" && \
./flash_gr5525.sh "$PROJECT/GCC/out/$(basename "$PROJECT").hex"
EOF

chmod +x build_and_flash.sh

# 使用
./build_and_flash.sh projects/peripheral/gpio/app_gpio
```

---

## 技术细节

### GR5525内存映射

```
0x00000000 - 0x001FFFFF: Bootloader区域 (2MB)
0x00200000 - 0x00201FFF: 保留 (8KB)
0x00202000 - 0x009FFFFF: 应用程序Flash (~8MB)
0x20000000 - 0x20003FFF: 系统RAM (16KB)
0x20004000 - 0x2003FFFF: 应用程序RAM (240KB)
```

### 编译选项

默认Makefile配置：
```makefile
-mcpu=cortex-m4
-mthumb
-mfloat-abi=softfp
-mfpu=fpv4-sp-d16
-O2
```

### Flash编程流程

1. **连接J-Link和目标**
2. **复位并暂停CPU**
3. **擦除Flash扇区**（4KB对齐）
4. **写入固件数据**
5. **校验写入内容**
6. **复位并运行**

---

## 进阶使用

### 修改编译优化级别

编辑`projects/<项目>/GCC/Makefile`：
```makefile
# 查找并修改优化选项
OPT = -O2    # 改为 -O0 (无优化) 或 -Os (大小优化)
```

### 添加自定义编译选项

```bash
# 在Makefile中添加
CFLAGS += -DDEBUG_MODE=1
CFLAGS += -DUSE_FULL_ASSERT
```

### 查看符号表

```bash
arm-none-eabi-nm projects/peripheral/gpio/app_gpio/GCC/out/lst/app_gpio.elf
```

### 查看反汇编

```bash
arm-none-eabi-objdump -d projects/peripheral/gpio/app_gpio/GCC/out/lst/app_gpio.elf > disasm.txt
```

---

## 获取帮助

### 文档和资源

- **SDK文档**: 查看`README.md`
- **芯片数据手册**: [GR5525系列](https://www.goodix.com)
- **J-Link文档**: [SEGGER Wiki](https://wiki.segger.com)

### 技术支持

如果遇到问题：

1. **查看串口输出** - 大多数问题可以从日志判断
2. **运行诊断工具** - `./diagnose_jlink.sh`
3. **检查硬件连接** - SWD线、供电、LED连接
4. **查看示例代码** - `projects/`目录下有多个参考

---

## 总结

✅ **编译**：`./build_gr5525.sh <项目路径>`  
✅ **烧录**：`./flash_gr5525.sh <固件.hex>`  
✅ **一键**：编译成功后脚本会提示烧录命令

**示例工作流**：
```bash
# 1. 编译
./build_gr5525.sh projects/peripheral/gpio/app_gpio

# 2. 烧录
./flash_gr5525.sh projects/peripheral/gpio/app_gpio/GCC/out/app_gpio.hex

# 3. 观察LED闪烁或连接串口查看输出
```

现在你已经掌握了GR5525 SDK的完整开发流程！🎉
