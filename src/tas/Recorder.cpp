#include "smo_tas/Recorder.hpp"
namespace smo::tas {
bool Recorder::sample(Timeline& timeline,const InputFrame& input) {
 if(!recording_) return false;
 timeline.append(input); return true;
}
}
