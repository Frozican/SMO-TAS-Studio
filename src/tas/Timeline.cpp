#include "smo_tas/Timeline.hpp"
#include <algorithm>
namespace smo::tas {
const InputFrame* Timeline::at(std::size_t frame) const noexcept {
 return frame<frames_.size() ? &frames_[frame] : nullptr;
}
void Timeline::append(const InputFrame& input) { frames_.push_back(input); }
bool Timeline::set(std::size_t frame,const InputFrame& input) {
 if(frame>=frames_.size()) return false; frames_[frame]=input; return true;
}
bool Timeline::insert(std::size_t frame,const InputFrame& input) {
 if(frame>frames_.size()) return false;
 frames_.insert(frames_.begin()+static_cast<std::ptrdiff_t>(frame),input); return true;
}
bool Timeline::erase(std::size_t frame) {
 if(frame>=frames_.size()) return false;
 frames_.erase(frames_.begin()+static_cast<std::ptrdiff_t>(frame)); return true;
}
std::size_t Timeline::eraseRange(std::size_t first,std::size_t count) {
 if(first>=frames_.size() || count==0) return 0;
 const auto end=std::min(frames_.size(),first+count);
 const auto removed=end-first;
 frames_.erase(frames_.begin()+static_cast<std::ptrdiff_t>(first),
               frames_.begin()+static_cast<std::ptrdiff_t>(end));
 return removed;
}
}
