# -*- coding: utf-8 -*-
"""根据模板生成实验十实验报告 docx"""
from docx import Document
from docx.shared import Pt
from docx.oxml.ns import qn

TEMPLATE = r"物联网控制系统设计实验报告模版1.docx"
OUTPUT = r"542407130525-张成浩-实验十.docx"

PURPOSE = """1. 理解 DMA（Direct Memory Access，直接存储器访问）的基本原理及其在嵌入式系统中的作用。
2. 掌握 STM32F1 使用 DMA 实现存储器到外设（USART1）的数据传输方法。
3. 学会通过查询 DMA 标志位与 CNDTR 寄存器，在 OLED 上实时显示传输进度。"""

CONTENT = """本实验在 STM32F103ZE 核心板上，利用 DMA1 通道 4 将内存缓冲区 SendBuff 中的 8200 字节数据经 USART1 发送出去，并在 OLED 上显示传输进度。主要要求如下：

（1）硬件资源：DS0（PB5）、KEY0（PE4）、OLED（I2C：SCL=PD6，SDA=PD7）、USART1（115200，PA9/PA10）。
（2）软件功能：上电后 OLED 显示 “DMA Test”“UART Transmit”“KEY0:Start”；按下 KEY0 启动 DMA 发送；发送过程中 OLED 实时显示百分比进度；发送完成后显示 “Send Complete!”；DS0 以约 0.2 s 周期闪烁表示程序运行。
（3）串口助手以 115200 波特率接收 DMA 发送的字符串及换行内容。
（4）按实验指导书完成 Keil 工程编译、下载与现象观察，并对实验过程截图、撰写小结。"""

STEPS = """一、实验准备
1. 打开本目录下 Keil 工程：DMA Test\\DMA Test\\USER\\DMA.uvprojx。
2. 确认工程已包含 dma.c、dma.h、main.c 及 stm32f10x_dma 库文件。
3. 用 USB 连接开发板串口（PA9/PA10 经 CH340），串口助手波特率设为 115200。

二、硬件连接
按指导书连接 OLED、按键 KEY0、指示灯 DS0；串口与 PC 相连。接线无误后上电。

三、编译与下载
1. 在 Keil 中 Rebuild 工程，确认 0 Error。
2. 将生成的 DMA.hex 下载至 STM32F103ZE 开发板。
【此处插入图1：Keil 编译成功界面，并说明“工程编译通过，无错误警告。”】

四、上电待机界面
复位或上电后观察 OLED：应显示 “DMA Test”“UART Transmit”“KEY0:Start” 及 “Progress:    %”；DS0 持续闪烁。
【此处插入图2：OLED 待机界面照片，并说明“系统初始化完成，等待按键启动 DMA。”】

五、启动 DMA 传输
1. 打开串口调试助手（XCOM/SSCOM 等），波特率 115200。
2. 按下 KEY0，OLED 切换为 “DMA Sending...”“Total:8200 Byte”，进度百分比从 0 递增。
3. 串口窗口应陆续收到 “DMA DATA:” 及 SendBuff 中的文本（含回车换行）。
【此处插入图3：DMA 发送过程中 OLED 进度显示，并说明“通过 DMA_GetCurrDataCounter 计算已完成比例。”】
【此处插入图4：串口助手接收数据截图，并说明“USART1 在 DMA1 通道 4 作用下完成 8200 字节发送。”】

六、传输完成
DMA 传输结束后 OLED 显示 “Send Complete!”，进度为 100%。
【此处插入图5：发送完成界面，并说明“TC4 标志置位，DMA 传输完成。”】

七、核心程序说明
（1）MYDMA_Config：配置 DMA1 通道 4，外设地址 &USART1->DR，内存地址 SendBuff，方向为内存到外设，8 位宽度，内存地址递增，正常模式。
（2）MYDMA_Enable：关闭通道后重新装载 CNDTR，再使能通道开始传输。
（3）main 函数：填充 SendBuff；KEY0 按下后调用 USART_DMACmd 与 MYDMA_Enable；循环查询 DMA1_FLAG_TC4 并刷新 OLED 进度。"""

SUMMARY = """通过本次实验，掌握了 STM32 DMA 的基本概念与配置流程。DMA 能在不占用 CPU 逐字节搬运的情况下，在存储器与外设之间完成批量数据传输，显著提高串口等外设的传输效率。

实验中 DMA1 通道 4 专用于 USART1 发送，需正确设置 DMA_CCRx（方向、数据宽度、地址是否递增）、DMA_CPARx、DMA_CMARx 和 DMA_CNDTRx，并在启动前调用 USART_DMACmd 打开串口 DMA 请求。通过 DMA_GetCurrDataCounter 可获知剩余字节数，从而计算传输百分比并在 OLED 上显示，直观反映 DMA 工作状态。

实验过程中需注意：DMA 与外设通道一一对应，同一时刻仅一个外设占用该通道；传输完成后应查询并清除 TC 标志；串口波特率须与程序一致。若进度显示异常，应检查 CNDTR 初值与进度计算公式。本实验为后续 ADC+DMA、多通道 DMA 等应用打下了基础。"""


def set_run_font(run, size=12):
    run.font.name = "宋体"
    run._element.rPr.rFonts.set(qn("w:eastAsia"), "宋体")
    run.font.size = Pt(size)


def fill_paragraph(paragraph, text, size=12):
    paragraph.clear()
    run = paragraph.add_run(text)
    set_run_font(run, size)


def main():
    doc = Document(TEMPLATE)

    doc.paragraphs[4].text = "实验题目：实验（十）DMA 应用"
    doc.paragraphs[7].text = "专业班级：                           "
    doc.paragraphs[8].text = "学号学号：542407130525"
    doc.paragraphs[9].text = "学生姓名：张成浩"
    doc.paragraphs[10].text = "指导教师：     李朝科                "
    doc.paragraphs[11].text = "日    期：2026年05月26日"

    fill_paragraph(doc.paragraphs[18], PURPOSE)
    fill_paragraph(doc.paragraphs[20], CONTENT)
    fill_paragraph(doc.paragraphs[22], STEPS)
    fill_paragraph(doc.paragraphs[25], SUMMARY)

    doc.save(OUTPUT)
    print("已生成:", OUTPUT)


if __name__ == "__main__":
    main()
