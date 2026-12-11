#include "al/Library/Memory/MemorySystem.h"
#include "al/Library/Sequence/Sequence.h"
#include "diag/assert.hpp"
#include "heap/seadExpHeap.h"
#include "heap/seadHeapMgr.h"
#include "hook/trampoline.hpp"
#include "pe/Menu/Menu.h"
#include "pe/Util/Offsets.h"
#include "program/imgui_nvn.h"

class HakoniwaSequence;

HOOK_DEFINE_TRAMPOLINE(HakoniwaSequenceInit) {
    static void Callback(HakoniwaSequence* self, const al::SequenceInitInfo& info);
};

void HakoniwaSequenceInit::Callback(HakoniwaSequence* self,
                                    const al::SequenceInitInfo& info)
{
    Orig(self, info);
    pe::getMenuHeap() = sead::ExpHeap::create(
        1024 * 1024, "InputViewerHeap", al::getSequenceHeap(), 8,
        sead::ExpHeap::cHeapDirection_Forward, false);
    sead::ScopedCurrentHeapSetter heap(pe::getMenuHeap());
    pe::Menu::createInstance(nullptr);
}

HOOK_DEFINE_TRAMPOLINE(HakoniwaSequenceUpdate) {
    static void Callback(HakoniwaSequence* self);
};

void HakoniwaSequenceUpdate::Callback(HakoniwaSequence* self)
{
    Orig(self);
    sead::ScopedCurrentHeapSetter heap(pe::getMenuHeap());
    auto* menu = pe::Menu::instance();
    if (menu) {
        auto* scene = *reinterpret_cast<al::Scene**>(
            reinterpret_cast<unsigned char*>(self) + 0xb0);
        menu->update(scene);
    }
}

static void drawInputViewer()
{
    sead::ScopedCurrentHeapSetter heap(pe::getMenuHeap());
    if (auto* menu = pe::Menu::instance())
        menu->draw();
}

extern "C" void exl_main(void*, void*)
{
    exl::hook::Initialize();
    HakoniwaSequenceInit::InstallAtOffset(
        pe::offsets::HakoniwaSequenceInitHookLocation);
    HakoniwaSequenceUpdate::InstallAtOffset(
        pe::offsets::HakoniwaSequenceUpdate);
    nvnImGui::InstallHooks();
    nvnImGui::addDrawFunc(drawInputViewer);
}

extern "C" NORETURN void exl_exception_entry()
{
    EXL_ABORT(0x420);
}
