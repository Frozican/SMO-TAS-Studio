#pragma once
#include "smo_tas/Timeline.hpp"
#include <cstddef>
namespace smo::tas {
class Playback {
public:
 void load(const Timeline& timeline) noexcept;
 void unload() noexcept;
 [[nodiscard]] bool loaded() const noexcept { return timeline_!=nullptr; }
 [[nodiscard]] bool finished() const noexcept;
 [[nodiscard]] std::size_t frame() const noexcept { return frame_; }
 [[nodiscard]] const InputFrame* current() const noexcept;
 bool stepForward() noexcept;
 bool stepBackward() noexcept;
 void seek(std::size_t frame) noexcept;
private:
 const Timeline* timeline_{nullptr};
 std::size_t frame_{0};
};
}
