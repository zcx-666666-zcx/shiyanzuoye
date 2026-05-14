# 实验（八）：I2C 应用（软件 I2C + OLED + RTC）

> 整理自《实验（八）：I2C应用.docx》，面向 Keil + STM32F103 标准库编程速查。

---

## 1. 实验目的与任务

### 1.1 实验目的

1. 掌握 STM32F103 **I2C 通信原理**（本实验为 **软件模拟 I2C**），以及 OLED 初始化与显示。  
2. 理解 **RTC** 工作机制：初始化、设时、读时。  
3. 能排查 RTC / OLED 常见问题（编译、时间不更新、屏不亮等）。

### 1.2 任务

- 使用开发板通过 **I2C** 与 **RTC** 在 OLED 上显示时间。  
- 完成工程仿真与调试。

---

## 2. 实验功能概述

上电检测 **RTC** 是否正常，在 **OLED** 上显示时间等信息（具体以工程 `main` 为准）。

---

## 3. I2C（IIC）原理速查

### 3.1 总线

- **SDA**：数据线；**SCL**：时钟线。  
- 典型速率：标准/快速模式，高速 I2C 可达 **400 kbps** 以上（视硬件与从器件）。

### 3.2 三种基本信号

| 信号 | 条件（SCL 为高期间 SDA） | 含义 |
|------|--------------------------|------|
| **START** | SDA **高 → 低** | 开始传输 |
| **STOP** | SDA **低 → 高** | 结束传输 |
| **ACK** | 接收方在第 9 时钟拉低 SDA | 应答 |

起始信号必需；结束与应答视协议而定。时序见教材 **图1**。

### 3.3 为何本实验常用「软件 I2C」

- STM32F1 **硬件 I2C** 设计复杂，部分场景稳定性一般；教材推荐 **GPIO 位带/翻转模拟**。  
- **优点**：易移植到任意有 GPIO 的 MCU，不绑定特定外设引脚。

---

## 4. OLED（SSD1306，0.96 寸 I2C）

| 项目 | 说明 |
|------|------|
| 分辨率 | 128×64 |
| 驱动 | SSD1306 |
| 本实验接线 | **SCL → PD6**，**SDA → PD7**（以教材为准） |

### 4.1 显示坐标（页寻址）

- 64 行分为 **8 页**，每页 **8** 行像素。  
- **X**：列 **0~127**（越大越靠右）。  
- **Y**：页号 **0~7**（越大越靠下）。  
- **8×16** 字体约占 **2** 页；**6×8** 约占 **1** 页。

### 4.2 常用 API（教材）

- `OLED_Init()`  
- `OLED_ShowNum()`  
- `OLED_ShowString()`  

---

## 5. 硬件与软件清单

### 5.1 硬件

- STM32F103ZE 核心板  
- 0.96 寸 **I2C OLED**  
- **3 V 纽扣电池**（RTC 后备电源）  
- 杜邦线、USB 下载线  

连接示意见教材 **图2**。

### 5.2 软件

- Keil MDK5、STM32F10x 标准库  
- `oled.c` / `oled.h`  
- `rtc.c` / `rtc.h`  

工程中加入：`RTC.c`、`oled.c` 及对应头文件（文件名以你工程为准）。

---

## 6. 软件 I2C 与 OLED 写数据（教材代码摘录）

以下片段来自实验文档，用于理解 **起始/停止/写字节/写数据**；实际工程请与 **`oled.c`** 中宏（`OLED_SCLK_*`、`OLED_SDIN_*` 或 `IIC_SCL`/`IIC_SDA`）保持一致。

### 6.1 起始与停止

```c
void IIC_Start(void)
{
    OLED_SCLK_Set();
    OLED_SDIN_Set();
    OLED_SDIN_Clr();
    OLED_SCLK_Clr();
}

void IIC_Stop(void)
{
    OLED_SCLK_Set();
    OLED_SDIN_Clr();
    OLED_SDIN_Set();
}
```

### 6.2 等待 ACK（教材注释与返回值语义以你工程实现为准）

```c
void IIC_Wait_Ack(void)
{
    OLED_SCLK_Set();
    OLED_SCLK_Clr();
}
```

### 6.3 发送一字节（通用位bang思路）

```c
void IIC_Send_Byte(u8 txd)
{
    u8 t;
    SDA_OUT();
    IIC_SCL = 0;
    for (t = 0; t < 8; t++) {
        IIC_SDA = (txd & 0x80) >> 7;
        txd <<= 1;
        delay_us(2);
        IIC_SCL = 1;
        delay_us(2);
        IIC_SCL = 0;
        delay_us(2);
    }
}
```

### 6.4 OLED 通道：写字节与写数据

```c
void Write_IIC_Byte(unsigned char IIC_Byte)
{
    unsigned char i, m, da = IIC_Byte;
    OLED_SCLK_Clr();
    for (i = 0; i < 8; i++) {
        m = da & 0x80;
        if (m == 0x80)
            OLED_SDIN_Set();
        else
            OLED_SDIN_Clr();
        da <<= 1;
        OLED_SCLK_Set();
        OLED_SCLK_Clr();
    }
}

void Write_IIC_Data(unsigned char IIC_Data)
{
    IIC_Start();
    Write_IIC_Byte(0x78);   /* 从机地址 + 写；具体 7bit 地址以模块为准 */
    IIC_Wait_Ack();
    Write_IIC_Byte(0x40);   /* 写数据模式 */
    IIC_Wait_Ack();
    Write_IIC_Byte(IIC_Data);
    IIC_Wait_Ack();
    IIC_Stop();
}
```

> **提示**：`0x78` 为 8 位写地址格式（7 位地址 `0x3C << 1`）；若你的屏为 `0x3D`，需改为 `0x7A`。

---

## 7. 板级验证步骤

1. Keil **编译**：目标 **0 Error / 0 Warning**（有问题见下表）。  
2. USB 连接核心板，**下载**程序。  
3. **复位**，观察 OLED 时间与显示。

---

## 8. 常见故障排查

| 故障现象 | 可能原因 | 处理 |
|----------|----------|------|
| **L6218E** 未定义符号（`BKP_DeInit`、`RTC_Set` 等） | 未加入 **PWR/BKP/RTC** 源文件或未在 `stm32f10x_conf.h` 打开头文件 | 添加 `stm32f10x_pwr.c`、`stm32f10x_bkp.c`、`stm32f10x_rtc.c`；检查 `conf.h` |
| OLED 固定显示如 **2015-01-14**，改时间无效 | 后备域已写**初始化标记**（如 `0x5050`），跳过设时 | 调试时可临时改 `rtc.c` 判断为强制初始化，**下载后务必改回** |
| OLED **全黑** | 接线错 / 未供电 / 初始化失败 | 查 **SCL=PD6、SDA=PD7**；**3.3 V** 供电；检查 `OLED_Init` |
| **秒数不走** | 未开 RTC **秒中断** | 确认 `RTC_ITConfig(RTC_IT_SEC, ENABLE)` |
| 断电时间丢 | 无后备电池或接触不良 | 安装 **3 V** 电池并检查座子 |

---

## 9. 实验注意事项

- OLED 只能 **3.3 V**，**禁止 5 V**。  
- **GND 共地**。  
- 强制初始化时间调试完后，**必须恢复** `rtc.c` 中的判断逻辑，避免每次上电重置时间。  
- 若显示 **RTC Error**，检查 **32.768 kHz** 晶振与焊接。  

---

## 10. 思考题（教材）

1. 如何在 OLED 上显示中文星期（如「周一」）？  
2. 若要做 **RTC 闹钟**，应调用哪些 API、如何配置闹钟时间？  
3. `OLED_ShowNum(0, 0, calendar.w_year, 4, 16)` 里参数 **`4`**（位数）的作用是什么？  

---

## 11. 实验报告要求（教务）

- 按模板撰写，含**实验小结**。  
- 截图按图1、图2…编号并在正文说明。  
- 报告与视频上传学习通（见原 Word 提交示例）。

---

## 12. 与仓库代码对应

本仓库可参考目录：`IIC实验2`（以你本地 Keil 工程为准）。
