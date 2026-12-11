#include "pe/Menu/InputDisplay.h"
#include "al/Library/Controller/JoyPadUtil.h"
#include "imgui.h"
#include "pe/Menu/UserConfig.h"
#include <algorithm>
#include <cmath>

namespace pe {
namespace {
constexpr ImU32 kPanel = IM_COL32(10, 14, 22, 190);
constexpr ImU32 kIdle = IM_COL32(55, 66, 82, 235);
constexpr ImU32 kPressed = IM_COL32(34, 190, 151, 255);
constexpr ImU32 kText = IM_COL32(245, 248, 252, 255);
constexpr ImU32 kMuted = IM_COL32(145, 158, 177, 255);
constexpr ImU32 kRing = IM_COL32(145, 158, 177, 220);

void pill(ImDrawList* draw, ImVec2 center, const char* text, bool pressed,
          float width = 32.0f, float height = 20.0f)
{
    const ImVec2 half(width * 0.5f, height * 0.5f);
    draw->AddRectFilled({center.x - half.x, center.y - half.y},
                        {center.x + half.x, center.y + half.y},
                        pressed ? kPressed : kIdle, height * 0.45f);
    const ImVec2 size = ImGui::CalcTextSize(text);
    draw->AddText({center.x - size.x * 0.5f, center.y - size.y * 0.5f},
                  kText, text);
}

void dot(ImDrawList* draw, ImVec2 center, const char* text, bool pressed,
         float radius = 11.0f)
{
    draw->AddCircleFilled(center, radius, pressed ? kPressed : kIdle, 20);
    const ImVec2 size = ImGui::CalcTextSize(text);
    draw->AddText({center.x - size.x * 0.5f, center.y - size.y * 0.5f},
                  kText, text);
}

void stick(ImDrawList* draw, ImVec2 center, const sead::Vector2f& value,
           bool pressed, float radius)
{
    draw->AddCircle(center, radius, kRing, 32, 2.0f);
    const float x = std::clamp(value.x, -1.0f, 1.0f);
    const float y = std::clamp(value.y, -1.0f, 1.0f);
    const ImVec2 knob(center.x + x * radius * 0.68f,
                      center.y - y * radius * 0.68f);
    draw->AddCircleFilled(knob, 7.0f, pressed ? kPressed : kText, 20);
}
}

void InputDisplay::draw()
{
    if (!getConfig()->mInputDisplayEnabled)
        return;

    ImGuiIO& io = ImGui::GetIO();
    const float scale = std::clamp(io.DisplaySize.x / 1600.0f, 0.65f, 1.0f);
    const float width = 360.0f * scale;
    const float height = 166.0f * scale;
    const float margin = 14.0f * scale;
    const ImVec2 origin(io.DisplaySize.x - width - margin,
                        io.DisplaySize.y - height - margin);
    const auto p = [&](float x, float y) {
        return ImVec2(origin.x + x * scale, origin.y + y * scale);
    };
    ImDrawList* draw = ImGui::GetForegroundDrawList();
    draw->AddRectFilled(origin, {origin.x + width, origin.y + height},
                        kPanel, 12.0f * scale);

    const sead::Vector2f& left = al::getLeftStick(-1);
    const sead::Vector2f& right = al::getRightStick(-1);

    // Shoulder buttons
    pill(draw, p(28, 20), "ZL", al::isPadHoldZL(-1), 38 * scale, 20 * scale);
    pill(draw, p(76, 20), "L", al::isPadHoldL(-1), 30 * scale, 20 * scale);
    pill(draw, p(284, 20), "R", al::isPadHoldR(-1), 30 * scale, 20 * scale);
    pill(draw, p(332, 20), "ZR", al::isPadHoldZR(-1), 38 * scale, 20 * scale);

    // Minus / plus
    pill(draw, p(151, 20), "−", al::isPadHoldMinus(-1), 25 * scale, 18 * scale);
    pill(draw, p(209, 20), "+", al::isPadHoldPlus(-1), 25 * scale, 18 * scale);

    // D-pad
    dot(draw, p(48, 77), "↑", al::isPadHoldUp(-1), 10 * scale);
    dot(draw, p(48, 119), "↓", al::isPadHoldDown(-1), 10 * scale);
    dot(draw, p(27, 98), "←", al::isPadHoldLeft(-1), 10 * scale);
    dot(draw, p(69, 98), "→", al::isPadHoldRight(-1), 10 * scale);

    // Both analog sticks
    stick(draw, p(133, 100), left, al::isPadHoldPressLeftStick(-1), 25 * scale);
    stick(draw, p(225, 100), right, al::isPadHoldPressRightStick(-1), 25 * scale);

    // Face buttons
    dot(draw, p(306, 73), "X", al::isPadHoldX(-1), 11 * scale);
    dot(draw, p(306, 115), "B", al::isPadHoldB(-1), 11 * scale);
    dot(draw, p(285, 94), "Y", al::isPadHoldY(-1), 11 * scale);
    dot(draw, p(327, 94), "A", al::isPadHoldA(-1), 11 * scale);

    draw->AddText(p(12, 146), kMuted, "INPUT");
}
} // namespace pe
