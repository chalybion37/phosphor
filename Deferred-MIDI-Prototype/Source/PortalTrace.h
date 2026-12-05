#pragma once
#include "SacredGeometry.h"
// Disconnected contour strokes get a pen-up move, not an instant tip teleport.
class PortalTracePath {
public:
 struct Stroke {float x1,y1,x2,y2,length;bool penUp,ornament;size_t original;float inkWidth=0,inkAlpha=1,z1=0,z2=0,nx=0,ny=0,nz=1,inkHue=-1,inkGlow=1,inkShade=0;float inkR=-1,inkG=0,inkB=0;bool centerLocked=false;};
 std::vector<Stroke>strokes;float length=0;
private:
 sacred::Shape previous;
public:
 void update(const sacred::Shape&shape){bool same=previous.size()==shape.size();if(same)for(size_t i=0;i<shape.size();++i){auto&a=shape[i];auto&b=previous[i];if(a.x1!=b.x1||a.y1!=b.y1||a.x2!=b.x2||a.y2!=b.y2||a.ornament!=b.ornament||a.inkWidth!=b.inkWidth||a.inkAlpha!=b.inkAlpha||a.z1!=b.z1||a.z2!=b.z2||a.nx!=b.nx||a.ny!=b.ny||a.nz!=b.nz||a.inkHue!=b.inkHue||a.inkGlow!=b.inkGlow||a.inkShade!=b.inkShade||a.inkR!=b.inkR||a.inkG!=b.inkG||a.inkB!=b.inkB||a.centerLocked!=b.centerLocked){same=false;break;}}if(same)return;previous=shape;strokes.clear();length=0;float x=0,y=0,z=0;bool first=true;for(size_t i=0;i<shape.size();++i){auto&s=shape[i];if(!first){float move=std::sqrt((s.x1-x)*(s.x1-x)+(s.y1-y)*(s.y1-y)+(s.z1-z)*(s.z1-z));if(move>1e-5f){strokes.push_back({x,y,s.x1,s.y1,move,true,false,i,0,1,z,s.z1});length+=move;}}float ink=std::sqrt((s.x2-s.x1)*(s.x2-s.x1)+(s.y2-s.y1)*(s.y2-s.y1)+(s.z2-s.z1)*(s.z2-s.z1));if(ink>1e-7f){strokes.push_back({s.x1,s.y1,s.x2,s.y2,ink,false,s.ornament,i,s.inkWidth,s.inkAlpha,s.z1,s.z2,s.nx,s.ny,s.nz,s.inkHue,s.inkGlow,s.inkShade,s.inkR,s.inkG,s.inkB,s.centerLocked});length+=ink;}first=false;x=s.x2;y=s.y2;z=s.z2;}}
};
