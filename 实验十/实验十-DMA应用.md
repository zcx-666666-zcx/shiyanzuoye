# 实验（十）：DMA 应用 — 实验报告（Markdown 备份）

> 正式提交请使用 **`542407130525-张成浩-实验十.docx`**（由模板生成）。  
> 学号、姓名、班级、日期可在 `generate_report.py` 中修改后重新运行：`python generate_report.py`

---

## 封面信息

| 项目 | 内容 |
|------|------|
| 实验题目 | 实验（十）DMA 应用 |
| 学号 | 542407130525 |
| 姓名 | 张成浩 |
| 指导教师 | 李朝科 |
| 日期 | 2026年05月26日 |

---

## 1、实验目的

1. 理解 DMA（Direct Memory Access，直接存储器访问）的基本原理及其在嵌入式系统中的作用。
2. 掌握 STM32F1 使用 DMA 实现存储器到外设（USART1）的数据传输方法。
3. 学会通过查询 DMA 标志位与 CNDTR 寄存器，在 OLED 上实时显示传输进度。

---

## 2、实验内容及要求

本实验在 STM32F103ZE 核心板上，利用 **DMA1 通道 4** 将内存缓冲区 `SendBuff` 中的 **8200 字节**数据经 **USART1** 发送，并在 **OLED** 上显示传输进度。

| 项目 | 说明 |
|------|------|
| 硬件 | DS0（PB5）、KEY0（PE4）、OLED（I2C：PD6/PD7）、USART1 115200 |
| 待机界面 | DMA Test / UART Transmit / KEY0:Start |
| 按键 KEY0 | 启动 DMA 发送，OLED 显示进度 % |
| 完成 | Send Complete!，进度 100% |
| 串口 | 接收 “DMA DATA:” 及缓冲区文本 |

---

## 3、实验步骤

### 3.1 工程与下载

- 工程路径：`实验十/DMA Test/DMA Test/USER/DMA.uvprojx`
- Rebuild → 下载 `DMA.hex`

**【图1】** Keil 编译成功截图

### 3.2 上电现象

OLED 显示待机菜单；DS0 闪烁。

**【图2】** OLED 待机界面

### 3.3 KEY0 启动 DMA

串口助手 115200；按 KEY0；观察 OLED 进度与串口数据。

**【图3】** 发送中进度显示  
**【图4】** 串口接收数据

### 3.4 传输完成

OLED 显示 Send Complete!，进度 100%。

**【图5】** 完成界面

### 3.5 核心代码位置

- `HARDWARE/DMA/dma.c`：`MYDMA_Config`、`MYDMA_Enable`
- `USER/main.c`：缓冲区填充、KEY0 触发、`USART_DMACmd`、`DMA_GetCurrDataCounter`

---

## 4、实验小结

掌握了 STM32 **DMA1 通道 4 + USART1 发送**的配置流程：外设地址 `&USART1->DR`、内存地址 `SendBuff`、方向为**内存→外设**、8 位宽度、内存地址递增。启动前须 `USART_DMACmd` 使能串口 DMA 请求；传输中通过 `DMA_GetCurrDataCounter` 计算进度；结束后查询并清除 **TC4** 标志。

DMA 在不占用 CPU 逐字节搬运的情况下完成批量传输，为后续 ADC+DMA 等实验打下基础。

---

## 附录：DMA 配置要点（指导书摘要）

1. `RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE)`
2. `DMA_Init` 配置 CPAR、CMAR、CNDTR、方向、宽度、模式等
3. `USART_DMACmd(USART1, USART_DMAReq_Tx, ENABLE)`
4. `DMA_Cmd` 使能通道
5. `DMA_GetFlagStatus(DMA1_FLAG_TC4)` / `DMA_GetCurrDataCounter`
