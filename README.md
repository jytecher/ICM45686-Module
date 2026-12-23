# ICM-45686 / ICM-45688-P 6-Axis IMU Module — Jytecher (formerly JYTech)

[中文](#中文说明) | [English](#english)

## 中文说明

> **关于我们**：本项目由 **深圳市龙岗区矩誉科技工作室 — Jytecher（原JYTech）** 开源维护，专注高精度 MEMS 陀螺仪与惯性导航（IMU / AHRS）模块研发。
> - **官方网站**：[https://www.jytecher.com](https://www.jytecher.com)（最新产品手册、勘误报告、SDK 与上位机下载）
> - **QQ 技术交流群**：`1047015163`（工程师在线答疑、群文件资料下载、驱动移植与电赛交流）
> - **官方淘宝购买**：淘宝搜索 **`JYTech`**

基于 TDK InvenSense **ICM-45686**（及同封装 **ICM-45688-P**）的高精度六轴 MEMS 纯传感器模块开源资料库，包含完整硬件生产文件（原理图 / BOM / Gerber）、最新双型号用户手册、**ICM-45688-P 原厂数据手册勘误报告**、**JYTech AHRS Studio** 上位机安装包，以及覆盖 **STM32 / MSPM0 / ESP32-S3 / Arduino** 的 I²C 与 SPI 示例工程。

> **重要提示**：本系列模块为**纯传感器转接板**（无板载 MCU），示例程序输出加速度、角速度和温度数据，不包含完整姿态融合算法；如需免算法直出欧拉角，欢迎了解我们的 **G356 六轴 AHRS 姿态模块**（[GitHub](https://github.com/jytecher/G356) ｜ [Gitee](https://gitee.com/jytecher/g356)）。

---

## 核心特性与硬件版本说明（v1.0 vs v1.2）

- **超紧凑尺寸**：`15.2 mm × 12.7 mm` 四层沉金板，标准 `2.54 mm` 间距 2×5 Pin；集成低噪声 3.3 V LDO 与 `-20 V` 电源防反接保护（`VIN`: `3.3 V ~ 12 V`，**IO 逻辑仅 3.3 V**）。
- **v1.0 与 v1.2 硬件版本差异（外形尺寸与引脚完全一致，可直接原位替换）**：
  - **焊盘升级**：v1.2 由早期绿色通孔焊盘升级为**深蓝沉金邮票孔（半孔）+ 通孔**，同时兼容 2.54 mm 排针与 SMT 贴片直焊。
  - **Pin 1 (`AD0/MISO`) 变更（关键！）**：v1.0 板载默认上拉电阻（I²C 悬空地址默认 `0x69`）；**v1.2（含 ICM45686 v1.2 与全部 ICM45688P）取消了 Pin 1 上拉电阻**，以获得更纯净的高速 SPI 信号。**在 I²C 模式下切勿悬空 `AD0/MISO`**，必须外接 `3V3`（地址 `0x69`）或 `GND`（地址 `0x68`），并在示例工程中通过 `ICM_I2C_ADDR` 宏选择对应地址。
- **ICM-45688-P 开发必读**：公开流传的原厂 `DS-000486 v0.2` 数据手册存在多项 P0/P1 级寄存器描述错误（如 `0x7C/0x7D` 间接寄存器地址高低字节写反、默认小端序遗漏、`0x31` 缺失等），开发 ICM-45688-P 时请务必同步配合本仓库提供的 **[`ICM-45688-P_数据手册勘误报告.pdf`](ICM-45688-P_%E6%95%B0%E6%8D%AE%E6%89%8B%E5%86%8C%E5%8B%98%E8%AF%AF%E6%8A%A5%E5%91%8A.pdf)**！

## 在线资料

- **官方网站**：[https://www.jytecher.com](https://www.jytecher.com)
- **立创开源硬件平台**：[ICM-45686 原理图与 PCB 工程](https://oshwhub.com/sheemia/project_ngmuvyoo)
- **模块测试视频**：[Bilibili 实测演示](https://www.bilibili.com/video/BV1RqT96wEXt/)
- **仓库镜像**：[GitHub](https://github.com/jytecher/ICM45686-Module) ｜ [Gitee](https://gitee.com/jytecher/icm45686-gyroscope-module)

## 仓库结构

```text
.
├── Jytecher_ICM4568_传感器模块用户手册.pdf          # 最新 V2.0 用户手册（ICM-45686 / ICM-45688-P、v1.0/v1.2 对比）
├── ICM-45688-P_数据手册勘误报告.pdf                 # Jytecher 实验室实测勘误报告（开发 ICM-45688-P 必读）
├── Hardware/
│   ├── BOM_Board1_Schematic1.xlsx                   # 物料清单
│   ├── Gerber_PCB1.zip                              # PCB 生产文件
│   └── SCH_Schematic1.pdf                           # 原理图
├── Software/
│   ├── UART_output/                                 # 纯串口可读文本输出示例（STM32 / MSPM0 / ESP32-S3 / Arduino）
│   ├── JYTechStudio_output/                         # JYTech AHRS Studio 56 字节二进制帧输出示例
│   └── README.md                                    # 全平台示例说明、v1.0/v1.2 接线与数据帧定义
├── Tools/
│   ├── JYTechAhrsStudio_v1.6.19_Setup.exe           # 最新 JYTech AHRS Studio v1.6.19 上位机安装包
│   └── JYTech_AHRS_Studio_通讯协议_V1.2.pdf          # 最新 V1.2 上位机通讯协议文档
├── 最新发布资料.md                                   # 完整资料下载索引
├── 技术交流群1047015163.txt                          # 技术支持群信息
└── 产品购买：淘宝搜索【JYTech】.txt                   # 官方淘宝购买提示
```

## 支持平台（`Software/`）

| 平台 | 开发环境 | 通信接口 | 说明 |
| --- | --- | --- | --- |
| **STM32F103** | Keil MDK | I²C、SPI | 独立 I²C / SPI 工程 |
| **STM32F407** | Keil MDK (HAL) | I²C、SPI | 宏切换 I²C / SPI |
| **MSPM0G3507** | TI Code Composer Studio / Keil MDK | I²C、SPI | 独立 I²C / SPI 工程 |
| **ESP32-S3** | PlatformIO (Arduino) | I²C、SPI | **新增**：独立 I²C / SPI 工程 |
| **ESP32-S3** | ESP-IDF (v4.4 / v5.x) | I²C、SPI | **新增**：独立 I²C / SPI 工程 |
| **Arduino** | Arduino IDE | I²C | 单文件 `icm45686.ino` 示例 |

所有 I²C 示例均在驱动移植文件顶部统一提供 `ICM_I2C_ADDR_LOW (0x68U)` / `ICM_I2C_ADDR_HIGH (0x69U)` 与 `ICM_I2C_ADDR` 宏配置，详见 [`Software/README.md`](Software/README.md)。

## 快速开始

1. 先阅读最新手册 [`Jytecher_ICM4568_传感器模块用户手册.pdf`](Jytecher_ICM4568_%E4%BC%A0%E6%84%9F%E5%99%A8%E6%A8%A1%E5%9D%97%E7%94%A8%E6%88%B7%E6%89%8B%E5%86%8C.pdf)（若使用 ICM-45688-P 请同步查阅 [`ICM-45688-P_数据手册勘误报告.pdf`](ICM-45688-P_%E6%95%B0%E6%8D%AE%E6%89%8B%E5%86%8C%E5%8B%98%E8%AF%AF%E6%8A%A5%E5%91%8A.pdf)）。
2. 在 [`Software/`](Software/) 中按需求选择输出版本：
   - `UART_output/`：串口助手（`115200 8N1`）直接打印三轴加速度、角速度与温度，适合首次上电验收；
   - `JYTechStudio_output/`：输出 56 字节二进制帧，配合 [`Tools/JYTechAhrsStudio_v1.6.19_Setup.exe`](Tools/JYTechAhrsStudio_v1.6.19_Setup.exe)（**JYTech AHRS Studio**）查看实时曲线与录制 CSV。
3. 核对模块版本（v1.0 / v1.2）的 `AD0/MISO` 接线与 `ICM_I2C_ADDR` 宏，确认逻辑电平为 `3.3 V` 后编译烧录。

## 开源许可与商务合作

本项目采用分级授权：

- **硬件参考设计（Hardware Design）**：基于 `CC BY-NC-SA 4.0` 协议开放。允许个人学习与学术竞赛免费使用；未经 **深圳市龙岗区矩誉科技工作室（Jytecher，原JYTech）** 书面授权，禁止任何形式的商业制造、销售或倒卖。
- **底层驱动源码（Firmware Driver）**：基于 `MIT License` 开源，可集成至个人或商业项目，但须保留原始版权及许可声明。

上述授权仅适用于 **Jytecher（原JYTech）** 拥有著作权的原创内容。仓库中的 TDK InvenSense 驱动、CMSIS、芯片厂商库及其他第三方代码仍适用各自的许可条款。

如需成品模块采购、硬件商业授权或定制开发，请联系我们：
- **研发单位**：深圳市龙岗区矩誉科技工作室（Jytecher，原JYTech）
- **官方网站**：[https://www.jytecher.com](https://www.jytecher.com)
- **QQ 技术交流群**：`1047015163`
- **淘宝官方店铺**：淘宝搜索 **`JYTech`**

---

## English

### About Jytecher (formerly JYTech)

Open-sourced and maintained by **Shenzhen Longgang Juyu Technology Studio — Jytecher (formerly JYTech)**, focusing on high-precision MEMS IMU / AHRS sensor modules.

- **Official Website**: [https://www.jytecher.com](https://www.jytecher.com)
- **QQ Technical Support Group**: `1047015163`
- **Official Taobao Store**: Search **`JYTech`** on Taobao

### Overview

Open-source hardware and multi-platform driver examples for the **Jytecher (formerly JYTech) ICM-45686 / ICM-45688-P** 6-axis IMU breakout module (`15.2 mm × 12.7 mm`, 3.3 V LDO with `-20 V` reverse-polarity protection, 3.3 V digital logic).

- **v1.0 vs v1.2 Hardware Compatibility**: v1.2 upgrades to dark-blue ENIG **castellated holes** and **removes the onboard pull-up resistor on Pin 1 (`AD0/MISO`)** for cleaner high-speed SPI. Dimensions (`15.2 mm × 12.7 mm`) and pinout remain 100% drop-in compatible. In I²C mode on v1.2 (and all ICM-45688-P modules), tie `AD0/MISO` explicitly to `3V3` (`0x69`) or `GND` (`0x68`) and select `ICM_I2C_ADDR` in code.
- **ICM-45688-P Errata Notice**: When developing with `ICM-45688-P`, always pair TDK's early `DS-000486 Rev 0.2` datasheet with our lab-verified **[`ICM-45688-P_数据手册勘误报告.pdf`](ICM-45688-P_%E6%95%B0%E6%8D%AE%E6%89%8B%E5%86%8C%E5%8B%98%E8%AF%AF%E6%8A%A5%E5%91%8A.pdf)**.
- **Supported Platforms**: STM32F103, STM32F407, MSPM0G3507 (CCS & Keil), **ESP32-S3 (PlatformIO & ESP-IDF)**, and Arduino — with both plain serial (`UART_output/`) and **JYTech AHRS Studio** 56-byte binary frame (`JYTechStudio_output/`) modes.
- **Latest Host Software**: [`Tools/JYTechAhrsStudio_v1.6.19_Setup.exe`](Tools/JYTechAhrsStudio_v1.6.19_Setup.exe).

### License

- **Hardware Design**: `CC BY-NC-SA 4.0` (non-commercial use only; commercial manufacturing or resale requires prior written authorization from **Shenzhen Longgang Juyu Technology Studio — Jytecher**).
- **Firmware Driver**: `MIT License`. Third-party TDK InvenSense / MCU vendor libraries remain under their original licenses.
