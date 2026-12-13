#pragma once
#include "geometry.hpp"
#include <fstream>
#include <map>
#include <sstream>
using std::string;
float rad(float degrees){return degrees*pi/180;}
float smooth(float a,float b,float x){float u=std::clamp((x-a)/(b-a),0.f,1.f);return u*u*(3-2*u);}
struct Axis{V p,d,r;float yaw;};
struct Road{
 vector<V> pts;
 V point(float s)const{
   int k=std::clamp(int(s),0,int(pts.size())-2);
   return mix(pts[k],pts[k+1],s-k);
 }
 Axis at(float s,float offset=0,float h=0)const{
   V d=unit(point(s+1.2)-point(s-1.2)),r=simd::cross(up,d);
   return {point(s)+r*offset+up*h,d,r,atan2f(d.x,d.z)};
 }
 float len(){return pts.size()-2;}
 void read(int i){
    std::ifstream f("data/road"+std::to_string(i)+".txt");float x,z;
    while(f>>x>>z)pts.push_back(v(x,0,z));
    check(pts.size()>600,"road data missing");
 }
} road[4];
struct Ref{float time,x,z,yaw,pitch,hfov;};
vector<Ref> refs;
vector<float> stations;
int survey=0,studio=-1;
void load(){
 for(int i=0;i<4;i++)road[i].read(i);
 std::ifstream file("data/timing.txt");float s;
 while(file>>s)stations.push_back(s);
 check(stations.size()==1711,"track count");
 std::ifstream in("data/checks.txt");Ref t;
 while(in>>t.time>>t.x>>t.z>>t.yaw>>t.pitch>>t.hfov)refs.push_back(t);
 survey=getenv("CHECKS")?1:0;
 if(getenv("STUDIO"))studio=atoi(getenv("STUDIO"));
}
float station(float t){
 int i=std::clamp(int(t*30),0,int(stations.size())-2);return stations[i]+(stations[i+1]-stations[i])*(t*30-i);
}
Axis driver(float t){
 Axis a=road[0].at(station(t),.37f,1.48f+.005f*sinf(t*9.5)+.003f*sinf(t*18.7));
 return a;
}
Camera camera(float t,float ratio,float jx,float jy,int sample,int samples,int quality){
 auto a=driver(t);V eye=a.p;
 float yaw=a.yaw+rad(-3.6f+4.8f*smooth(36,46,t)),pitch=rad(2.58f+.09f*sinf(t*2.6f)+.028f*sinf(11*t));
 float hfov=66.2,bank=.0018*sinf(t*2.1);
 float gaze=smooth(42.12,49.28,t);
 float dest=atan2f(11.2f-eye.x,776-eye.z);
 yaw+=(dest-yaw)*gaze*.969;pitch+=smooth(42.31,48.12,t)*rad(9.48f);
 if(survey){
   Ref u=refs[std::clamp(int(t*30),0,int(refs.size())-1)];
   eye=v(u.x,1.48,u.z);yaw=rad(u.yaw);pitch=rad(u.pitch);hfov=u.hfov;bank=0;t=u.time;
 }
 if(studio>=0){
   float ang=2*pi*(t-.5f/30)/6,dist=studio==7?19:studio==6?4.97f:8.45f;
   eye=v(sinf(ang)*dist,studio==7?3.35:1.42,cosf(ang)*dist);
   yaw=ang+pi;pitch=atan2f((studio==7?1.63f:.86f)-eye.y,dist);hfov=43;bank=0;
 }
 V z=v(sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch)),x=unit(simd::cross(up,z)),y=simd::cross(z,x);
 float lens=tanf(hfov*pi/360);
 return {f(eye,t),f(x*cosf(bank)+y*sinf(bank),lens),f(y*cosf(bank)-x*sinf(bank),lens/ratio),f(z),F{jx,jy,float(sample),float(samples)},F{float(quality),0,0,0}};
}
void tri(V a,V b,V c,int m,V col){
 V n=unit(simd::cross(b-a,c-a));at(a,n,m,col);at(b,n,m,col);at(c,n,m,col);
}
void slab(V a,V b,float h,float top,int m,V c,float bay=1.6,float floor=3.9){
 quad(a+up*h,b+up*h,b+up*top,a+up*top,m,c,{},simd::length(b-a)/bay,(top-h)/floor);
}
V porcelain=rgb(0xe2dfd4),granite=rgb(0x747777),graphite=rgb(0x30373c),pine=rgb(0x405232),teal=rgb(0x43616d),navy=rgb(0x213c53);
