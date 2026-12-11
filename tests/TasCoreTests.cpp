#include "smo_tas/Playback.hpp"
#include "smo_tas/Project.hpp"
#include "smo_tas/Recorder.hpp"
#include <cassert>
#include <sstream>
using namespace smo::tas;
int main() {
 Timeline timeline; InputFrame first{}; first.set(Button::A,true); first.left={120,-40};
 timeline.append(first); InputFrame second{}; second.set(Button::B,true); timeline.append(second);
 assert(timeline.size()==2 && timeline.at(0)->pressed(Button::A));
 assert(timeline.insert(1,InputFrame{})); assert(timeline.size()==3);
 assert(timeline.erase(1)); assert(timeline.eraseRange(1,1)==1); assert(timeline.size()==1);
 Recorder recorder; assert(!recorder.sample(timeline,second)); recorder.start();
 assert(recorder.sample(timeline,second)); recorder.stop(); assert(timeline.size()==2);
 Playback playback; playback.load(timeline); assert(playback.current()!=nullptr);
 assert(playback.current()->pressed(Button::A)); assert(playback.stepForward());
 assert(playback.current()->pressed(Button::B)); assert(playback.stepBackward()); assert(playback.frame()==0);
 Project original{"Mobile TAS",timeline}; std::stringstream stream;
 assert(saveProject(original,stream)); Project restored; assert(loadProject(restored,stream));
 assert(restored.name==original.name && restored.timeline.size()==original.timeline.size());
 assert(restored.timeline.at(0)->left.x==120 && restored.timeline.at(1)->pressed(Button::B));
 Project unchanged{"Keep me",{}}; std::stringstream invalid("SMOTAS 99\n");
 assert(!loadProject(unchanged,invalid)); assert(unchanged.name=="Keep me");
}
