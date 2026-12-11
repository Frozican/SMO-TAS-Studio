#!/usr/bin/env python3
"""Apply the standalone input viewer without changing Practice Mod menu startup."""
from pathlib import Path
import shutil

ROOT = Path(__file__).resolve().parents[1]
VENDOR = ROOT / "vendor" / "smo-practice-2"
OVERLAY = ROOT / "mod" / "overlay-src"

if not (VENDOR / "CMakeLists.txt").is_file():
    raise SystemExit("Missing smo-practice-2 submodule; clone with --recursive.")

shutil.copy2(OVERLAY / "InputDisplay.cpp",
             VENDOR / "src/program/pe/Menu/InputDisplay.cpp")
shutil.copy2(OVERLAY / "main.cpp", VENDOR / "src/program/main.cpp")

print("Applied standalone bottom-right input viewer; game sequence hooks are disabled.")
