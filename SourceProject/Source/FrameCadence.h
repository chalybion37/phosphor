#pragma once
#include <array>
#include <cmath>
#include <cstdint>
class FrameCadence {
 std::array<double,512>times{};size_t first=0,count=0;uint64_t lastSerial=0;
public:
 void clear(){first=count=0;lastSerial=0;}
 double sample(uint64_t serial,double now){
  if(!serial||!std::isfinite(now))return rate(now);if(serial==lastSerial)return rate(now);
  if(serial<lastSerial||(count&&now<times[(first+count-1)%times.size()]))clear();lastSerial=serial;
  if(count==times.size()){first=(first+1)%times.size();--count;}times[(first+count)%times.size()]=now;++count;
  while(count>2&&now-times[first]>1000.){first=(first+1)%times.size();--count;}return rate(now);
 }
 double rate(double now)const{if(count<2)return 0;double end=times[(first+count-1)%times.size()],span=end-times[first];if(now-end>1000.||span<=0)return 0;return double(count-1)*1000./span;}
};
