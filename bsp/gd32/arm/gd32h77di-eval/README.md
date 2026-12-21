# GD32H77DI-EVAL 开发板 BSP 说明

## 简介

GD32H77DI-EVAL评估板使用GD32H77DIWK7作为主控制器。评估板使用GD-Link Mini USB接口或者DC-005连接器提供5V电源。提供包括扩展引脚在内的及Reset，Boot，Wakeup KEY，Tamper KEY，User KEY，LED，ADC，DAC，CAN，DCI，ENET，EDIM，EDOUT，HPDF，SAI，I2S，I2C，OSPI，SPI，MIPI_DSI，SDIO，SDRAM，USB，USART转USB接口等外设资源。

该评估板是兆易创新推出的一款GD32H7系列的评估板，最高主频高达600MHz，该开发板具有丰富的板载资源，可以充分发挥GD32H77DIWK7的芯片性能。

该开发板常用 **板载资源** 如下：

- GD32H77DIWK7，主频 600MHz，CPU 内核：ARM Cortex-M7，2048KB CNVM + 7680KB ECNVM，512KB SRAM + 640KB TCM SRAM
- 常用外设

  - 用户LED ：2个，LED1 (PG0），LED2（PG1）
  - 电源指示灯：一个红色LED
  - 按键：4个，Wakeup Key（PA0），Tamper Key（PC13），User Key（PA3），Reset(NRST)
- 调试接口：GD-LINK , JTAG


## 外设支持

本 BSP 目前对外设的支持情况如下：

| **片上外设** | **支持情况** | **备注**                           |
|:-------- |:--------:|:-------------------------------- |
| GPIO     | 支持       | PA0, PA1... ---> PIN: 0, 1...    |
| UART     | 支持       | UART0 - UART7                    |
| LED      | 支持       | LED1(PG0), LED2(PG1)             |
| KEY      | 支持       | Wakeup(PA0), Tamper(PC13), User(PA3) |
| I2C      | 支持       | I2C0 - I2C3                      |
| SPI      | 支持       | SPI0 - SPI5                      |
| OSPI     | 支持       | OSPI0, OSPI1                     |
| ETH      | 支持       | ENET0, ENET1                     |
| HWTIMER  | 支持       | TIMER0 - TIMER2                  |
| ADC      | 支持       | ADC0 - ADC2                      |
| PWM      | 支持       | PWM0, PWM2, PWM7, PWM14, PWM15, PWM16 |

PWM 各通道对应引脚如下（menuconfig 中的通道编号从 1 开始）：

| **设备** | **通道** | **引脚**                        |
|:-------- |:-------- |:-------------------------------- |
| pwm0     | 1 - 4    | PA8, PA9, PA10, PC7              |
| pwm2     | 1 - 4    | PB4, PB5, PB0, PB1               |
| pwm7     | 1 - 4    | PC6, PC7, PC8, PC9               |
| pwm14    | 1 - 2    | PE9, PE10                        |
| pwm15    | 1        | PB8                              |
| pwm16    | 1        | PB9                              |

## 使用说明

使用说明分为如下两个章节：

- 快速上手

  本章节是为刚接触 RT-Thread 的新手准备的使用说明，遵循简单的步骤即可将 RT-Thread 操作系统运行在该开发板上，看到实验效果 。

- 进阶使用

  本章节是为需要在 RT-Thread 操作系统上使用更多开发板资源的开发者准备的。通过使用 ENV 工具对 BSP 进行配置，可以开启更多板载资源，实现更多高级功能。

### 快速上手

本 BSP 为开发者提供 MDK5工程，支持 GCC 开发环境，也可使用RT-Thread Studio开发。下面以 MDK5 开发环境为例，介绍如何将系统运行起来。

#### 硬件连接

使用数据线连接开发板 GD-LINK USB 口到 PC，使用另一数据线连接开发板 USART(0) USB 口到 PC，并给开发板供电。

#### 编译下载

双击 project.uvprojx 文件，打开 MDK5 工程，编译并下载程序到开发板。

> 工程默认配置使用 GD-Link 仿真器下载程序，在通过 GD-Link 连接开发板的基础上，点击下载按钮即可下载程序到开发板

#### 运行结果

下载程序成功之后，系统会自动运行，LED2 闪烁，并运行 applications/main.c 中默认打开的外设测试：

- I2C：读写板载 EEPROM（AT24C02，I2C1）
- SPI：读取板载 SPI Flash ID，并分别以轮询和 DMA 方式读写（SPI3）
- UART：uart1 中断收发回显（默认未开启 UART1，会提示找不到设备），uart3 DMA 收发回显
- GPIO：Wakeup、Tamper、User 三个按键中断
- ADC：每秒读取一次 adc2 通道 5（PF3）并打印转换值
- HWTIMER：timer1 每 5 秒触发一次超时回调并打印
- PWM：pwm0 通道 4（PC7）输出呼吸波形，用杜邦线将 PC7 连接到 LED1（PG0）即可看到呼吸灯效果

> 测试项由 main.c 开头的 `GD32_xxx_TEST` 宏控制，不需要的可以注释掉。

连接开发板对应串口到 PC , 在终端工具里打开相应的串口（115200-8-1-N），复位设备后，可以看到 RT-Thread 的输出信息:

```bash
 \ | /
- RT -     Thread Operating System
 / | \     5.3.0 build Dec  8 2026 10:56:29
 2006 - 2024 Copyright by RT-Thread team
msh />
```

### 进阶使用

此 BSP 默认开启了 GPIO、串口0、串口3、SPI3、I2C1、ADC2、HWTIMER1 和 PWM0 通道4 的功能，如果需使用高级功能，需要利用 ENV 工具对BSP 进行配置，步骤如下：

1. 在 bsp 下打开 env 工具。

2. 输入`menuconfig`命令配置工程，配置好之后保存退出。

3. 输入`pkgs --update`命令更新软件包。

4. 输入`scons --target=mdk4/mdk5/iar` 命令重新生成工程。

## 注意事项

- 本 BSP 使用 `gd32-arm-cmsis` 和 `gd32-arm-series` 软件包中的 `GD32H77x_78x` 固件库，系列宏为 `SOC_SERIES_GD32H77x_H78X`。首次编译前需在 bsp 目录下执行 `pkgs --update` 获取软件包。

- 部分 PWM 通道与其他外设共用引脚，menuconfig 中已通过依赖关系互斥：pwm0 通道4（PC7）与 pwm7 通道2、ENET1、UART5、eMMC 冲突，pwm2 通道1/2（PB4/PB5）与 SPI2 冲突，pwm7 通道1/2（PC6/PC7）与 ENET1、UART5、eMMC 冲突，pwm7 通道3/4（PC8/PC9）与 eMMC、SD 卡冲突（通道4 还与 I2C2 冲突），pwm15/pwm16（PB8/PB9）与 eMMC 冲突。
- ADC 通道 0/1 对应专用模拟引脚（Pxy_C），以及 ADC1 通道 16/17、ADC2 通道 17~19 内部通道，暂不支持。
