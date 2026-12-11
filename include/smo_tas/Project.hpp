#pragma once
#include "smo_tas/Timeline.hpp"
#include <iosfwd>
#include <string>
namespace smo::tas {
struct Project { std::string name{"Untitled"}; Timeline timeline; };
bool saveProject(const Project& project,std::ostream& output);
bool loadProject(Project& project,std::istream& input);
}
