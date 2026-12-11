#pragma once
#include "smo_tas/Timeline.hpp"
namespace smo::tas {
class Recorder {
public:
 void start() noexcept { recording_=true; }
 void stop() noexcept { recording_=false; }
 [[nodiscard]] bool isRecording() const noexcept { return recording_; }
 bool sample(Timeline& timeline,const InputFrame& input);
private:
 bool recording_{false};
};
}
