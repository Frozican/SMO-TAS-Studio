#!/usr/bin/env python3
"""Apply the small, viewer-only overlay to the pinned smo-practice-2 base."""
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

menu_path = VENDOR / "src/program/pe/Menu/Menu.cpp"
menu = menu_path.read_text(encoding="utf-8")

menu, n_ctor = re.subn(
    r"Menu::Menu\(\)\s*\{.*?\n\}\n\nvoid Menu::update",
    """Menu::Menu()
{
    getConfig() = new UserConfig;
    mComponents.allocBuffer(1, nullptr);
    mComponents.pushBack(new InputDisplay);
}

void Menu::update""",
    menu, count=1, flags=re.S)
if n_ctor != 1:
    raise SystemExit("Could not isolate Menu constructor; upstream source changed.")

menu, n_update = re.subn(
    r"void Menu::update\(al::Scene\* scene\)\s*\{.*?\n\}\n\nvoid Menu::draw",
    """void Menu::update(al::Scene* scene)
{
    mScene = scene;
}

void Menu::draw""",
    menu, count=1, flags=re.S)
if n_update != 1:
    raise SystemExit("Could not isolate Menu::update; upstream source changed.")

menu, n_draw = re.subn(
    r"void Menu::draw\(\)\s*\{.*?\n\}\n\nvoid Menu::drawExpandedCategory",
    """void Menu::draw()
{
    for (int i = 0; i < mComponents.size(); ++i) {
        if (auto* component = mComponents[i])
            component->draw();
    }
}

void Menu::drawExpandedCategory""",
    menu, count=1, flags=re.S)
if n_draw != 1:
    raise SystemExit("Could not isolate Menu::draw; upstream source changed.")

menu_path.write_text(menu, encoding="utf-8")
print("Applied minimal bottom-right input-viewer overlay.")
