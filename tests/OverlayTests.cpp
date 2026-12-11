#include "smo_tas/Overlay.hpp"
#include <cassert>
#include <cstdint>
#include <string_view>
using namespace smo::tas;
class TestCanvas final : public OverlayCanvas {
public:
 void fill(const OverlayRect&,std::uint32_t) override { ++fills; }
 void outline(const OverlayRect&,std::uint32_t,float) override { ++outlines; }
 void label(float,float,std::string_view,float,std::uint32_t) override { ++labels; }
 int fills{0},outlines{0},labels{0};
};
int main() {
 Project project{"Touch test",{}};
 for(int i=0;i<12;++i) project.timeline.append(InputFrame{});
 Recorder recorder; Playback playback; Overlay overlay;
 const OverlayViewport viewport{720.0F,480.0F};
 TestCanvas canvas; overlay.draw(canvas,viewport,project,recorder);
 assert(canvas.fills>0 && canvas.labels>0);
 overlay.handleTouch({20.0F,150.0F,true},viewport,project,recorder,playback);
 assert(project.timeline.at(0)->pressed(Button::A));
 assert(overlay.selectedFrame()==0);
 overlay.handleTouch({20.0F,70.0F,true},viewport,project,recorder,playback);
 assert(recorder.isRecording() && project.timeline.empty());
 InputFrame sample{}; sample.set(Button::B,true);
 assert(overlay.recordSample(recorder,project.timeline,sample));
 assert(project.timeline.size()==1);
 overlay.handleTouch({140.0F,70.0F,true},viewport,project,recorder,playback);
 assert(!recorder.isRecording());
 overlay.handleTouch({260.0F,70.0F,true},viewport,project,recorder,playback);
 assert(overlay.playbackActive());
 const auto played=overlay.consumePlaybackFrame(playback);
 assert(played.has_value() && played->pressed(Button::B));
 assert(!overlay.playbackActive());
 overlay.handleTouch({690.0F,20.0F,true},viewport,project,recorder,playback);
 assert(!overlay.visible());
 return 0;
}
