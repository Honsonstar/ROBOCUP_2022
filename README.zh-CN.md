<p align="center"><a href="README.md">English</a>　｜　<strong>简体中文</strong></p>

![立体仓库自动分拣机器人 · 2022、2023 连续两届全国二等奖](docs/media/cover-zh.png)

<p align="center"><a href="docs/media/robot.mp4?raw=1"><b>▶ 实机演示 · 03:54</b></a> &nbsp;·&nbsp; <a href="#从视频看代码">源码</a> &nbsp;·&nbsp; <a href="#获奖证书">证书</a></p>

**一颗红球，怎么找到自己的货位？** 机器人从阶梯平台和旋转圆盘上取球，先放进车载的 12 位转盘。读卡器读取球内的电子标签，主控记下它在哪一格。到达货架后，主控根据二维码更新入库顺序，调出对应的小球，由机械臂送上货架。

<p align="center"><a href="docs/media/robot.mp4?raw=1"><img src="docs/media/demo.gif" width="560" alt="实机快放，依次展示阶梯取球、圆盘抓取、货架放球和返回起点"></a></p>

<p align="center"><sub>2.4 倍速剪辑 · <a href="docs/media/robot.mp4?raw=1">下载完整静音 MP4</a> · 12.9 MiB</sub></p>

## 从视频看代码

| 时间 | 实机动作 | 源码入口 |
| --- | --- | --- |
| 00:09 | 复位，选择红蓝半场 | [主控初始化](firmware/chassis/Core/Src/main.c#L86) · [路线选择](firmware/chassis/Task/walk_task.c#L32) |
| 00:19 | 在阶梯上定位并抓取目标球 | [抓取流程](firmware/chassis/Task/catch_task.c#L33) · [视觉通信](firmware/chassis/Module/openmv.c#L28) |
| 00:50 | 从旋转圆盘取球，放入车载转盘 | [转盘定位](firmware/chassis/Task/turntable_task.c#L18) · [标签读取](firmware/chassis/Module/ats522.c#L238) |
| 01:47 | 倒垛、扫码、分层入库 | [倒垛](firmware/chassis/Task/stack_transfer.c#L54) · [入库](firmware/chassis/Task/put_task.c#L188) |
| 03:46 | 离开货架，驶回出发区 | [返程路线](firmware/chassis/Task/walk_task.c#L354) · [底盘控制](firmware/chassis/Module/motor.c#L65) |

### 以一颗编号为 `0x12` 的球为例

![扫码得到 2，在车载转盘 4 号槽找到编号 0x12 的球，送入第二个停靠点的底层](docs/media/sorting.svg)

假设三个停靠点依次读到 `1 → 2 → 3`。第二个二维码返回 `HEAD2TAIL`，主控把字符 `2`（`0x32`）减去 `0x20`，把结果 `0x12` 写入 [放球顺序表的第 6 项](firmware/chassis/Task/walk_task.c#L534)。如果 [槽位表](firmware/chassis/Task/put_task.c#L55) 里第 4 号槽存着这颗球，转盘就把它送到夹爪下，由机械臂放入底层。图中三列按停车顺序排列。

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

[查看工程指南](docs/guide.zh-CN.md)，了解 Keil 环境、串口引脚、通信示例和复现实机所需的硬件资料。

在仓库根目录执行以下检查。第一条只需要 Python 3，`--test` 还需要本机 C99 编译器，`--compile` 需要 Arm GNU Toolchain 和 Newlib。

```bash
python3 tools/check.py
python3 tools/check.py --test
python3 tools/check.py --compile
```

交叉编译检查按两套 Keil 工程的清单生成 C 目标文件，不汇编启动文件、不链接或烧录。视频记录的是原机器人运行时的表现。

<p align="center"><a href="README.md">English</a> · <a href="docs/guide.zh-CN.md">工程与接口指南</a></p>
