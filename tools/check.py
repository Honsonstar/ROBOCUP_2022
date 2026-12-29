"""Check the Keil projects and OpenMV examples without connecting hardware."""

import argparse
import ast
import os
from pathlib import Path
import subprocess
import tempfile
import xml.etree.ElementTree as ET


ROOT = Path(__file__).resolve().parents[1]
BOARDS = {"chassis": "cortex-m7", "expand_board_f401": "cortex-m4"}


def check_board(name, cpu, compile_objects):
    board = ROOT / "firmware" / name
    project = board / "MDK-ARM" / (name + ".uvprojx")
    target = ET.parse(project).find("Targets/Target")
    controls = target.find("TargetOption/TargetArmAds/Cads/VariousControls")

    def resolve(value):
        path = (project.parent / value.strip().replace("\\", "/")).resolve()
        if board not in path.parents or not path.exists():
            raise ValueError(f"{project.name}: invalid project path {value!r}")
        return path

    includes = [resolve(x) for x in controls.findtext("IncludePath").split(";")]
    defines = [x.strip() for x in controls.findtext("Define").split(",")]
    files = [resolve(node.text) for node in target.findall("Groups/Group/Files/File/FilePath")]
    sources = [path for path in files if path.suffix == ".c"]
    if not sources or not any(p.suffix.lower() == ".s" for p in files):
        raise ValueError(f"{project.name}: missing C sources or startup assembly")
    if len(sources) != len(set(sources)):
        raise ValueError(f"{project.name}: duplicate C source")
    if compile_objects:
        flags = [
            "arm-none-eabi-gcc",
            "-std=gnu99",
            "-mcpu=" + cpu,
            "-mthumb",
            "-mfpu=fpv4-sp-d16",
            "-mfloat-abi=hard",
            "-Os",
            "-Werror=implicit-function-declaration",
            *["-I" + str(p) for p in includes],
            *["-D" + d for d in defines],
        ]
        with tempfile.TemporaryDirectory() as output:
            for index, src in enumerate(sources):
                obj = Path(output) / f"{index}.o"
                subprocess.run([*flags, "-c", str(src), "-o", str(obj)], check=True)
    result = "compiled" if compile_objects else "resolved"
    print(f"{name}: {len(sources)} C sources {result}, {len(includes)} include paths")


def test_serial():
    """Compile the actual protocol implementations with a small host HAL stub."""
    with tempfile.TemporaryDirectory() as output:
        binary = Path(output) / "serial-test"
        subprocess.run(
            [
                os.environ.get("CC", "cc"),
                "-std=c99",
                "-Wall",
                "-Wextra",
                "-Itests/hal",
                "-Ifirmware/chassis/Module",
                "-Ifirmware/chassis/Driver",
                "-Ifirmware/expand_board_f401/Task",
                "tests/serial.c",
                "firmware/expand_board_f401/Task/usart_task.c",
                *[
                    f"firmware/chassis/Module/{name}.c"
                    for name in ("trackboard", "openmv", "qrcode", "ats522")
                ],
                "-o",
                str(binary),
            ],
            check=True,
            cwd=ROOT,
        )
        subprocess.run([str(binary)], check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--compile",
        action="store_true",
        help="cross-compile the C files with arm-none-eabi-gcc (no link or flash)",
    )
    parser.add_argument(
        "--test", action="store_true", help="run serial tests using a native C99 compiler"
    )
    args = parser.parse_args()
    for name, cpu in BOARDS.items():
        check_board(name, cpu, args.compile)
    for script in ("stepped_platform.py", "strip_platform.py"):
        path = ROOT / "vision" / "openmv" / script
        ast.parse(path.read_text(encoding="utf-8"), filename=str(path))
        print(f"{script}: syntax OK")
    if args.test:
        test_serial()


if __name__ == "__main__":
    main()
