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
| UART     | 支持       | UART0 - UART5；UART4 不支持 DMA |
| LED      | 支持       | LED1(PC9), LED2(PC10), LED3(PC11) |
| KEY      | 支持       | WAKEUP(PA0), TAMPER(PC13), USER(PA2) |
| SPI      | 支持       | SPI0 - SPI3，可配置 DMA |
| I2C      | 支持       | 硬件 I2C0 - I2C2 可配置 DMA；软件 I2C0、I2C1 不使用 DMA |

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

默认配置启用 GPIO、UART0、UART2、硬件 I2C0 和 SPI3。UART0 用于控制台；开机后 LED1 闪烁，按 WAKEUP 或 TAMPER 可查看按键中断输出。开机也会读取板载 AT24C02 的一个字节和 GD25Q16 的 JEDEC ID，不执行擦写。JP15 和 JP16 均应短接 1–2 脚（I²C 位置）。

UART2 采用中断接收和线程回显。断电后先拆掉原来的 PD8 ↔ PD9 回环线，再将 3.3 V USB 转串口适配器的 RX 接 PD8、TX 接 PD9、GND 接板上 GND；不接适配器的 VCC。上电后，在独立串口（115200 / 8N1，关闭本地回显）发送字符，应收到相同内容。UART0 仍可使用 MSH。

需要验证存储写入时，在 UART0 的 MSH 中按需运行：

- `i2c_eeprom_test confirm`：备份 AT24C02 的 `0xF0–0xF7`，写入并逐字节比对，再恢复原数据并读回验证。只在允许临时改写该页时执行。
- `spi_flash_check <扇区基地址>`：只读检查整个 4 KiB 扇区是否全为 `0xFF`。例如 `spi_flash_check 0x1FF000` 检查末扇区，不会擦写。地址使用 `0x` 前缀，范围 `0x000000`–`0x1FF000`，须按 4 KiB 对齐。
- `spi_flash_test <扇区基地址> confirm`：仅在已确认该扇区专供测试时运行。命令拒绝首扇区，并重新校验 JEDEC ID 和目标扇区空白状态；随后在同一扇区内擦除、写入 256 字节、读回比对，最后再次擦除并检查整扇区为 `0xFF`。全 `0xFF` 不代表扇区未被分配。测试期间不要断电，也不要让其他应用访问该 Flash。

写测期间不要断电。如果测试报告恢复失败，先保留串口日志，不要直接重跑。UTest 固件不启动这些应用示例，以免占用测试设备。

如需使用其他外设，可通过 ENV 配置 BSP：

1. 在 bsp 下打开 env 工具。

2. 输入`menuconfig`命令配置工程，配置好之后保存退出。

3. 输入`pkgs --update`命令更新软件包。

4. 输入`scons --target=mdk4/mdk5/iar` 命令重新生成工程。

## 注意事项

- 开发板 JP4（MCU VDD）、JP5（GD-Link 供电）需短接，否则 MCU 不上电。
- BOOT0 与 PB11 复用，正常运行时 BOOT0 跳帽需接地。
- GD32E53x 固件库暂未进入在线软件包，已内置在 `packages/` 目录中。
- UART4 使用 PC12/PD2，与 SDIO CK/CMD 复用；使用 PD2 时 JP21 需置于 2–3 或移除。
- UART5 使用 PA11/PA12，与 USBFS DM/DP 复用；UART3 使用 PA5/PA6，与 SPI0 等功能复用。
- 多个外设的默认 DMA 通道可能冲突；同时启用 DMA 前，请检查 `libraries/gd32_drivers/config/e53x/dma_config.h` 中的通道分配。
