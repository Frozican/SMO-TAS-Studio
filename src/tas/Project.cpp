#include "smo_tas/Project.hpp"
#include <iomanip>
#include <limits>
#include <string>
#include <utility>
namespace smo::tas {
bool saveProject(const Project& project,std::ostream& output) {
 output<<"SMOTAS 1\n"<<std::quoted(project.name)<<'\n'<<project.timeline.size()<<'\n';
 for(const auto& frame:project.timeline.frames()) {
  output<<frame.buttons<<' '<<frame.left.x<<' '<<frame.left.y<<' '
        <<frame.right.x<<' '<<frame.right.y<<' '
        <<frame.motion.x<<' '<<frame.motion.y<<' '<<frame.motion.z<<'\n';
 }
 return output.good();
}
bool loadProject(Project& project,std::istream& input) {
 std::string header,name; std::size_t count=0;
 if(!std::getline(input,header) || header!="SMOTAS 1") return false;
 if(!(input>>std::quoted(name)) || !(input>>count) || count>10000000) return false;
 Timeline parsed;
 for(std::size_t i=0;i<count;++i) {
  InputFrame frame{}; long long buttons=0;
  if(!(input>>buttons>>frame.left.x>>frame.left.y>>frame.right.x>>frame.right.y
             >>frame.motion.x>>frame.motion.y>>frame.motion.z)) return false;
  if(buttons<0 || static_cast<unsigned long long>(buttons)>std::numeric_limits<std::uint32_t>::max()) return false;
  frame.buttons=static_cast<std::uint32_t>(buttons); parsed.append(frame);
 }
 project.name=std::move(name); project.timeline=std::move(parsed); return true;
}
}
