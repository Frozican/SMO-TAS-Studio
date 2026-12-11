#include "hook/trampoline.hpp"
#include "program/imgui_nvn.h"

namespace pe {
void drawInputViewer();
}

static void drawInputViewer()
{
    pe::drawInputViewer();
}

extern "C" void exl_main(void*, void*)
{
    exl::hook::Initialize();

    // Keep the module out of the game's sequence lifecycle. The viewer is
    // rendered only from the NVN present callback used by the Practice Mod.
    nvnImGui::InstallHooks();
    nvnImGui::addDrawFunc(drawInputViewer);
}

extern "C" NORETURN void exl_exception_entry()
{
    EXL_ABORT(0x420);
}
