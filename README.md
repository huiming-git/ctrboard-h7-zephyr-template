# CtrBoard-H7 Zephyr Project

基于 Zephyr RTOS 的 STM32H723VGT6 自定义板级支持工程。

## 硬件

| 项目 | 配置 |
|------|------|
| MCU | STM32H723VGT6 (Cortex-M7 @ 550MHz, 1MB Flash) |
| HSE | 24 MHz |
| 调试接口 | SWD (PA13/PA14) |
| USB | USB OTG HS (PA11/PA12), CDC 虚拟串口 |
| IMU | BMI088 (SPI2: SCK=PB13, MISO=PC2, MOSI=PC1) |
| IMU 片选 | ACC_CS=PC0, GYRO_CS=PC3 |
| IMU 中断 | ACC_INT=PE10, GYRO_INT=PE12 |
| PWM | TIM3_CH4 → PB1 |
| 5V 电源控制 | PC15 |

## 目录结构

```
├── CMakeLists.txt
├── prj.conf
├── src/
│   └── main.c
└── boards/
    └── ctrboard_h7/
        ├── board.yml
        ├── board.cmake
        ├── Kconfig.ctrboard_h7
        ├── Kconfig.defconfig
        ├── ctrboard_h7_defconfig
        └── ctrboard_h7.dts
```

## 环境要求

- Zephyr SDK 1.0.1+
- Zephyr RTOS 4.4+
- Python 3.12+ (含 west)

## 编译

```bash
cd ~/zephyrproject
west build -b ctrboard_h7 <本工程路径> -- -DBOARD_ROOT=<本工程路径>
```

## 烧录 (OpenOCD + CMSIS-DAP/DAPLink)

```bash
west flash
```

## 调试

```bash
west debug
```

## USB 串口输出

烧录后 USB 连接电脑，打开虚拟串口：

```bash
picocom /dev/ttyACM0 -b 115200
```
