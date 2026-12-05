#pragma once
#include "Surface3D.h"
// SI field calculation. One scene unit is 1 cm. Regularization is applied to
// the vector potential, so curl(A) remains divergence-free even at the core.
namespace magnetic {
using surface3d::Vec;using surface3d::dot;
struct Magnet {bool enabled=false;float x=.5f,y=.5f,z=.5f,strength=.8f,yaw=.5f,pitch=1,size=.6f;};
struct Settings {bool enabled=false,overlay=false;float gain=.65f,threshold=.025f,susceptibility=.5f,coupling=.8f,core=.35f;std::array<Magnet,4> poles{};Settings(){poles[0].enabled=true;poles[1].x=.7f;poles[2].x=.3f;poles[2].z=.7f;poles[3].x=.7f;poles[3].z=.7f;}};
struct Sample {Vec b{},dx{},dy{},dz{};};
struct Dipole {Vec center{},axis{},moment{};double core=0;float length=0;bool enabled=false;};
class Rig {
public:
 Settings settings;std::array<Dipole,4> magnets{};
 explicit Rig(const Settings&s):settings(s){for(int i=0;i<4;++i){const auto&m=s.poles[i];auto&d=magnets[i];d.enabled=s.enabled&&m.enabled;d.center={(m.x-.5f)*3.2f,-2.5f+4*m.y,(m.z-.5f)*4.8f};float yaw=(m.yaw-.5f)*6.283185307f,pitch=(m.pitch-.5f)*3.141592654f;d.axis={std::cos(pitch)*std::sin(yaw),std::sin(pitch),std::cos(pitch)*std::cos(yaw)};d.length=(2+10*m.size)*.1f;double length=d.length*.01,radius=length*.18,volume=3.141592653589793*radius*radius*length;d.moment=d.axis*float((m.strength-.5)*1e6*volume*(.25+2.75*s.gain));d.core=std::max(.0005,radius*(.5+1.5*s.core));}}
 Sample sample(Vec world)const{Sample out;for(const auto&d:magnets){if(!d.enabled)continue;double r[3]={(world.x-d.center.x)*.01,(world.y-d.center.y)*.01,(world.z-d.center.z)*.01},m[3]={d.moment.x,d.moment.y,d.moment.z},r2=r[0]*r[0]+r[1]*r[1]+r[2]*r[2],a2=d.core*d.core,q=r2+a2,rm=r[0]*m[0]+r[1]*m[1]+r[2]*m[2],factor=1e-7/std::pow(q,2.5),n[3];float b[3],j[3][3];for(int k=0;k<3;++k)n[k]=3*r[k]*rm+(2*a2-r2)*m[k];for(int k=0;k<3;++k){b[k]=float(n[k]*factor);for(int axis=0;axis<3;++axis)j[axis][k]=float(factor*(3*(axis==k?rm:0)+3*r[k]*m[axis]-2*r[axis]*m[k]-5*r[axis]*n[k]/q)*.01);}out.b=out.b+Vec{b[0],b[1],b[2]};out.dx=out.dx+Vec{j[0][0],j[0][1],j[0][2]};out.dy=out.dy+Vec{j[1][0],j[1][1],j[1][2]};out.dz=out.dz+Vec{j[2][0],j[2][1],j[2][2]};}return out;}
 // Artistic, bounded surface response to a magnetic normal-stress proxy.
 // Sampled on a fixed rest plane, not a self-consistent free-surface solver.
 std::array<float,3> response(float x,float z)const{auto f=sample({x,.1f,z});float chi=.05f+3*settings.susceptibility,mu=1.2566370614359173e-6f,k=chi/(1+chi)/(2*mu),threshold=settings.threshold*.04f,pressure=k*(f.b.y*f.b.y-threshold*threshold);if(pressure<=0)return {0,0,0};float tail=std::exp(-pressure/40.f),scale=1.4f*settings.coupling;return {scale*(1-tail),scale*tail/40*2*k*f.b.y*f.dx.y,scale*tail/40*2*k*f.b.y*f.dz.y};}
};
class Plane {
 static constexpr int nx=80,nz=120;std::array<float,(nx+1)*(nz+1)>grid{};
public:
 void build(const Rig&rig){for(int z=0;z<=nz;++z)for(int x=0;x<=nx;++x)grid[z*(nx+1)+x]=rig.response(-3+6.f*x/nx,-4+8.f*z/nz)[0];}
 std::array<float,3> sample(float x,float z)const{float u=surface3d::sat((x+3)/6)*nx,v=surface3d::sat((z+4)/8)*nz;int i=std::min(nx-1,int(u)),j=std::min(nz-1,int(v));float a=u-i,b=v-j,p=grid[j*(nx+1)+i],q=grid[j*(nx+1)+i+1],r=grid[(j+1)*(nx+1)+i],s=grid[(j+1)*(nx+1)+i+1];return {(1-b)*(p+(q-p)*a)+b*(r+(s-r)*a),((1-b)*(q-p)+b*(s-r))*nx/6,(r+(s-r)*a-p-(q-p)*a)*nz/8};}
};
}
