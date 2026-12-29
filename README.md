<p align="center"><strong>English</strong>　｜　<a href="README.zh-CN.md">简体中文</a></p>

![Warehouse Sorting Robot · National Second Prize in both 2022 and 2023](docs/media/cover-en.png)

<p align="center"><a href="docs/media/robot.mp4?raw=1"><b>▶ Demo · 03:54</b></a> &nbsp;·&nbsp; <a href="#from-footage-to-firmware">Code</a> &nbsp;·&nbsp; <a href="#awards">Awards</a></p>

**How does a red ball find its shelf?** The robot collects balls from a stepped platform and a rotating disc. Each ball goes into a slot on a 12-position carousel. An RFID reader identifies the ball, and the controller records its slot. At the rack, the robot reads QR codes, selects the matching ball and moves it to the target shelf.

<p align="center"><a href="docs/media/robot.mp4?raw=1"><img src="docs/media/demo-en.gif" width="560" alt="Accelerated highlights of the stepped platform, spinning disc, shelf placement and return"></a></p>

<p align="center"><sub>2.4× highlights · <a href="docs/media/robot.mp4?raw=1">Download the full silent MP4</a> · 12.9 MiB</sub></p>

## From footage to firmware

| Time | Action | Source |
| --- | --- | --- |
| 00:09 | Home the robot and select the red or blue route | [Startup](firmware/chassis/Core/Src/main.c#L86) · [Routes](firmware/chassis/Task/walk_task.c#L32) |
| 00:19 | Pick a ball from the stepped platform | [Pick sequence](firmware/chassis/Task/catch_task.c#L33) · [Vision interface](firmware/chassis/Module/openmv.c#L28) |
| 00:50 | Transfer balls from the moving disc to the carousel | [Indexing](firmware/chassis/Task/turntable_task.c#L18) · [RFID](firmware/chassis/Module/ats522.c#L238) |
| 01:47 | Rearrange the rack, scan codes and place balls | [Relocation](firmware/chassis/Task/stack_transfer.c#L54) · [Placement](firmware/chassis/Task/put_task.c#L188) |
| 03:46 | Leave the rack and return to the starting area | [Return route](firmware/chassis/Task/walk_task.c#L354) · [Drive control](firmware/chassis/Module/motor.c#L65) |

### Following ball `0x12`

![QR digit 2 selects tag 0x12 in carousel slot 4 for the bottom shelf at the second stop](docs/media/sorting.svg)

Suppose the robot scans `1 → 2 → 3` in that order. At the second stop, the scanner returns `HEAD2TAIL`. The controller subtracts `0x20` from ASCII `2` (`0x32`) and writes `0x12` to [entry 5 of the zero-based placement array](firmware/chassis/Task/walk_task.c#L534). If the [slot lookup](firmware/chassis/Task/put_task.c#L55) finds this tag in slot 4, the carousel turns that slot toward the gripper. The arm then places the ball on the bottom shelf. The columns above follow the order of the stops.

## Awards

China Robot Competition & RoboCup China Open · **Automatic Sorting Robot — Multi-level Warehouse**

| 2022 · Online finals | 2023 · Jinjiang, Fujian |
| :---: | :---: |
| [![2022 certificate, redacted](docs/media/2022-preview.jpg)](docs/awards/2022-redacted.png) | [![2023 certificate, redacted](docs/media/2023-preview.jpg)](docs/awards/2023-redacted.png) |
| **National Second Prize** | **National Second Prize** |

Select a certificate to open the high-resolution copy. Certificate numbers, school and team names, team members and advisors have been redacted.

## Projects and checks

- The [STM32F750 controller](firmware/chassis/MDK-ARM/chassis.uvprojx) coordinates motion, manipulation and storage.
- The [STM32F401 board](firmware/expand_board_f401/MDK-ARM/expand_board_f401.uvprojx) samples the front, rear and side line sensors.
- The [OpenMV examples](vision/openmv) test the stepped and strip platforms independently. Both leave the command receiver disabled. A full run also needs compatible vision firmware and the servo controller’s motion sequences.

See the [build and interface guide](docs/guide.md) for Keil versions, pin assignments, packet examples and hardware dependencies.

Run these checks from the repository root. Use Python 3 for the first check, a native C99 compiler for `--test` and Arm GNU Toolchain with Newlib for `--compile`.

```bash
python3 tools/check.py
python3 tools/check.py --test
python3 tools/check.py --compile
```

The compile check builds individual objects from the two Keil project lists. It does not assemble the startup code, link firmware or flash a board. The video shows the original robot in operation.

<p align="center"><a href="README.zh-CN.md">简体中文</a> · <a href="docs/guide.md">Build and interfaces</a></p>
