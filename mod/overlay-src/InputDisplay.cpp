#include "pe/Menu/InputDisplay.h"
#include "al/Library/Controller/JoyPadUtil.h"
#include "imgui.h"
#include <algorithm>
#include <cmath>

namespace pe {
namespace {
constexpr ImU32 kShell = IM_COL32(45, 45, 45, 245);
constexpr ImU32 kShellEdge = IM_COL32(20, 20, 20, 255);
constexpr ImU32 kShellHighlight = IM_COL32(91, 91, 91, 255);
constexpr ImU32 kIdle = IM_COL32(153, 153, 153, 255);
constexpr ImU32 kPressed = IM_COL32(77, 77, 77, 255);
constexpr ImU32 kTextIdle = IM_COL32(55, 55, 55, 255);
constexpr ImU32 kTextPressed = IM_COL32(220, 220, 220, 255);
constexpr ImU32 kStickIdle = IM_COL32(193, 193, 193, 255);
constexpr ImU32 kStickActive = IM_COL32(193, 193, 103, 255);
constexpr ImU32 kWell = IM_COL32(27, 27, 27, 255);
using InputCallback = bool (*)(int);

ImVec2 point(const ImVec2& origin, float x, float y, float scale)
{
    return {origin.x + x * scale, origin.y + y * scale};
}

void label(ImDrawList* draw, ImVec2 center, const char* text, ImU32 color,
           float scale)
{
    const ImVec2 size = ImGui::CalcTextSize(text);
    draw->AddText({center.x - size.x * scale * 0.5f,
                   center.y - size.y * scale * 0.5f}, color, text);
}

void faceButton(ImDrawList* draw, const ImVec2& origin, float x, float y,
                const char* text, InputCallback input, float scale)
{
    const bool pressed = input(-1);
    const ImVec2 center = point(origin, x, y, scale);
    const float radius = 19.5f * scale;
    draw->AddCircleFilled(center, radius + 1.5f * scale, kShellEdge, 28);
    draw->AddCircleFilled(center, radius, pressed ? kPressed : kIdle, 28);
    label(draw, center, text, pressed ? kTextPressed : kTextIdle, scale);
}

void dpadButton(ImDrawList* draw, const ImVec2& origin, float x, float y,
                const char* direction, InputCallback input, float scale)
{
    const bool pressed = input(-1);
    const ImVec2 center = point(origin, x, y, scale);
    const float half = 13.3f * scale;
    draw->AddRectFilled({center.x - half, center.y - half},
                        {center.x + half, center.y + half},
                        pressed ? kPressed : kIdle, 3.5f * scale);
    label(draw, center, direction, pressed ? kTextPressed : kTextIdle, scale);
}

void pill(ImDrawList* draw, const ImVec2& origin, float x, float y,
          float width, float height, const char* text,
          InputCallback input, float scale)
{
    const bool pressed = input(-1);
    const ImVec2 center = point(origin, x, y, scale);
    const ImVec2 half(width * 0.5f * scale, height * 0.5f * scale);
    draw->AddRectFilled({center.x - half.x, center.y - half.y},
                        {center.x + half.x, center.y + half.y},
                        pressed ? kPressed : kIdle, height * 0.42f * scale);
    label(draw, center, text, pressed ? kTextPressed : kTextIdle, scale);
}

void stick(ImDrawList* draw, const ImVec2& origin,
           float x, float y, const sead::Vector2f& value,
           bool clicked, float scale)
{
    const ImVec2 center = point(origin, x, y, scale);
    const float radius = 32.5f * scale;
    const float vx = std::clamp(value.x, -1.0f, 1.0f);
    const float vy = std::clamp(value.y, -1.0f, 1.0f);
    const bool moving = std::fabs(vx) > 0.015f || std::fabs(vy) > 0.015f;
    draw->AddCircleFilled(center, radius + 2.0f * scale, kShellEdge, 36);
    draw->AddCircleFilled(center, radius, kWell, 36);
    draw->AddCircle(center, radius - 5.0f * scale, kShellHighlight,
                    36, 2.0f * scale);
    if (moving || clicked) {
        const ImVec2 cap(center.x + vx * radius * 0.62f,
                         center.y - vy * radius * 0.62f);
        draw->AddCircleFilled(cap, 23.5f * scale, kStickActive, 36);
        draw->AddCircle(cap, 23.5f * scale, kStickIdle, 36, 1.2f * scale);
    } else {
        draw->AddCircleFilled(center, 15.0f * scale, kStickIdle, 28);
    }
}

void drawShell(ImDrawList* draw, const ImVec2& origin, float scale)
{
    const ImVec2 a = point(origin, 0, 31, scale);
    const ImVec2 b = point(origin, 550, 418, scale);
    const float rounding = 132.0f * scale;
    draw->AddRectFilled({a.x + 3.0f * scale, a.y + 5.0f * scale},
                        {b.x + 3.0f * scale, b.y + 5.0f * scale},
                        IM_COL32(0, 0, 0, 120), rounding);
    draw->AddRectFilled(a, b, kShell, rounding);
    draw->AddRect(a, b, kShellEdge, rounding, 0, 2.0f * scale);
    draw->AddRectFilled(point(origin, 190, 0, scale),
                        point(origin, 260, 25, scale),
                        kShellHighlight, 10.0f * scale);
    draw->AddRectFilled(point(origin, 290, 0, scale),
                        point(origin, 360, 25, scale),
                        kShellHighlight, 10.0f * scale);
}
} // namespace

void drawInputViewer()
{
    ImGuiIO& io = ImGui::GetIO();
    if (io.DisplaySize.x <= 0.0f || io.DisplaySize.y <= 0.0f)
        return;
    const float scale = std::clamp(
        std::min(io.DisplaySize.x / 1600.0f, io.DisplaySize.y / 900.0f),
        0.55f, 0.82f);
    constexpr float baseWidth = 550.0f;
    constexpr float baseHeight = 420.0f;
    const float margin = 16.0f * scale;
    const ImVec2 origin(io.DisplaySize.x - baseWidth * scale - margin,
                        io.DisplaySize.y - baseHeight * scale - margin);
    ImDrawList* draw = ImGui::GetForegroundDrawList();
    drawShell(draw, origin, scale);

    pill(draw, origin, 223.7f, 12.5f, 60.0f, 24.0f, "ZL",
         al::isPadHoldZL, scale);
    pill(draw, origin, 323.1f, 12.5f, 60.0f, 24.0f, "ZR",
         al::isPadHoldZR, scale);
    pill(draw, origin, 174.0f, 34.0f, 116.0f, 20.0f, "L",
         al::isPadHoldL, scale);
    pill(draw, origin, 376.0f, 34.0f, 116.0f, 20.0f, "R",
         al::isPadHoldR, scale);

    faceButton(draw, origin, 207.0f, 93.0f, "−",
               al::isPadHoldMinus, scale);
    faceButton(draw, origin, 342.0f, 93.0f, "+",
               al::isPadHoldPlus, scale);

    dpadButton(draw, origin, 191.0f, 184.0f, "↑",
               al::isPadHoldUp, scale);
    dpadButton(draw, origin, 191.0f, 237.0f, "↓",
               al::isPadHoldDown, scale);
    dpadButton(draw, origin, 165.0f, 210.0f, "←",
               al::isPadHoldLeft, scale);
    dpadButton(draw, origin, 218.0f, 210.0f, "→",
               al::isPadHoldRight, scale);

    const sead::Vector2f left = al::getLeftStick(-1);
    const sead::Vector2f right = al::getRightStick(-1);
    stick(draw, origin, 124.0f, 133.0f, left,
          al::isPadHoldPressLeftStick(-1), scale);
    stick(draw, origin, 345.0f, 208.0f, right,
          al::isPadHoldPressRightStick(-1), scale);

    faceButton(draw, origin, 419.0f, 167.0f, "A",
               al::isPadHoldA, scale);
    faceButton(draw, origin, 462.0f, 131.0f, "B",
               al::isPadHoldB, scale);
    faceButton(draw, origin, 377.0f, 130.0f, "X",
               al::isPadHoldX, scale);
    faceButton(draw, origin, 419.0f, 94.0f, "Y",
               al::isPadHoldY, scale);
}

void InputDisplay::draw()
{
    drawInputViewer();
}
} // namespace pe
