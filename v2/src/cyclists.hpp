#pragma once
#include "transit.hpp"
int bicycle,bikeRim,leg,shoe,pedal,arm;
int umbrella=0;
#include "showers.inc"
void figures(){
 if(afterDark&&rendition=="rain"){umbrella=beginMesh();makeUmbrella();endMesh();}
 V cloth=rgb(0x30333d),skin=rgb(0xae7754);
 bikeRim=beginMesh();
 for(int j=0;j<36;j++){
    auto at=[](int t){return v(0,cosf(t*pi/18),sinf(t*pi/18));};
    V a=at(j),b=at(j+1);
    tube(a*.326,b*.326,.017,TYRE,rubber,6);
    tube(a*.305,b*.305,.006,STEEL,silver,4);
    tube(east*(j%2?.033:-.033),b*.305,.0017,STEEL,silver,4);
 }
 tube(-east*.047,east*.047,.027,STEEL,graphite,8);
 endMesh();
 bicycle=beginMesh();
 V rear=v(0,.343,-.518),front=v(0,.343,.518),bb=v(0,.305,-.116),saddle=v(0,.933,-.237),bar=v(0,.956,.382);
 for(V p:{rear,front,saddle,bar})tube(bb,p,.021,STEEL,navy,7);
 tube(rear,saddle,.011,STEEL,navy,6);tube(front,bar,.014,STEEL,navy,6);
 tube(saddle-up*.12,bar-up*.13,.021,STEEL,navy,7);
 tube(bar-east*.233,bar+east*.233,.014,TRIM,black,6);
 ball(saddle,v(.072,.027,.13),TRIM,black);
 V hip=saddle+up*.084,neck=hip+v(0,.31,.449);
 ball(hip,v(.162,.13,.183),WALL,cloth,7,12);
 tube(hip,neck,.143,PAINT,one,12,.177,true);
 ball(neck,v(.183,.166,.146),PAINT,one,7,12);
 ball(neck+v(0,.143,.127),v(.111,.139,.119),WALL,skin,7,10);
 ball(neck+v(0,.227,.09),v(.131,.087,.175),TRIM,black,8,12);
 for(float d:{-1.f,1.f}){
    V elbow=neck+v(d*.232,-.23,.036),hand=bar+east*d*.218;
    tube(neck+east*d*.148,elbow,.069,PAINT,one,8,.052);
    tube(elbow,hand,.047,WALL,skin,8,.037);ball(hand,one*.046,TRIM,black);
    tube(rear+east*d*.04,bb+east*d*.058,.01,STEEL,graphite,5);
 }
 endMesh();
 leg=beginMesh();tube({},north,.071,WALL,cloth,9,.054,true);endMesh();
 shoe=beginMesh();ball(v(0,.017,.014),v(.051,.048,.113),TRIM,rubber);endMesh();
 pedal=beginMesh();tube({},north,.046,WALL,skin,8,.028,true);endMesh();
 arm=beginMesh();tube({},north,.053,WALL,skin,9,.039,true);endMesh();
}
void segment(int id,V p,V q,float yaw){
 V x=radial(yaw+pi*.5),z=q-p,y=unit(simd::cross(z,x));
 meshes[id].poses.push_back({f(x),f(y),f(z),f(p,float(meshes[id].start)),f(one,float(id))});
}
void cycle(float t,int i){
 float s=191+i*73+(5.57+.29*(i%3))*t;
 if(s>793)return;
 auto a=road[0].at(s,-6.59+.11*sinf(t+i),.017);
 place(bicycle,a.p,a.yaw,rgb(i%2?0xd5ccc1:0x9b3a28));
 for(float d:{-1.f,1.f}){
    place(bikeRim,a.p+a.d*d*.518f+up*.343,a.yaw,one,one,s/.343);
    float phase=5.34*t+i;
    V hip=a.p+a.r*d*.105f+up*1.008f-a.d*.231f;
    V foot=a.p+a.r*d*.114f+up*(.354+.155*d*cosf(phase))+a.d*(-.126+.155*d*sinf(phase));
    V knee=(hip+foot)*.5f+unit(simd::cross(foot-hip,a.r))*sqrtf(max(.009f,.437f*.437f-simd::length_squared(foot-hip)*.25f));
    segment(leg,hip,knee,a.yaw);segment(pedal,knee,foot,a.yaw);
    place(shoe,foot,a.yaw);
 }
}
void walk(int k,Axis a,float t){
  bool covered=umbrella!=0&&k!=2;
  if(covered)place(umbrella,a.p+up*(.018*sinf(t*11.8)),a.yaw,rgb(k==0?0xa72d34:k==1?0x424951:0x93adaf));
  place(walkers[k],a.p+up*(.018*sinf(t*11.8)),a.yaw);
  for(float d:{-1.f,1.f}){
    float u=5.9f*t+pi*(d+1)*.5;
    V hip=a.p+a.r*d*.084+up*.866;
    V foot=a.p+a.r*d*.103+a.d*(.259*sinf(u))+up*(.068+.111*max(0.f,cosf(u)));
    V knee=(hip+foot)*.5+a.d*(.062+.10*max(0.f,cosf(u)));
    segment(leg,hip,knee,a.yaw);
    segment(leg,knee,foot,a.yaw);
    place(shoe,foot,a.yaw);
    V elbow=a.p+a.r*d*.208+up*1.064-a.d*(.003*sinf(u));
    if(covered&&d>0)segment(arm,elbow,a.p+a.r*.145+a.d*.187+up*(1.171+.018*sinf(t*11.8)),a.yaw);
    else segment(arm,elbow,elbow-up*.229+a.d*(.088-.105*sinf(u)),a.yaw);
  }
}
