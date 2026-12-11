#!/usr/bin/env python3
"""Apply the standalone input viewer without changing Practice Mod menu startup."""
from pathlib import Path
import re
import shutil

ROOT = Path(__file__).resolve().parents[1]
VENDOR = ROOT / "vendor" / "smo-practice-2"
OVERLAY = ROOT / "mod" / "overlay-src"

if not (VENDOR / "CMakeLists.txt").is_file():
    raise SystemExit("Missing smo-practice-2 submodule; clone with --recursive.")

shutil.copy2(OVERLAY / "InputDisplay.cpp",
             VENDOR / "src/program/pe/Menu/InputDisplay.cpp")
shutil.copy2(OVERLAY / "main.cpp", VENDOR / "src/program/main.cpp")

# The viewer only needs NVN presentation. The upstream InstallHooks() also
# installs five controller-state replacement hooks used by Practice Mode's
# input-blocking feature; they are unrelated and can destabilize startup in
# hosts that provide a different HID implementation.
imgui_nvn = VENDOR / "src/program/imgui_nvn.cpp"
source = imgui_nvn.read_text(encoding="utf-8")
pattern = r"void nvnImGui::InstallHooks\(\)\s*\{.*?\n\}"
replacement = """void nvnImGui::InstallHooks()
{
    NvnBootstrapHook::InstallAtSymbol("nvnBootstrapLoader");
}"""
source, count = re.subn(pattern, replacement, source, count=1, flags=re.S)
if count != 1:
    raise SystemExit("Could not isolate NVN hook from upstream HID hooks.")
imgui_nvn.write_text(source, encoding="utf-8")

print("Applied bottom-right input viewer with NVN presentation hook only; HID and game sequence hooks are disabled.")
