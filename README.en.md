<p align="center"><a href="README.md">简体中文</a>　｜　<strong>English</strong></p>

![Warehouse Sorting Robot · National Second Prize in both 2022 and 2023](docs/media/cover-en.png)

<p align="center"><a href="docs/media/robot.mp4?raw=1"><b>▶ Full run · 03:54</b></a>　 · 　<a href="#from-footage-to-firmware">Code guide</a>　 · 　<a href="#awards">Awards</a></p>

**How does a red ball find its shelf?** The robot collects balls from a stepped platform and a rotating disc. Each ball goes into a slot on a 12-position carousel. An RFID reader identifies the ball, and the controller records its slot. At the rack, the robot reads QR codes, selects the matching ball and moves it to the target shelf.

<p align="center"><a href="docs/media/robot.mp4?raw=1"><img src="docs/media/demo.gif" width="560" alt="Accelerated highlights of the stepped platform, spinning disc, shelf placement and return"></a></p>

## From footage to firmware

| Time | Action | Source |
| --- | --- | --- |
| 00:09 | Home the robot and select the red or blue route | [Startup](firmware/chassis/Core/Src/main.c) · [Routes](firmware/chassis/Task/walk_task.c) |
| 00:19 | Pick a ball from the stepped platform | [Pick sequence](firmware/chassis/Task/catch_task.c) · [Vision interface](firmware/chassis/Module/openmv.c) |
| 00:50 | Transfer balls from the moving disc to the carousel | [Indexing](firmware/chassis/Task/turntable_task.c) · [RFID](firmware/chassis/Module/ats522.c) |
| 01:47 | Rearrange the rack, scan codes and place balls | [Relocation](firmware/chassis/Task/stack_transfer.c) · [Placement](firmware/chassis/Task/put_task.c) |
| 03:46 | Leave the rack and return to the starting area | [Return route](firmware/chassis/Task/walk_task.c) · [Drive control](firmware/chassis/Module/motor.c) |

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

Open each project in Keil MDK 5 with Arm Compiler 5. These checks run without hardware.

```bash
python3 tools/check.py            # Project paths and Python syntax
python3 tools/check.py --test     # Serial tests with a native C99 compiler
python3 tools/check.py --compile  # Compile C sources with ARM GCC, without linking or flashing
```
