# DM_MC02 H7 Zephyr 板级支持模板

> 达妙H7开发板 (DM_MC02) 的 Zephyr RTOS 板级支持包 (BSP)

本项目为达妙 DM_MC02 H7 开发板提供完整的 Zephyr RTOS 板级定义，可直接编译、烧录、运行。适用于希望在该开发板上使用 Zephyr 进行嵌入式开发的用户。

## 什么是 Zephyr RTOS

[Zephyr](https://www.zephyrproject.org/) 是 Linux 基金会托管的开源实时操作系统，专为资源受限的嵌入式设备设计。

**核心特性：**

- **多架构支持** — ARM Cortex-M/A/R、RISC-V、Xtensa、x86 等
- **丰富的驱动和协议栈** — GPIO、SPI、I2C、UART、USB、BLE、Wi-Fi、TCP/IP、CAN 等开箱即用
- **设备树 (Device Tree)** — 用声明式的方式描述硬件，驱动代码与硬件描述分离，移植方便
- **Kconfig 配置系统** — 通过 `prj.conf` 灵活开关功能模块，按需裁剪
- **原生多线程** — 抢占式/协作式调度、信号量、互斥锁、消息队列等 RTOS 原语
- **构建系统** — 基于 CMake + west (Zephyr 的元工具)，统一管理编译、烧录、调试

**与传统 STM32 HAL/FreeRTOS 开发的区别：**

| | STM32 HAL + FreeRTOS | Zephyr RTOS |
|---|---|---|
| 硬件描述 | CubeMX 生成代码 | 设备树 (.dts) 声明式描述 |
| 驱动 | ST HAL 库，厂商绑定 | Zephyr 统一驱动 API，跨厂商 |
| 配置方式 | CubeMX GUI + 手动改代码 | Kconfig 文本配置 |
| 移植性 | 换芯片要重新生成工程 | 换芯片只需换设备树和板级配置 |
| 生态 | ST 生态 | 跨厂商统一生态，社区活跃 |

## 硬件信息

**DM_MC02 H7 开发板（达妙H7开发板）**

| 项目 | 配置 |
|------|------|
| MCU | STM32H723VGT6 (ARM Cortex-M7 @ 550MHz, 1MB Flash, LQFP100) |
| HSE 晶振 | 24 MHz |
| 调试接口 | SWD (SWDIO=PA13, SWCLK=PA14) |
| USB | USB OTG HS Full-Speed (DM=PA11, DP=PA12), CDC 虚拟串口 |
| IMU | BMI088 六轴 (加速度计+陀螺仪), SPI2 总线 |
| SPI2 | SCK=PB13, MISO=PC2, MOSI=PC1 |
| IMU 片选 | ACC_CS=PC0, GYRO_CS=PC3 |
| IMU 中断 | ACC_INT=PE10 (EXTI10), GYRO_INT=PE12 (EXTI12) |
| PWM 输出 | TIM3_CH4 → PB1 |
| 5V 电源控制 | PC15 |
| ADC | ADC3 内部温度传感器 |

**时钟配置：**

```
HSE 24MHz → PLL (M=3, N=68, P=1) → SYSCLK 550MHz
                                   → HCLK 275MHz (AHB, /2)
                                   → APB1/2/3/4 137.5MHz (/2)
USB 时钟 → HSI48 48MHz
```

## 工程目录结构

```
ctrboard-h7-zephyr-template/
├── CMakeLists.txt              # CMake 构建入口
├── prj.conf                    # Kconfig 应用配置 (USB CDC, 日志等)
├── README.md
├── src/
│   └── main.c                  # 应用代码 (USB CDC hello world)
└── boards/
    └── ctrboard_h7/            # 自定义板级定义
        ├── board.yml           # 板子元信息 (名称、SoC)
        ├── board.cmake         # 烧录/调试器配置 (OpenOCD + CMSIS-DAP)
        ├── Kconfig.ctrboard_h7 # 板级 Kconfig 入口
        ├── Kconfig.defconfig   # 板级默认 Kconfig
        ├── ctrboard_h7_defconfig  # 板级默认配置 (MPU, GPIO, USB等)
        └── ctrboard_h7.dts     # 设备树 (完整硬件描述)
```

**各文件作用：**

- **`ctrboard_h7.dts`** — 最核心的文件，用设备树语言描述板子的硬件连接：时钟树、引脚复用、外设使能
- **`ctrboard_h7_defconfig`** — 板子默认开启的内核功能（MPU、GPIO、USB 等）
- **`board.cmake`** — 定义用什么工具烧录（当前配置为 OpenOCD + CMSIS-DAP）
- **`prj.conf`** — 应用层配置，可以覆盖或追加 defconfig 中的选项
- **`CMakeLists.txt`** — 标准 Zephyr 应用入口，指定源文件

## 环境搭建

### 1. 安装 Zephyr SDK

```bash
# 下载 Zephyr SDK 1.0.1+
wget https://github.com/zephyrproject-rtos/sdk-ng/releases/download/v1.0.1/zephyr-sdk-1.0.1_linux-x86_64.tar.xz
tar xf zephyr-sdk-1.0.1_linux-x86_64.tar.xz -C ~/
cd ~/zephyr-sdk-1.0.1 && ./setup.sh
```

### 2. 获取 Zephyr 源码

```bash
python3 -m venv ~/zephyrproject/.venv
source ~/zephyrproject/.venv/bin/activate
pip install west
west init ~/zephyrproject
cd ~/zephyrproject && west update
pip install -r zephyr/scripts/requirements.txt
```

### 3. 配置环境变量

在 `~/.bashrc` 中添加：

```bash
export ZEPHYR_BASE=~/zephyrproject/zephyr
export ZEPHYR_SDK_INSTALL_DIR=~/zephyr-sdk-1.0.1
source ~/zephyrproject/.venv/bin/activate
```

### 4. 安装 OpenOCD (烧录用)

```bash
sudo apt install -y openocd
```

## 编译

```bash
cd ~/zephyrproject
west build -b ctrboard_h7 <本工程路径> -- -DBOARD_ROOT=<本工程路径>
```

例如：

```bash
west build -b ctrboard_h7 ~/ctrboard-h7-zephyr-template -- -DBOARD_ROOT=~/ctrboard-h7-zephyr-template
```

重新编译（不清除）：

```bash
west build
```

清除后重新编译：

```bash
west build --pristine
```

## 烧录

使用 DAPLink/CMSIS-DAP 调试器，通过 SWD 接口连接板子：

| 调试器 | 开发板 |
|--------|--------|
| SWDIO | PA13 |
| SWCLK | PA14 |
| GND | GND |
| 3.3V | VTref |

```bash
west flash
```

## 调试 (GDB)

```bash
west debug
```

OpenOCD 会启动 GDB Server，自动连接并停在 main 入口，支持断点、单步、查看变量。

## USB 串口输出

烧录后将 USB 线接到板子的 USB 口（PA11/PA12），电脑会出现虚拟串口设备：

```bash
# Linux
picocom /dev/ttyACM0 -b 115200

# 或者
minicom -D /dev/ttyACM0 -b 115200
```

预期输出：

```
Hello from CtrBoard H7!
SYSCLK: 550 MHz, HSE: 24 MHz
alive: 0
alive: 1
alive: 2
...
```

## 在此模板基础上开发

### 添加新外设

编辑 `ctrboard_h7.dts` 启用外设节点，编辑 `prj.conf` 开启对应驱动，然后在 `src/main.c` 中调用 Zephyr API。

### 使用设备树 Overlay

如果不想改动板级文件，可以在工程根目录创建 `app.overlay` 覆盖设备树节点：

```dts
/* app.overlay */
&spi2 {
    status = "okay";
};
```

### 常用 Zephyr API 参考

- [GPIO](https://docs.zephyrproject.org/latest/hardware/peripherals/gpio.html)
- [SPI](https://docs.zephyrproject.org/latest/hardware/peripherals/spi.html)
- [USB Device](https://docs.zephyrproject.org/latest/connectivity/usb/device/usb_device.html)
- [Sensor](https://docs.zephyrproject.org/latest/hardware/peripherals/sensor.html)
- [Kernel Services](https://docs.zephyrproject.org/latest/kernel/services/index.html) (线程、信号量、定时器等)

## 依赖版本

| 组件 | 版本 |
|------|------|
| Zephyr RTOS | 4.4+ |
| Zephyr SDK | 1.0.1+ |
| Python | 3.12+ |
| west | 1.5+ |
| OpenOCD | 0.12+ |

## License

Apache-2.0
