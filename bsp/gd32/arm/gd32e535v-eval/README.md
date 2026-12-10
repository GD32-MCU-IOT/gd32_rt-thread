# GD32E535V-EVAL 开发板 BSP 说明

## 简介

GD32E535V-EVAL评估板使用GD32E535VET7作为主控制器。该评估板是兆易创新推出的一款基于ARM Cortex-M33内核的开发板，最高主频为252MHz，具有丰富的板载资源，可以充分发挥GD32E535V系列芯片的性能。

开发板外观如下图所示：

![board](figures/board.png)

该开发板常用 **板载资源** 如下：

- **MCU**: GD32E535VET7，ARM Cortex-M33内核，最高主频252MHz
- **内存**:
  - 片内FLASH：512KB
  - 片内SRAM：192KB（SRAM0 128KB + SRAM1 64KB）
  - 备份SRAM：4KB
- **板载外设**:
  - 用户LED：3个，LED1(PC9)，LED2(PC10)，LED3(PC11)
  - 电源指示灯：一个红色LED
  - 按键：3个，WAKEUP（PA0），TAMPER（PC13），USER（PA2）
- 调试接口：GD-LINK


## 外设支持

本 BSP 目前对外设的支持情况如下：

| **片上外设** | **支持情况** | **备注**                         |
|:-------- |:--------:|:-------------------------------- |
| GPIO     | 支持       | PA0, PA1... ---> PIN: 0, 1...79  |
| UART     | 支持       | UART0 - UART4                    |
| LED      | 支持       | LED1(PC9), LED2(PC10), LED3(PC11) |
| KEY      | 支持       | WAKEUP(PA0), TAMPER(PC13), USER(PA2) |

## 使用说明

使用说明分为如下两个章节：

- 快速上手

  本章节是为刚接触 RT-Thread 的新手准备的使用说明，遵循简单的步骤即可将 RT-Thread 操作系统运行在该开发板上，看到实验效果。

- 进阶使用

  本章节是为需要在 RT-Thread 操作系统上使用更多开发板资源的开发者准备的。通过使用 ENV 工具对 BSP 进行配置，可以开启更多板载资源，实现更多高级功能。

### 快速上手

本 BSP 为开发者提供 MDK5、IAR 工程，并且支持 GCC 开发环境。下面以 MDK5 开发环境为例，介绍如何将系统运行起来。

#### 硬件连接

使用数据线连接开发板 GD-LINK USB 口到 PC，使用另一数据线连接开发板 COM0（USART0，PA9/PA10）USB 口到 PC，并给开发板供电。

#### 编译下载

双击 project.uvprojx 文件，打开 MDK5 工程，编译并下载程序到开发板。

> 工程默认配置使用 GD-Link 仿真器下载程序，在通过 GD-Link 连接开发板的基础上，点击下载按钮即可下载程序到开发板

#### 运行结果

下载程序成功之后，系统会自动运行，LED 闪烁。

连接开发板对应串口到 PC，在终端工具里打开相应的串口（115200-8-1-N），复位设备后，可以看到 RT-Thread 的输出信息:

```bash
 \ | /
- RT -     Thread Operating System
 / | \     5.0.0 build Oct 22 2024
 2006 - 2024 Copyright by rt-thread team
msh />
```

### 进阶使用

此 BSP 默认只开启了 GPIO 和 串口0的功能，如果需使用高级功能，需要利用 ENV 工具对BSP 进行配置，步骤如下：

1. 在 bsp 下打开 env 工具。

2. 输入`menuconfig`命令配置工程，配置好之后保存退出。

3. 输入`pkgs --update`命令更新软件包。

4. 输入`scons --target=mdk4/mdk5/iar` 命令重新生成工程。

## 注意事项

- 开发板 JP4（MCU VDD）、JP5（GD-Link 供电）需短接，否则 MCU 不上电。
- BOOT0 与 PB11 复用，正常运行时 BOOT0 跳帽需接地。
- GD32E53x 固件库暂未进入在线软件包，已内置在 `packages/` 目录中。
