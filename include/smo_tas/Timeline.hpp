#pragma once
#include "smo_tas/InputFrame.hpp"
#include <cstddef>
#include <span>
#include <vector>
namespace smo::tas {
class Timeline {
public:
 [[nodiscard]] std::size_t size() const noexcept { return frames_.size(); }
 [[nodiscard]] bool empty() const noexcept { return frames_.empty(); }
 [[nodiscard]] const InputFrame* at(std::size_t frame) const noexcept;
 [[nodiscard]] std::span<const InputFrame> frames() const noexcept { return frames_; }
 void append(const InputFrame& input);
 bool set(std::size_t frame, const InputFrame& input);
 bool insert(std::size_t frame, const InputFrame& input);
 bool erase(std::size_t frame);
 std::size_t eraseRange(std::size_t first, std::size_t count);
 void clear() noexcept { frames_.clear(); }
private:
 std::vector<InputFrame> frames_;
};
}
