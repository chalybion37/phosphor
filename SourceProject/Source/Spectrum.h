#pragma once
#include <array>
#include <atomic>
#include <complex>
#include <cmath>
#include <algorithm>
#include <memory>
class Spectrum {
 static constexpr int N=2048;
 std::array<std::atomic<float>,N> samples{};
 std::atomic<unsigned> written{0};static constexpr int H=8192;std::unique_ptr<std::array<std::atomic<float>,H>>hi{new std::array<std::atomic<float>,H>{}};
public:
 std::array<float,256> waveform()const{std::array<float,256> out{};unsigned end=written.load(std::memory_order_acquire);for(int i=0;i<256;++i)out[i]=end<unsigned(256-i)?0:samples[(end-256+i)%N].load(std::memory_order_relaxed);return out;}
 void push(float x){unsigned pos=written.load(std::memory_order_relaxed);samples[pos%N].store(std::isfinite(x)?x:0,std::memory_order_relaxed);(*hi)[pos%H].store(std::isfinite(x)?x:0,std::memory_order_relaxed);written.store(pos+1,std::memory_order_release);}
 std::array<float,64> read(double sr)const{
  std::array<std::complex<float>,N>a{};unsigned end=written.load(std::memory_order_acquire);
  for(int i=0;i<N;++i){float x=(end<unsigned(N-i))?0:samples[(end-N+i)%N].load(std::memory_order_relaxed);a[i]=x*(.5f-.5f*std::cos(6.2831853f*i/(N-1)));}
  for(int i=1,j=0;i<N;++i){int bit=N>>1;for(;j&bit;bit>>=1)j^=bit;j^=bit;if(i<j)std::swap(a[i],a[j]);}
  for(int len=2;len<=N;len<<=1){auto step=std::polar(1.f,-6.2831853f/len);for(int i=0;i<N;i+=len){std::complex<float> q=1;for(int j=0;j<len/2;++j){auto u=a[i+j],v=a[i+j+len/2]*q;a[i+j]=u+v;a[i+j+len/2]=u-v;q*=step;}}}
  std::array<float,64>out{};for(int j=0;j<64;++j){int lo=std::max(1,int(30*std::pow(600.f,j/64.f)*N/sr)),hi=std::min(N/2,int(30*std::pow(600.f,(j+1)/64.f)*N/sr)+1);float peak=0;for(int k=lo;k<hi;++k)peak=std::max(peak,std::abs(a[k])*4/N);out[j]=std::clamp((20*std::log10(std::max(1.e-6f,peak))+72)/72,0.f,1.f);}return out;
 }
 std::array<float,512> highResolution(double sr,float low,float high)const{std::vector<std::complex<float>>a(H);unsigned end=written.load(std::memory_order_acquire);for(int i=0;i<H;++i){float x=end<unsigned(H-i)?0:(*hi)[(end-H+i)%H].load(std::memory_order_relaxed);a[i]=x*(.5f-.5f*std::cos(6.283185307f*i/(H-1)));}for(int i=1,j=0;i<H;++i){int bit=H>>1;for(;j&bit;bit>>=1)j^=bit;j^=bit;if(i<j)std::swap(a[i],a[j]);}for(int length=2;length<=H;length<<=1){auto step=std::polar(1.f,-6.283185307f/length);for(int i=0;i<H;i+=length){std::complex<float>q=1;for(int j=0;j<length/2;++j){auto u=a[i+j],v=a[i+j+length/2]*q;a[i+j]=u+v;a[i+j+length/2]=u-v;q*=step;}}}double maxHz=std::min(sr*.49,20000.),lo=std::clamp(20*std::pow(1000.,low),1.,maxHz*.98),hiHz=std::clamp(20*std::pow(1000.,high),lo*1.01,maxHz);std::array<float,512>out{};for(int i=0;i<512;++i){double f0=lo*std::pow(hiHz/lo,i/512.),f1=lo*std::pow(hiHz/lo,(i+1)/512.);float start=float(f0*H/sr),finish=float(f1*H/sr);int first=std::clamp(int(start),1,H/2-2),last=std::clamp(int(std::ceil(finish)),first+1,H/2-1);if(finish-start<1){float x=(start+finish)*.5f;int k=std::clamp(int(x),1,H/2-2);out[i]=(std::abs(a[k])*(1-(x-k))+std::abs(a[k+1])*(x-k))*4/H;}else for(int k=first;k<=last;++k)out[i]=std::max(out[i],std::abs(a[k])*4/H);}return out;}

};
