#pragma once
#include "smo_tas/Playback.hpp"
#include "smo_tas/Project.hpp"
#include "smo_tas/Recorder.hpp"
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>
namespace smo::tas {
struct OverlayViewport { float width{0.0F}; float height{0.0F}; };
struct TouchInput { float x{0.0F}; float y{0.0F}; bool justPressed{false}; };
struct OverlayRect { float x{0.0F}; float y{0.0F}; float width{0.0F}; float height{0.0F}; };
class OverlayCanvas {
public:
 virtual ~OverlayCanvas() = default;
 virtual void fill(const OverlayRect&, std::uint32_t rgba) = 0;
 virtual void outline(const OverlayRect&, std::uint32_t rgba, float thickness) = 0;
 virtual void label(float x, float y, std::string_view value, float scale, std::uint32_t rgba) = 0;
};
// The game adapter supplies a verified renderer and touch-event source.
class Overlay {
public:
 void setVisible(bool visible) noexcept { visible_=visible; }
 [[nodiscard]] bool visible() const noexcept { return visible_; }
 [[nodiscard]] std::size_t selectedFrame() const noexcept { return selectedFrame_; }
 [[nodiscard]] bool playbackActive() const noexcept { return playing_; }
 void handleTouch(const TouchInput&, OverlayViewport, Project&, Recorder&, Playback&);
 void draw(OverlayCanvas&, OverlayViewport, const Project&, const Recorder&) const;
 bool recordSample(Recorder&, Timeline&, const InputFrame&);
 [[nodiscard]] std::optional<InputFrame> consumePlaybackFrame(Playback&);
private:
 [[nodiscard]] static bool contains(const OverlayRect&, float x, float y) noexcept;
 bool visible_{true};
 bool playing_{false};
 std::size_t selectedFrame_{0};
};
}
