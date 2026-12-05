#pragma once
#include "BuiltinH264.h"
#include <juce_core/juce_core.h>
#include <thread>
#include <array>
#include <vector>
#include <stdexcept>
namespace videoexport {
class BuiltinVideo {
 PhosphorH264*codec=nullptr;
 static void jobs(void*,void(*job)(void*),void**data,int n){std::array<std::thread,3>workers;int spawned=0;for(int i=1;i<n;++i){try{workers[size_t(spawned)]=std::thread(job,data[i]);++spawned;}catch(...){job(data[i]);}}job(data[0]);for(int i=0;i<spawned;++i)workers[size_t(i)].join();}
public:
 ~BuiltinVideo(){phosphor_h264_close(codec);}
 void open(int w,int h,int fps){codec=phosphor_h264_open(w,h,fps,4,jobs,nullptr);if(!codec)throw std::runtime_error("Cannot initialize built-in H264 encoder at this size (maximum 8192 per side / 35.6 megapixels).");}
 std::vector<juce::uint8>encode(const std::vector<juce::uint8>&nv12){const unsigned char*data=nullptr;int bytes=0;if(phosphor_h264_encode(codec,nv12.data(),nv12.size(),&data,&bytes)!=0||!data||bytes<=0)throw std::runtime_error("Built-in H264 frame encoding failed.");return {data,data+bytes};}
 static bool keyFrame(const std::vector<juce::uint8>&data){for(size_t i=0;i+4<data.size();++i)if(data[i]==0&&data[i+1]==0&&((data[i+2]==1&&(data[i+3]&31)==5)||(data[i+2]==0&&data[i+3]==1&&(data[i+4]&31)==5)))return true;return false;}
 static std::vector<juce::uint8>headers(const std::vector<juce::uint8>&data){std::vector<juce::uint8>out;size_t start=0;auto prefix=[&](size_t i){if(i+3<=data.size()&&data[i]==0&&data[i+1]==0&&data[i+2]==1)return size_t(3);if(i+4<=data.size()&&data[i]==0&&data[i+1]==0&&data[i+2]==0&&data[i+3]==1)return size_t(4);return size_t(0);};while(start<data.size()){auto p=prefix(start);if(!p){++start;continue;}size_t end=start+p+1;while(end<data.size()&&!prefix(end))++end;int type=data[start+p]&31;if(type==7||type==8)out.insert(out.end(),data.begin()+start,data.begin()+end);start=end;}return out;}
};
}
