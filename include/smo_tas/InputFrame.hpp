#pragma once
#include <cstdint>
namespace smo::tas {
enum class Button : std::uint32_t {
 A=1u<<0, B=1u<<1, X=1u<<2, Y=1u<<3, L=1u<<4, R=1u<<5,
 ZL=1u<<6, ZR=1u<<7, Plus=1u<<8, Minus=1u<<9, Up=1u<<10,
 Down=1u<<11, Left=1u<<12, Right=1u<<13, LStick=1u<<14, RStick=1u<<15
};
struct StickState { std::int16_t x{0}; std::int16_t y{0}; };
struct MotionState { std::int16_t x{0}; std::int16_t y{0}; std::int16_t z{0}; };
struct InputFrame {
 std::uint32_t buttons{0};
 StickState left{};
 StickState right{};
 MotionState motion{};
 [[nodiscard]] bool pressed(Button button) const noexcept {
  return (buttons & static_cast<std::uint32_t>(button)) != 0;
 }
 void set(Button button, bool down) noexcept {
  const auto mask=static_cast<std::uint32_t>(button);
  buttons=down ? (buttons|mask) : (buttons&~mask);
 }
 friend bool operator==(const InputFrame&, const InputFrame&) = default;
};
}
