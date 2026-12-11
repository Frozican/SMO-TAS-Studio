#include "smo_tas/Overlay.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <string>
namespace smo::tas {
namespace {
constexpr std::uint32_t kPanel=0xE8171D29U, kPanelAlt=0xF0262E3BU;
constexpr std::uint32_t kAccent=0xFF31B6A5U, kText=0xFFF2F4F8U;
constexpr std::uint32_t kMuted=0xFF9AA5B5U, kActive=0xFF247A64U;
constexpr float kMargin=14.0F, kButtonHeight=38.0F;
constexpr std::array<Button,4> kButtons{Button::A,Button::B,Button::X,Button::Y};
constexpr std::array<std::string_view,4> kNames{"A","B","X","Y"};
std::size_t columnsFor(float width) {
 const float available=std::max(1.0F,width-2.0F*kMargin);
 return static_cast<std::size_t>(std::clamp(std::floor(available/30.0F),1.0F,24.0F));
}
}
bool Overlay::contains(const OverlayRect& r,float x,float y) noexcept {
 return x>=r.x && y>=r.y && x<=r.x+r.width && y<=r.y+r.height;
}
void Overlay::handleTouch(const TouchInput& touch,OverlayViewport vp,Project& project,Recorder& recorder,Playback& playback) {
 if(!visible_ || !touch.justPressed || vp.width<=0.0F || vp.height<=0.0F) return;
 const float width=vp.width, gap=6.0F;
 const float buttonWidth=std::max(48.0F,(width-2.0F*kMargin-5.0F*gap)/6.0F);
 const float controlsY=62.0F;
 for(std::size_t i=0;i<6;++i) {
  const float x=kMargin+static_cast<float>(i)*(buttonWidth+gap);
  if(!contains({x,controlsY,buttonWidth,kButtonHeight},touch.x,touch.y)) continue;
  switch(i) {
   case 0: project.timeline.clear(); selectedFrame_=0; recorder.start(); playing_=false; playback.unload(); break;
   case 1: recorder.stop(); playing_=false; playback.unload(); break;
   case 2: recorder.stop(); playback.load(project.timeline); playback.seek(selectedFrame_); playing_=!project.timeline.empty(); break;
   case 3: playing_=false; break;
   case 4: if(!playback.loaded()) playback.load(project.timeline); if(playback.stepBackward()) selectedFrame_=playback.frame(); playing_=false; break;
   case 5: if(!playback.loaded()) playback.load(project.timeline); if(playback.stepForward()) selectedFrame_=playback.frame(); playing_=false; break;
   default: break;
  }
  return;
 }
 if(contains({width-48.0F,8.0F,38.0F,38.0F},touch.x,touch.y)) { visible_=false; return; }
 const float gridTop=142.0F, laneHeight=32.0F;
 const auto columns=columnsFor(width);
 const float cellWidth=std::max(24.0F,(width-2.0F*kMargin)/static_cast<float>(columns));
 const auto pageStart=(selectedFrame_/columns)*columns;
 if(touch.x<kMargin || touch.x>=kMargin+cellWidth*static_cast<float>(columns) ||
    touch.y<gridTop || touch.y>=gridTop+laneHeight*4.0F) return;
 const auto column=static_cast<std::size_t>((touch.x-kMargin)/cellWidth);
 const auto lane=static_cast<std::size_t>((touch.y-gridTop)/laneHeight);
 const auto frameIndex=pageStart+column;
 if(lane>=kButtons.size() || frameIndex>=project.timeline.size()) return;
 selectedFrame_=frameIndex;
 const auto* current=project.timeline.at(frameIndex);
 if(current) { auto edited=*current; edited.set(kButtons[lane],!edited.pressed(kButtons[lane])); project.timeline.set(frameIndex,edited); }
}
void Overlay::draw(OverlayCanvas& canvas,OverlayViewport vp,const Project& project,const Recorder& recorder) const {
 if(!visible_ || vp.width<=0.0F || vp.height<=0.0F) return;
 const float width=vp.width,height=vp.height;
 const float panelHeight=std::min(height-16.0F,330.0F);
 canvas.fill({8.0F,8.0F,width-16.0F,panelHeight},kPanel);
 canvas.fill({8.0F,8.0F,width-16.0F,42.0F},kPanelAlt);
 canvas.label(20.0F,18.0F,"SMO TAS STUDIO",1.15F,kText);
 canvas.label(width-42.0F,18.0F,"X",1.0F,kMuted);
 constexpr std::array<std::string_view,6> names{"REC","STOP","PLAY","PAUSE","<",">"};
 const float gap=6.0F;
 const float buttonWidth=std::max(48.0F,(width-2.0F*kMargin-5.0F*gap)/6.0F);
 for(std::size_t i=0;i<names.size();++i) {
  const float x=kMargin+static_cast<float>(i)*(buttonWidth+gap);
  const bool active=(i==0 && recorder.isRecording()) || (i==2 && playing_);
  const OverlayRect r{x,62.0F,buttonWidth,kButtonHeight};
  canvas.fill(r,active?kActive:kPanelAlt);
  canvas.outline(r,active?kAccent:kMuted,1.0F);
  canvas.label(x+7.0F,74.0F,names[i],0.9F,kText);
 }
 const auto columns=columnsFor(width);
 const float cellWidth=std::max(24.0F,(width-2.0F*kMargin)/static_cast<float>(columns));
 const float gridTop=142.0F,laneHeight=32.0F;
 const auto pageStart=(selectedFrame_/columns)*columns;
 canvas.label(kMargin,116.0F,"FRAME LANES - TAP A CELL TO TOGGLE",0.82F,kMuted);
 for(std::size_t lane=0;lane<kButtons.size();++lane) {
  const float y=gridTop+static_cast<float>(lane)*laneHeight;
  canvas.label(2.0F,y+7.0F,kNames[lane],0.8F,kAccent);
  for(std::size_t col=0;col<columns;++col) {
   const auto frameIndex=pageStart+col;
   if(frameIndex>=project.timeline.size()) break;
   const auto* frame=project.timeline.at(frameIndex);
   const float x=kMargin+static_cast<float>(col)*cellWidth;
   const bool pressed=frame && frame->pressed(kButtons[lane]);
   const bool selected=frameIndex==selectedFrame_;
   const OverlayRect r{x,y,cellWidth-3.0F,laneHeight-3.0F};
   canvas.fill(r,pressed?kActive:kPanelAlt);
   if(selected) canvas.outline(r,kAccent,2.0F);
  }
 }
 const std::string status="FRAME "+std::to_string(selectedFrame_)+" / "+std::to_string(project.timeline.size());
 const float statusY=std::min(height-34.0F,panelHeight-18.0F);
 canvas.label(kMargin,statusY,status,0.9F,kText);
 if(recorder.isRecording()) canvas.label(width-112.0F,statusY,"RECORDING",0.82F,kAccent);
}
bool Overlay::recordSample(Recorder& recorder,Timeline& timeline,const InputFrame& input) {
 return recorder.sample(timeline,input);
}
std::optional<InputFrame> Overlay::consumePlaybackFrame(Playback& playback) {
 if(!playing_) return std::nullopt;
 const auto* current=playback.current();
 if(!current) { playing_=false; return std::nullopt; }
 const InputFrame result=*current;
 selectedFrame_=playback.frame();
 playback.stepForward();
 if(playback.finished()) playing_=false;
 return result;
}
}
