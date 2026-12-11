#include "smo_tas/RuntimeBridge.hpp"

#include <cassert>

using namespace smo::tas;

int main() {
    Timeline timeline;
    Recorder recorder;
    Playback playback;
    RuntimeBridge bridge;

    InputFrame first{};
    first.set(Button::A, true);
    auto result = bridge.processFrame(10, first, true, false, recorder, timeline, playback);
    assert(result.recorded && !result.playback && !result.duplicate);
    assert(timeline.size() == 1);

    InputFrame changedDuringSameFrame{};
    changedDuringSameFrame.set(Button::B, true);
    result = bridge.processFrame(10, changedDuringSameFrame, true, false, recorder, timeline, playback);
    assert(result.duplicate && result.input == first);
    assert(timeline.size() == 1);

    InputFrame second{};
    second.set(Button::X, true);
    result = bridge.processFrame(11, second, true, false, recorder, timeline, playback);
    assert(result.recorded && timeline.size() == 2);

    playback.load(timeline);
    result = bridge.processFrame(100, {}, false, true, recorder, timeline, playback);
    assert(result.playback && result.input == first && playback.frame() == 1);

    result = bridge.processFrame(101, {}, false, true, recorder, timeline, playback);
    assert(result.playback && result.input == second && playback.frame() == 2);

    result = bridge.processFrame(102, second, false, true, recorder, timeline, playback);
    assert(!result.playback && result.input == second);

    bridge.reset();
    result = bridge.processFrame(102, first, true, false, recorder, timeline, playback);
    assert(!result.duplicate && result.recorded && timeline.size() == 3);
}
