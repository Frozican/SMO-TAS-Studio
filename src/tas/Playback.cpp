#include "smo_tas/Playback.hpp"
namespace smo::tas {
void Playback::load(const Timeline& timeline) noexcept { timeline_=&timeline; frame_=0; }
void Playback::unload() noexcept { timeline_=nullptr; frame_=0; }
bool Playback::finished() const noexcept { return timeline_==nullptr || frame_>=timeline_->size(); }
const InputFrame* Playback::current() const noexcept { return finished() ? nullptr : timeline_->at(frame_); }
bool Playback::stepForward() noexcept { if(finished()) return false; ++frame_; return true; }
bool Playback::stepBackward() noexcept {
 if(timeline_==nullptr || frame_==0) return false; --frame_; return true;
}
void Playback::seek(std::size_t frame) noexcept {
 if(timeline_==nullptr) { frame_=0; return; }
 frame_=frame<timeline_->size() ? frame : timeline_->size();
}
}
