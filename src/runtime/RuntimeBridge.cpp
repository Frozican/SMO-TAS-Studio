#include "smo_tas/RuntimeBridge.hpp"

namespace smo::tas {

RuntimeFrameResult RuntimeBridge::processFrame(
    std::uint64_t simulationFrame,
    const InputFrame& liveInput,
    bool recordingEnabled,
    bool playbackEnabled,
    Recorder& recorder,
    Timeline& timeline,
    Playback& playback) {

    if (hasLastFrame_ && simulationFrame == lastFrame_) {
        auto duplicate = lastResult_;
        duplicate.duplicate = true;
        return duplicate;
    }

    RuntimeFrameResult result{};
    result.input = liveInput;

    // Playback takes priority so a frame is never recorded and replaced at
    // the same simulation boundary.
    if (playbackEnabled) {
        if (const auto* frame = playback.current()) {
            result.input = *frame;
            result.playback = true;
            playback.stepForward();
        }
    } else if (recordingEnabled) {
        result.recorded = recorder.sample(timeline, liveInput);
    }

    hasLastFrame_ = true;
    lastFrame_ = simulationFrame;
    lastResult_ = result;
    return result;
}

void RuntimeBridge::reset() noexcept {
    hasLastFrame_ = false;
    lastFrame_ = 0;
    lastResult_ = {};
}

} // namespace smo::tas
