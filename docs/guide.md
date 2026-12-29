[← Project home](../README.md)　·　**English** ｜ [简体中文](guide.zh-CN.md)

# Build and interface guide

Start in [main.c](../firmware/chassis/Core/Src/main.c#L86). After initializing the motors, carousel, timers and serial links, the controller waits in [`blue_or_red()`](../firmware/chassis/Task/walk_task.c#L32). A high level on PD14 selects the [red route](../firmware/chassis/Task/walk_task.c#L453). PD15 selects the [blue route](../firmware/chassis/Task/walk_task.c#L567). Each route has its own calibrated travel distances and delays.

## Open the two projects

Build each board separately. The project files record **Keil MDK-ARM 5.32**, **Arm Compiler 5.06 update 7 (build 960)** and **STM32CubeMX 6.3.0**.

- **STM32F750V8Tx · Main controller** — [Keil project](../firmware/chassis/MDK-ARM/chassis.uvprojx) · [CubeMX settings](../firmware/chassis/chassis.ioc)<br>
  STM32F7xx_DFP 2.14.1 · FW_F7 1.16.1
- **STM32F401CCUx · Sensor board** — [Keil project](../firmware/expand_board_f401/MDK-ARM/expand_board_f401.uvprojx) · [CubeMX settings](../firmware/expand_board_f401/expand_board_f401.ioc)<br>
  STM32F4xx_DFP 2.15.0 · FW_F4 1.26.2

1. Install the matching device packs in µVision and select Arm Compiler 5. Open each `.uvprojx` and choose **Rebuild**. Both projects include HAL, CMSIS and startup files.
2. Use UTF-8 for Chinese comments. On the main board, `Driver/` contains project-specific motor, encoder and timer code. The plural `Drivers/` directory contains vendor libraries.
3. Open the `.ioc` files only when changing peripherals. Save your changes before regenerating code and check the interrupt handlers afterward. The controller already implements [the TIM6 interrupt](../firmware/chassis/Driver/time_cnt.c#L18). A second definition in a generated interrupt file would break the build.

## Trace a pick and place

- **Drive.** [TIM6](../firmware/chassis/Core/Src/tim.c#L336) ticks every 10 ms with the configured clock. The [motion controller](../firmware/chassis/Module/motor.c#L65) maps translation and yaw to four wheel targets. Each wheel uses encoder feedback and [incremental PID](../firmware/chassis/Math/pid.c#L64). When line following is enabled, the controller computes a correction every other tick.
- **Pick.** The [stepped platform routine](../firmware/chassis/Task/catch_task.c#L33) combines visual feedback and a height sensor to select the arm motion. The [rotating disc routine](../firmware/chassis/Task/catch_task.c#L302) waits for separate target and grasp confirmations. Two optical gates count positions as [`span()`](../firmware/chassis/Task/turntable_task.c#L18) turns the 12-slot onboard carousel in the shorter direction.
- **Place.** The [reader](../firmware/chassis/Module/ats522.c#L238) returns the first byte of the tag data block. The controller stores it in `IDLocation[slot]`. [Relocation](../firmware/chassis/Task/stack_transfer.c#L54) moves existing items to column four. Scanning along the rack updates the bottom shelf targets at indices 2, 5 and 8 of `putBallOrder`. If the scan count differs from three at the boundary, the controller uses `0x13 / 0x12 / 0x11`. It then [fills each column from top to bottom](../firmware/chassis/Task/put_task.c#L188).

## Serial links

Pins are listed as TX / RX on the main board. All links use 8N1. Check the [F750](../firmware/chassis/Core/Src/usart.c) and [F401](../firmware/expand_board_f401/Core/Src/usart.c) configurations for the full setup.

| Port | Pins | Baud | Device |
| --- | --- | ---: | --- |
| USART1 | PA9 / PA10 | 9600 | [LSC servo controller](../firmware/chassis/Module/lsc.c) |
| USART2 | PD5 / PD6 | 115200 | F401 USART2 (PA2 / PA3), line sensors |
| UART4 | PC10 / PC11 | 9600 | [QR scanner](../firmware/chassis/Module/qrcode.c) |
| UART5 | PC12 / PD2 | 115200 | [IMU](../firmware/chassis/Module/imu.c), reception disabled in this route |
| UART7 | PE8 / PE7 | 115200 | [OpenMV](../firmware/chassis/Module/openmv.c) UART3 |
| UART8 | PE1 / PE0 | 9600 | [ATS522 reader](../firmware/chassis/Module/ats522.c) |

### Sample frames

- **Line sensors.** In `55 55 81 00 18 88`, the three data bytes represent front, rear and side. Front channels 1 and 8 are active, the rear is clear and side channels 4 and 5 are active. The [F401](../firmware/expand_board_f401/Task/usart_task.c#L18) appends a line break after the frame. The [F750](../firmware/chassis/Module/trackboard.c#L34) reads the first six bytes.
- **Vision.** `2C 12 01 03 5B` requests a stepped-platform search. `2C 12 02 01 5B` reports a target and `2C 12 02 02 5B` reports completion. The third byte distinguishes commands from status frames.
- **QR.** The scanner sends ASCII `HEADnTAIL` with a digit from 1 to 3. The [route handler](../firmware/chassis/Task/walk_task.c#L519) ignores consecutive duplicate values.

The receivers expect a frame at the start of a DMA buffer. Check frame spacing during integration. The code does not reassemble arbitrary partial or concatenated frames.

## Checks and hardware requirements

Run these commands at the repository root. The Python checker uses only the standard library.

```bash
python3 tools/check.py
python3 tools/check.py --test
python3 tools/check.py --compile
```

- The default check resolves both Keil file lists and include paths, then parses the OpenMV examples without operating the servos.
- `--test` uses a native C99 compiler (`cc` by default, configurable with `CC`). The [tests](../tests/serial.c) compile the actual serial modules against a simulated HAL. They cover 256 sensor bit patterns, 11 vision commands, short frames and malformed reader responses.
- `--compile` requires `arm-none-eabi-gcc` and Newlib headers. It builds 50 C objects for the main board and 24 for the expansion board, then removes the temporary output. Use the target toolchain for assembly, linking and board validation.

**Before reproducing the run**, check the [stepped](../vision/openmv/stepped_platform.py) and [strip](../vision/openmv/strip_platform.py) platform examples. Both default to blue, move servos at startup and leave `uart_receive()` disabled in the main loop. They cover only a subset of the controller commands. A complete run needs matching vision firmware, calibrated color thresholds, servo angles and verified delay units. The LSC code sends motion IDs. The trajectories stored on the external controller are absent from this repository.

Startup enables the motors, and several operations wait indefinitely for sensor or serial feedback. Start with motor power disconnected or the wheels raised. Keep the arm clear and provide an independent power cutoff.
