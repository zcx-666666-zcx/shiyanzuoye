# shiyanzuoye

STM32F103 物联网控制系统课程实验作业仓库（公开）。

仓库地址：https://github.com/zcx-666666-zcx/shiyanzuoye

## 目录结构

| 目录 | 内容 |
|------|------|
| `实验七/` | SPI 应用（W25Q16 + OLED） |
| `实验八/` | I2C / RTC + OLED |
| `实验九/` | ADC 等实验 |
| `实验十/` | DMA 串口传输 + OLED 进度显示 |

## 实验十快速开始

1. 打开 `实验十/DMA Test/DMA Test/USER/DMA.uvprojx`
2. 编译并下载至 STM32F103ZE
3. 串口 **115200**，按 **KEY0** 启动 DMA 发送
4. 实验报告：`实验十/542407130525-张成浩-实验十.docx`

## 环境

- Keil MDK-ARM
- STM32F103ZE 核心板
- 串口助手 115200（DMA 发送字符串为 ASCII，避免乱码）
