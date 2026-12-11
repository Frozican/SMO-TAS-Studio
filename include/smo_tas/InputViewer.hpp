#pragma once
#include "smo_tas/InputFrame.hpp"
#include "smo_tas/Overlay.hpp"
namespace smo::tas {
// Passive controller display. It never modifies or consumes game input.
class InputViewer {
public:
 void setVisible(bool visible) noexcept { visible_=visible; }
 [[nodiscard]] bool visible() const noexcept { return visible_; }
 void draw(OverlayCanvas& canvas, OverlayViewport viewport, const InputFrame& input) const;
private:
 bool visible_{true};
};
}
