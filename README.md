<p align="center"><strong>简体中文</strong>　｜　<a href="README.en.md">English</a></p>

![立体仓库自动分拣机器人 · 2022、2023 连续两届全国二等奖](docs/media/cover-zh.png)

<p align="center"><a href="docs/media/robot.mp4?raw=1"><b>▶ 完整实机演示 · 03:54</b></a>　 · 　<a href="#从视频看代码">代码导航</a>　 · 　<a href="#获奖证书">获奖证书</a></p>

**一颗红球，怎么找到自己的货位？** 机器人从阶梯平台和旋转圆盘上取球，先放进车载的 12 位转盘。读卡器读取球内的电子标签，主控记下它在哪一格。到达货架后，机器人再结合二维码安排入库顺序，转动托盘，把对应的球送到指定层。

<p align="center"><a href="docs/media/robot.mp4?raw=1"><img src="docs/media/demo.gif" width="560" alt="实机快放，依次展示阶梯取球、圆盘抓取、货架放球和返回起点"></a></p>

## 从视频看代码

| 时间 | 实机动作 | 源码入口 |
| --- | --- | --- |
| 00:09 | 复位，选择红蓝半场 | [主控初始化](firmware/chassis/Core/Src/main.c) · [路线选择](firmware/chassis/Task/walk_task.c) |
| 00:19 | 在阶梯上定位并抓取目标球 | [抓取流程](firmware/chassis/Task/catch_task.c) · [视觉通信](firmware/chassis/Module/openmv.c) |
| 00:50 | 从旋转圆盘取球，放入车载转盘 | [转盘定位](firmware/chassis/Task/turntable_task.c) · [标签读取](firmware/chassis/Module/ats522.c) |
| 01:47 | 倒垛、扫码、分层入库 | [倒垛](firmware/chassis/Task/stack_transfer.c) · [入库](firmware/chassis/Task/put_task.c) |
| 03:46 | 离开货架，驶回出发区 | [返程路线](firmware/chassis/Task/walk_task.c) · [底盘控制](firmware/chassis/Module/motor.c) |

## 获奖证书

中国机器人大赛暨 RoboCup 机器人世界杯中国赛 · **自动分拣机器人－立体仓库项目**

| 2022 · 线上总决赛 | 2023 · 福建晋江 |
| :---: | :---: |
| [![2022 全国二等奖，已脱敏](docs/media/2022-preview.jpg)](docs/awards/2022-redacted.png) | [![2023 全国二等奖，已脱敏](docs/media/2023-preview.jpg)](docs/awards/2023-redacted.png) |
| **全国二等奖** | **全国二等奖** |

点击证书可查看高清版。证书编号、学校、队名、队员及指导教师姓名均已遮挡。

## 工程与验证

- [STM32F750 主控](firmware/chassis/MDK-ARM/chassis.uvprojx) 负责运动控制、抓取和货位调度。
- [STM32F401 扩展板](firmware/expand_board_f401/MDK-ARM/expand_board_f401.uvprojx) 采集前、后、侧三组循迹信号。
- [OpenMV](vision/openmv) 保留阶梯平台与条形平台的独立测试脚本。两者默认均未启用主控命令接收，完整联动还需要匹配的视觉程序和舵机动作组。

使用 Keil MDK 5 和 Arm Compiler 5 打开两套工程。以下检查无需连接机器人。

```bash
python3 tools/check.py            # 工程路径和脚本语法
python3 tools/check.py --test     # 本机 C99 编译器，模拟串口
python3 tools/check.py --compile  # ARM GCC 交叉编译 C 文件，不链接、不烧录
```
