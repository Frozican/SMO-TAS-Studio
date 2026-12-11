#include "smo_tas/InputViewer.hpp"
#include <algorithm>
#include <array>
#include <string>
namespace smo::tas {
namespace {
constexpr std::uint32_t kPanel=0xD9141B27U;
constexpr std::uint32_t kButton=0xE82A3342U;
constexpr std::uint32_t kPressed=0xFF25A88FU;
constexpr std::uint32_t kText=0xFFF2F4F8U;
constexpr std::uint32_t kMuted=0xFF9AA5B5U;
constexpr std::uint32_t kAccent=0xFF56D6C0U;
void button(OverlayCanvas& c,float x,float y,float w,float h,std::string_view name,
            bool down) {
 const OverlayRect r{x,y,w,h};
 c.fill(r,down?kPressed:kButton);
 c.outline(r,down?kAccent:kMuted,1.0F);
 c.label(x+5.0F,y+5.0F,name,0.78F,kText);
}
float axis(std::int16_t value) {
 return std::clamp(static_cast<float>(value)/32767.0F,-1.0F,1.0F);
}
void stick(OverlayCanvas& c,float x,float y,std::string_view name,
           const StickState& value) {
 constexpr float size=54.0F;
 c.label(x,y-12.0F,name,0.72F,kMuted);
 const OverlayRect pad{x,y,size,size};
 c.fill(pad,kButton);
 c.outline(pad,kMuted,1.0F);
 const float knobX=x+size*0.5F+axis(value.x)*(size*0.36F);
 const float knobY=y+size*0.5F-axis(value.y)*(size*0.36F);
 const OverlayRect knob{knobX-5.0F,knobY-5.0F,10.0F,10.0F};
 c.fill(knob,kAccent);
 c.label(x,y+size+3.0F,
         std::to_string(value.x)+","+std::to_string(value.y),0.62F,kText);
}
}
void InputViewer::draw(OverlayCanvas& canvas,OverlayViewport vp,const InputFrame& in) const {
 if(!visible_ || vp.width<150.0F || vp.height<120.0F) return;
 constexpr float panelW=286.0F,panelH=194.0F,margin=12.0F;
 const float scale=std::min({1.0F,(vp.width-2.0F*margin)/panelW,
                             (vp.height-2.0F*margin)/panelH});
 const float w=panelW*scale,h=panelH*scale;
 const float x=vp.width-margin-w,y=vp.height-margin-h;
 auto px=[&](float v){return x+v*scale;};
 auto py=[&](float v){return y+v*scale;};
 auto dim=[&](float v){return v*scale;};
 canvas.fill({x,y,w,h},kPanel);
 canvas.outline({x,y,w,h},kMuted,1.0F);
 canvas.label(px(10),py(8),"CONTROLLER INPUT",0.86F*scale,kText);
 constexpr std::array<Button,4> shoulder{Button::L,Button::ZL,Button::R,Button::ZR};
 constexpr std::array<std::string_view,4> shoulderNames{"L","ZL","R","ZR"};
 for(std::size_t i=0;i<shoulder.size();++i)
  button(canvas,px(10.0F+static_cast<float>(i)*49.0F),py(29),dim(43),dim(23),
         shoulderNames[i],in.pressed(shoulder[i]));
 // D-pad
 button(canvas,px(18),py(65),dim(25),dim(23),"UP",in.pressed(Button::Up));
 button(canvas,px(18),py(113),dim(25),dim(23),"DN",in.pressed(Button::Down));
 button(canvas,px(0),py(89),dim(25),dim(23),"LT",in.pressed(Button::Left));
 button(canvas,px(36),py(89),dim(25),dim(23),"RT",in.pressed(Button::Right));
 // Face buttons
 button(canvas,px(222),py(65),dim(48),dim(26),"X",in.pressed(Button::X));
 button(canvas,px(222),py(96),dim(48),dim(26),"B",in.pressed(Button::B));
 button(canvas,px(174),py(96),dim(48),dim(26),"Y",in.pressed(Button::Y));
 button(canvas,px(270),py(96),dim(16),dim(26),"A",in.pressed(Button::A));
 button(canvas,px(83),py(31),dim(40),dim(22)," - ",in.pressed(Button::Minus));
 button(canvas,px(129),py(31),dim(40),dim(22)," + ",in.pressed(Button::Plus));
 stick(canvas,px(76),py(69),"LEFT STICK",in.left);
 stick(canvas,px(146),py(137),"RIGHT STICK",in.right);
 canvas.label(px(10),py(174),"LIVE  |  PASSIVE DISPLAY",0.62F*scale,kMuted);
}
}
