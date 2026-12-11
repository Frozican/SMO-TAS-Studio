#pragma once

#include "smo_tas/Playback.hpp"
#include "smo_tas/Recorder.hpp"

#include <cstdint>

namespace smo::tas {

struct RuntimeFrameResult {
    InputFrame input{};
    bool recorded{false};
    bool playback{false};
    bool duplicate{false};
};

// Frame-boundary logic shared by a future, version-verified game hook.
// The adapter must supply a monotonically increasing simulation-frame ID.
class RuntimeBridge {
public:
    [[nodiscard]] RuntimeFrameResult processFrame(
        std::uint64_t simulationFrame,
        const InputFrame& liveInput,
        bool recordingEnabled,
        bool playbackEnabled,
        Recorder& recorder,
        Timeline& timeline,
        Playback& playback);

    void reset() noexcept;

private:
    bool hasLastFrame_{false};
    std::uint64_t lastFrame_{0};
    RuntimeFrameResult lastResult_{};
};

} // namespace smo::tas
