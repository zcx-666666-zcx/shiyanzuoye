# 实验（七）：SPI 应用

> 整理自《实验（七）：SPI应用.docx》，面向 Keil + STM32F103 标准库编程速查。

---

## 1. 实验目的与任务

### 1.1 实验目的

1. 掌握 SPI 的使用方法。
2. 掌握通过 SPI 对外设进行读/写的方法。

### 1.2 任务

- 使用 STM32F103 开发板通过 **SPI** 完成数据传输（本实验：SPI2 + 外部 Flash）。
- 完成工程仿真与调试。

---

## 2. 实验功能概述

利用 STM32F1 片内 **SPI** 对外部 Flash **W25Q16** 读写，结果在 **OLED** 上显示。

| 阶段 | 行为 |
|------|------|
| 上电 | 检测 W25Q16 是否存在 |
| **KEY1** | 执行写入 W25Q16 |
| **KEY0** | 执行读出并在 OLED 显示 |
| **DS0** | 运行指示灯（快闪）；检测失败时慢闪 |

---

## 3. SPI 原理速查

### 3.1 四线含义

| 信号 | 方向（主设备视角） | 说明 |
|------|-------------------|------|
| **MISO** | 输入 | 从机 → 主机 |
| **MOSI** | 输出 | 主机 → 从机 |
| **SCLK** | 输出 | 主机产生时钟 |
| **CS** | 输出 | 片选，由主机控制 |

数据在移位寄存器间交换；只写时可忽略读回字节；要读从机一字节时主机需发一字节（常为 `0xFF`）产生时钟。

### 3.2 CPOL / CPHA（与从器件一致）

| 参数 | 含义 |
|------|------|
| **CPOL** | 空闲时时钟电平：`0` 低空闲，`1` 高空闲 |
| **CPHA** | 采样边沿：`0` 第一个跳变沿采样，`1` 第二个跳变沿采样 |

原教材中的时序图：**图1 SPI 内部示意图**、**图2 CPHA=0/1 时序**（见 Word 原文）。

### 3.3 STM32F1 本实验要点

- 使用 **SPI2 主机模式**；库：`stm32f10x_spi.c` / `stm32f10x_spi.h`。
- SPI 时钟最高约 **18 MHz**（大容量等型号可配 DMA、I2S 等，以芯片手册为准）。

---

## 4. SPI2 主模式配置步骤（编程顺序）

### 步骤 1：GPIO 复用 + 时钟

- 使能 **GPIOB**、**SPI2** 时钟。
- **PB13** SCK、**PB14** MISO、**PB15** MOSI → 复用推挽输出；**CS（片选）** 常用 **软件 GPIO**（如 **PB12 `F_CS`**）。

```c
GPIO_InitTypeDef GPIO_InitStructure;

RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);   // PORTB
RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2, ENABLE);    // SPI2

GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
GPIO_Init(GPIOB, &GPIO_InitStructure);
```

### 步骤 2：`SPI_Init` 参数（`SPI_InitTypeDef`）

结构体字段（节选）：`SPI_Direction`、`SPI_Mode`、`SPI_DataSize`、`SPI_CPOL`、`SPI_CPHA`、`SPI_NSS`、`SPI_BaudRatePrescaler`、`SPI_FirstBit`、`SPI_CRCPolynomial`。

本实验典型配置含义：

| 成员 | 常用取值 | 说明 |
|------|----------|------|
| `SPI_Direction` | `SPI_Direction_2Lines_FullDuplex` | 双线全双工 |
| `SPI_Mode` | `SPI_Mode_Master` | 主机 |
| `SPI_DataSize` | `SPI_DataSize_8b` | 8 位帧 |
| `SPI_CPOL` | `SPI_CPOL_High` | 空闲时钟高（按教材） |
| `SPI_CPHA` | `SPI_CPHA_2Edge` | 第二边沿采样 |
| `SPI_NSS` | `SPI_NSS_Soft` | 软件 NSS |
| `SPI_BaudRatePrescaler` | 如 `SPI_BaudRatePrescaler_256` | 分频；例：APB1 36 MHz / 256 ≈ 140.625 kHz |
| `SPI_FirstBit` | `SPI_FirstBit_MSB` | MSB 先发 |
| `SPI_CRCPolynomial` | `7` | CRC 多项式，>1 即可 |

示例初始化（教材代码；**注意** 下行应为 `SPI_InitStructure.SPI_CPHA`，勿漏写 `S`）：

```c
SPI_InitTypeDef SPI_InitStructure;

SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;
SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;
SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_256;
SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
SPI_InitStructure.SPI_CRCPolynomial = 7;

SPI_Init(SPI2, &SPI_InitStructure);
```

### 步骤 3：使能 SPI

```c
SPI_Cmd(SPI2, ENABLE);
```

### 步骤 4：收发数据（固件库）

```c
void SPI_I2S_SendData(SPI_TypeDef* SPIx, uint16_t Data);
uint16_t SPI_I2S_ReceiveData(SPI_TypeDef* SPIx);
```

### 步骤 5：查询状态

例如判断接收非空：

```c
SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_RXNE);
```

（发送完成等可配合 `TXE`、`BSY` 等标志，按驱动实现。）

---

## 5. W25Q16 与编程注意

- **容量**：16 Mbit = **2 MB**；系列还有 W25Q80/32/64 等。
- **用途**：代码存储、掉电数据、固件升级、资源文件等。

### 5.1 擦写粒度（易错点）

| 层级 | 大小 | 操作 |
|------|------|------|
| **页 Page** | 256 B | **最小写入单位**，单次最多写满一页，不宜跨页一次写完 |
| **扇区 Sector** | 4 KB（16 页） | **最小擦除单位**；擦除后一般为 `0xFF` |
| **块 Block** | 32 KB / 64 KB | 大块擦除 |
| **整片** | 全片 | 支持整片擦除 |

Flash 只能将位 **1→0**；要 **0→1** 必须先擦除。细节见 **W25Q16 Datasheet**。

---

## 6. 硬件连接速查

### 6.1 本实验涉及资源

- DS0、KEY0、KEY1、OLED、**SPI2**、**W25Q16**

### 6.2 W25Q16 与 SPI2

- W25Q16 接在 **SPI2**；**片选 `F_CS` → PB12**（教材说明）。
- **W25Q16 与 NRF24L01 共用 SPI2**：必须 **分时复用**，靠片选互斥，不可同时选通。

### 6.3 OLED（教材中的四线说明）

VCC、GND、SCL（时钟）、SDA（数据）— 与核心板连接见教材 **图4**。

---

## 7. 软件工程结构

- 用户/驱动：`spi.c` / `spi.h`，`w25qxx.c` / `w25qxx.h`
- 库：`stm32f10x_spi.c` / `stm32f10x_spi.h`

### 编程检查清单

- [ ] GPIO 复用正确，SPIx 时钟已开  
- [ ] `SPI_Init` 与 **W25Q16 数据手册** 要求的 **CPOL/CPHA** 一致  
- [ ] 软件 CS 在每次传输前拉低、结束后拉高  
- [ ] 写 Flash 前已 **擦除** 对应扇区/块  
- [ ] 按页对齐写入，避免跨页逻辑错误  

---

## 8. 板级验证步骤

1. 编译、下载程序。  
2. **KEY1**：写入；**KEY0**：读出，OLED 显示。  
3. **DS0** 快闪表示运行正常。  
4. 上电检测不到 W25Q16：OLED 报错，**DS0 慢闪**；可将 **PB14 与 GND 短接** 人为制造错误以观察现象（教材说明）。

---

## 9. 实验报告要求（教务）

- 按模板撰写，含**实验小结**。  
- 步骤截图编号：图1、图2…，正文有说明。  
- 实验报告与视频上传学习通（见原 Word **提交示例图**）。

---

## 10. 与仓库代码对应

本仓库中与 SPI 实验相关的工程目录可参考：`test 7 SPI实验`（以你本地 Keil 工程为准）。
