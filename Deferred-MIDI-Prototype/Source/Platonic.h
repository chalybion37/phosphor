#pragma once
#include "SacredGeometry.h"
namespace platonic {
inline constexpr const char*names[]={"Tetrahedron","Cube","Octahedron","Dodecahedron","Icosahedron"};
struct Point{float x,y,z;};struct Mesh{std::vector<Point>vertices;std::vector<std::array<int,2>>edges;};
inline Mesh build(int id){Mesh m;const float phi=(1+std::sqrt(5.f))*.5f;
 if(id==1)m.vertices={{1,1,1},{1,-1,-1},{-1,1,-1},{-1,-1,1}};
 if(id==2||id==4)for(float x:{-1.f,1.f})for(float y:{-1.f,1.f})for(float z:{-1.f,1.f})m.vertices.push_back({x,y,z});
 if(id==3)m.vertices={{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}};
 if(id==4||id==5){float a=id==4?1/phi:1;for(float u:{-1.f,1.f})for(float v:{-1.f,1.f}){m.vertices.push_back({0,u*a,v*phi});m.vertices.push_back({u*a,v*phi,0});m.vertices.push_back({u*phi,0,v*a});}}
 float shortest=1e9f;auto distance=[](Point a,Point b){return (a.x-b.x)*(a.x-b.x)+(a.y-b.y)*(a.y-b.y)+(a.z-b.z)*(a.z-b.z);};for(int i=0;i<int(m.vertices.size());++i)for(int j=i+1;j<int(m.vertices.size());++j)shortest=std::min(shortest,distance(m.vertices[i],m.vertices[j]));for(int i=0;i<int(m.vertices.size());++i)for(int j=i+1;j<int(m.vertices.size());++j)if(std::abs(distance(m.vertices[i],m.vertices[j])-shortest)<.0001f)m.edges.push_back({i,j});float radius=0;for(auto v:m.vertices)radius=std::max(radius,std::sqrt(v.x*v.x+v.y*v.y+v.z*v.z));if(radius>0)for(auto&v:m.vertices){v.x/=radius;v.y/=radius;v.z/=radius;}return m;}
inline const Mesh&mesh(int id){static const std::array<Mesh,5>all{build(1),build(2),build(3),build(4),build(5)};return all[std::clamp(id,1,5)-1];}
inline sacred::Shape project(int id,float yaw=.58f,float pitch=.55f){const auto&m=mesh(id);sacred::Shape result;std::vector<Point>p;float a=(yaw-.5f)*6.283185307f,b=(pitch-.5f)*6.283185307f;for(auto v:m.vertices){float x=v.x*std::cos(a)+v.z*std::sin(a),z=-v.x*std::sin(a)+v.z*std::cos(a),y=v.y*std::cos(b)-z*std::sin(b);z=v.y*std::sin(b)+z*std::cos(b);float perspective=3.5f/(3.5f-z*.7f);p.push_back({x*perspective*.9f,y*perspective*.9f,z});}for(auto edge:m.edges){auto x=p[edge[0]],y=p[edge[1]];result.push_back({x.x,x.y,y.x,y.y,(x.z+y.z)<-.5f});}return result;}
}
