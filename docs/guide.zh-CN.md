[← 返回项目首页](../README.zh-CN.md)　·　**简体中文** ｜ [English](guide.md)

# 工程与接口指南

从 [主控入口](../firmware/chassis/Core/Src/main.c#L86) 读起。初始化电机、舵机、定时器和串口后，程序在 [`blue_or_red()`](../firmware/chassis/Task/walk_task.c#L32) 等待半场选择。PD14 高电平进入[红半场](../firmware/chassis/Task/walk_task.c#L453)，PD15 高电平进入[蓝半场](../firmware/chassis/Task/walk_task.c#L567)。两条路线分别保留了当时调试的距离和延时。

## 打开工程

两块板分别构建。原项目记录的环境为 **Keil MDK-ARM 5.32**、**Arm Compiler 5.06 update 7（build 960）** 和 **STM32CubeMX 6.3.0**。

- **STM32F750V8Tx 主控**　[Keil 工程](../firmware/chassis/MDK-ARM/chassis.uvprojx) · [CubeMX 配置](../firmware/chassis/chassis.ioc)<br>
  STM32F7xx_DFP 2.14.1 · FW_F7 1.16.1
- **STM32F401CCUx 循迹扩展板**　[Keil 工程](../firmware/expand_board_f401/MDK-ARM/expand_board_f401.uvprojx) · [CubeMX 配置](../firmware/expand_board_f401/expand_board_f401.ioc)<br>
  STM32F4xx_DFP 2.15.0 · FW_F4 1.26.2

1. 在 µVision 中安装对应设备包并选择 Arm Compiler 5。打开各自的 `.uvprojx`，执行 **Rebuild**。HAL、CMSIS 和启动文件已随工程保留。
2. 自编代码的中文注释采用 UTF-8。主控的 `Driver/` 存放电机、编码器和定时器等板级代码，`Drivers/` 存放厂商库。
3. 需要修改外设时再打开 `.ioc`。重新生成前先提交改动，生成后检查中断入口和工程文件。主控的 [TIM6 中断](../firmware/chassis/Driver/time_cnt.c#L18) 由业务代码实现，避免与 CubeMX 新生成的同名函数重复定义。

## 一次搬运经过哪些模块

- **底盘**　[TIM6](../firmware/chassis/Core/Src/tim.c#L336) 按工程配置每 10 ms 触发一次。[运动控制](../firmware/chassis/Module/motor.c#L65) 将横移、纵移和旋转指令分解为四个轮子的目标值，结合编码器反馈运行[增量 PID](../firmware/chassis/Math/pid.c#L64)。启用循迹时，每两个周期计算一次修正量。
- **抓取**　[阶梯取球](../firmware/chassis/Task/catch_task.c#L33) 根据视觉反馈和高度传感器选择机械臂动作。[旋转圆盘取球](../firmware/chassis/Task/catch_task.c#L302) 等待视觉定位和抓取完成两个状态。车载转盘用两只光电门计数，[`span()`](../firmware/chassis/Task/turntable_task.c#L18) 在 12 个槽位间选择较短的转向。
- **入库**　[读卡器](../firmware/chassis/Module/ats522.c#L238) 返回数据块首字节，写入 `IDLocation[槽号]`。[倒垛](../firmware/chassis/Task/stack_transfer.c#L54) 会把已有工件移至第 4 列。随后主控沿货架扫描，在 `putBallOrder` 下标 2、5、8 写入三处底层目标。若到达边界时计数不等于 3，使用 `0x13 / 0x12 / 0x11`。最终按[逐列、从上到下](../firmware/chassis/Task/put_task.c#L188)的顺序查槽和放球。

## 主控串口

引脚顺序为主控 TX / RX，格式均为 8N1。可在 [F750 串口配置](../firmware/chassis/Core/Src/usart.c) 和 [F401 串口配置](../firmware/expand_board_f401/Core/Src/usart.c) 中核对。

| 接口 | 引脚 | 波特率 | 对端与用途 |
| --- | --- | ---: | --- |
| USART1 | PA9 / PA10 | 9600 | [LSC](../firmware/chassis/Module/lsc.c) 舵机动作组 |
| USART2 | PD5 / PD6 | 115200 | F401 的 USART2（PA2 / PA3），上报循迹数据 |
| UART4 | PC10 / PC11 | 9600 | [二维码模块](../firmware/chassis/Module/qrcode.c) |
| UART5 | PC12 / PD2 | 115200 | [IMU](../firmware/chassis/Module/imu.c)，当前主流程未启动接收 |
| UART7 | PE8 / PE7 | 115200 | [OpenMV](../firmware/chassis/Module/openmv.c) 的 UART3 |
| UART8 | PE1 / PE0 | 9600 | [ATS522](../firmware/chassis/Module/ats522.c) 读卡器 |

### 三个可以直接核对的报文

- **循迹**　`55 55 81 00 18 88` 中，中间三个数据字节分别对应前、后、侧。前排第 1、8 路有效，后排全零，侧排第 4、5 路有效。[扩展板打包](../firmware/expand_board_f401/Task/usart_task.c#L18)后还会输出换行，[主控](../firmware/chassis/Module/trackboard.c#L34)读取前六个字节。
- **视觉**　`2C 12 01 03 5B` 请求识别阶梯平台。`2C 12 02 01 5B` 表示已定位，`2C 12 02 02 5B` 表示抓取结束。第三字节区分命令和状态。
- **二维码**　格式为 ASCII `HEADnTAIL`，其中 `n` 为字符 1、2 或 3。[路线代码](../firmware/chassis/Task/walk_task.c#L519) 忽略连续重复的值。

当前接收器按帧头位于缓冲区起点处理数据，未实现任意拆包、粘包后的重组。实机联调时应核对帧间隔。

## 无硬件检查与实机边界

在仓库根目录运行检查，Python 脚本仅依赖标准库。

```bash
python3 tools/check.py
python3 tools/check.py --test
python3 tools/check.py --compile
```

- 默认检查读取两份 Keil 文件清单和头文件路径，解析两份 OpenMV 脚本的语法，不会初始化舵机。
- `--test` 需要本机 C99 编译器（默认为 `cc`，可用 `CC` 指定）。[测试](../tests/serial.c) 将实际收发模块与模拟 HAL 一起编译，覆盖 256 种循迹位图、11 个视觉命令、短帧和异常读卡应答。
- `--compile` 需要 `arm-none-eabi-gcc` 和 Newlib 头文件。逐个生成主控 50 个、扩展板 24 个 C 目标文件，结束后清理临时目录。最终汇编、链接与板上验证仍需在目标环境完成。

**复现实机前请确认以下条件。** 仓库保留了[阶梯平台](../vision/openmv/stepped_platform.py)与[条形平台](../vision/openmv/strip_platform.py)两份独立测试。两者默认识别蓝色、启动时会驱动舵机，主循环均未调用 `uart_receive()`。它们没有覆盖全部主控指令，需另备匹配的联动程序，并校准颜色阈值、舵机角度及延时单位。LSC 模块只保存了动作组编号和调用方式，外部控制器中的动作轨迹未随仓库提供。

底盘初始化后会使能电机，多个动作会持续等待传感器或串口反馈。首次联调应先断开动力或架空车轮，确保机械臂活动范围内无人，并准备独立断电手段。
