#!/usr/bin/env python3
"""Generate build/compile_commands.json for clangd.

Run via `make cdb` (from build/), or directly with CC/CPU in the environment.
Paths are written relative to build/ to match the Makefile's own usage.
"""

import glob
import json
import os

common = [
    os.environ.get("CC", "arm-none-eabi-gcc"),
    "-mcpu=" + os.environ.get("CPU", "cortex-a7"),
    "-fpic",
    "-ffreestanding",
    "-I../src/kernel",
    "-I../include",
    "-I../include/kernel",
    "-I../include/common",
    "-I../src/common",
]

srcs = sorted(glob.glob("../src/kernel/*.c") + glob.glob("../src/common/*.c"))

entries = [
    {
        "file": src,
        "arguments": common
        + ["-c", src, "-o", "objects/" + os.path.basename(src)[:-2] + ".o"],
        "directory": os.getcwd(),
    }
    for src in srcs
]

with open("compile_commands.json", "w") as f:
    json.dump(entries, f, indent=2)

print(f"wrote {len(entries)} entries to {os.getcwd()}/compile_commands.json")
