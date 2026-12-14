#pragma once
#include "path.hpp"
const string rendition=getenv("VARIANT")?getenv("VARIANT"):"day";
const bool afterDark=rendition!="day"&&getenv("AFTERNOON")&&!getenv("STUDIO")&&!getenv("CHECKS");
const bool winter=afterDark&&rendition=="snow";
constexpr int POWDER=79,NEEDLES=80,DECOR=81;
// Calibrated to the exposure of this film. Positions in the same metric grid as the geometry.
struct Emitter{F pos,tint;};
struct NightRig{
    F aim,origin;
    Emitter poles[12],tails[12];
};
vector<Emitter> overhead;
vector<Emitter> traveling;
void fixtures(){
  V amber=v(5.72,3.16,1.22),white=v(5.54,5.01,3.93),pearl=v(3.17,4.65,5.18);
  for(int i=0;i<20;i++){
     auto a=road[1].at(145+i*33.7,3.08);
     if(a.p.z>=469&&a.p.z<=669)continue;
     for(float d:{-1.f,1.f}){
       V p=a.p+up*12.852+a.r*d*4.5;
       box3(p,a.r*1.29,up*.092,a.d*.262,GLOW,white);
       if(d<0)overhead.push_back({f(p,1),f(white)});
     }
  }
  for(int j=0;j<31;j++){
    auto a=road[0].at(113+j*29.4,-8.41,.14);
    if(a.p.z<0||a.p.z>784||(a.p.z>449&&a.p.z<511)||(a.p.z>196&&a.p.z<234))continue;
    V base=a.p,top=base+up*8.82,head=top+a.r*2.8+up*.48;
    tube(base,top,.092,STEEL,graphite,10,.054);
    tube(base,base+up*.8,.144,STEEL,granite,9,.116);
    tube(top-up*.27,head,.052,STEEL,granite,8,.039);
    box3(head,a.r*1.19,up*.161,a.d*.45,STEEL,graphite);
    box3(head-up*.083,a.r*1.02,up*.076,a.d*.394,GLOW,j%5==1?white:amber);
    overhead.push_back({f(head,1),f(j%5==1?white:amber)});
  }
  // Reproduce the actual fascia slope, so light strips stay on Tosari.
  for(int j=0;j<66;j++){
    float z=520+j*2;
    V p=v(15.48-3.1*(z-512)/147-2.077,5.18,z);
    V q=p+v(-.041,0,1.98);
    beam(p,q,.045,.086,GLOW,pearl*.63);
    if(j%7==0)overhead.push_back({f(p,1),f(pearl*.589)});
  }
  for(float z:{469.f,697.f}){
    for(float x:(z<480?std::array<float,2>{.95,8.36}:std::array<float,2>{-7.14,1.59})){
      overhead.push_back({f(v(x,6.02,z),2),f(v(.044,.68,.36))});
    }
  }
  V island=v(11.26,0,775.9);
  for(int j=0;j<96;j++){
    float phi=j*pi/48;
    V p=island+v(sin(phi)*40.76,.251,cos(phi)*40.76);
    tube(p-up*.081,p+up*.096,.079,GLOW,amber,8,-1,true);
    if(j%6==0)overhead.push_back({f(p+up*.37,2),f(amber*.16)});
  }
  for(int j=0;j<40;j++){
    V p=v(-85+j*1.34,5.01,836.08-3.53*sinf(j*pi/40)+.083*j);
    ball(p,v(.124,.035,.124),GLOW,amber,4,7);
  }
}
// A limited, distance-sorted light list for wet pavement and vehicle clear coat.
NightRig nightRig(V eye,float t){
  auto a=road[0].at(station(t));
  NightRig n={};n.aim=f(a.d);n.origin=f(a.p);
  auto fill=[&](const vector<Emitter>&pool,Emitter*dst){
    vector<std::pair<float,unsigned>> order;
    for(unsigned j=0;j<pool.size();j++){
      V p=pool[j].pos.xyz-eye;
      if(simd::length_squared(p)<124*124)order.emplace_back(simd::length_squared(p)+max(0.f,-simd::dot(p,a.d))*71,j);
    }
    std::sort(order.begin(),order.end());
    for(int j=0;j<std::min(12,int(order.size()));j++)dst[j]=pool[order[j].second];
  };
  fill(overhead,n.poles);fill(traveling,n.tails);
  return n;
}
