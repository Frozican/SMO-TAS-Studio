#include "smo_tas/InputViewer.hpp"
#include <cassert>
#include <cstdint>
#include <string_view>
#include <vector>
using namespace smo::tas;
class CaptureCanvas final : public OverlayCanvas {
public:
 void fill(const OverlayRect& r,std::uint32_t color) override { rects.push_back(r); colors.push_back(color); }
 void outline(const OverlayRect&,std::uint32_t,float) override {}
 void label(float,float,std::string_view,float,std::uint32_t) override {}
 std::vector<OverlayRect> rects;
 std::vector<std::uint32_t> colors;
};
int main() {
 InputViewer viewer;
 InputFrame input{};
 input.set(Button::A,true);
 input.set(Button::Up,true);
 input.left={16384,-16384};
 CaptureCanvas canvas;
 viewer.draw(canvas,{720.0F,480.0F},input);
 assert(!canvas.rects.empty());
 const auto& panel=canvas.rects.front();
 assert(panel.x>400.0F && panel.y>200.0F);
 assert(panel.x+panel.width<=720.0F && panel.y+panel.height<=480.0F);
 bool active=false;
 for(auto color:canvas.colors) if(color==0xFF25A88FU) active=true;
 assert(active);
 viewer.setVisible(false);
 CaptureCanvas hidden;
 viewer.draw(hidden,{720.0F,480.0F},input);
 assert(hidden.rects.empty());
 return 0;
}
