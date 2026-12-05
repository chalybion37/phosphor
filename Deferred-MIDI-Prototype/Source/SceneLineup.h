#pragma once
#include <cstring>
namespace lineup {
inline constexpr int available[]={4};
inline int next(int,int){return 4;}
inline bool retiredScene(int scene){return scene!=4;}
inline int active(int){return 4;}
inline bool retiredParameter(const char*id){return std::strncmp(id,"ferro",5)==0||std::strncmp(id,"fluid",5)==0||std::strncmp(id,"mag",3)==0;}
}
