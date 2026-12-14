#pragma once
#include "path.hpp"
void strip(int i,float start,float end,float x0,float x1,float h,int m,V c,float step=2){
 // The narrow paint strips are buried beneath the winter road surface.
 if(winter && m==ASPHALT && h<.025f && x1-x0<.15f)h-=.04f;
 for(float s=start;s<end-.002;s+=step){
   float b=min(s+step,end);
   quad(road[i].at(s,x0,h).p,road[i].at(s,x1,h).p,road[i].at(b,x1,h).p,road[i].at(b,x0,h).p,m,c,up,(x1-x0)/3.4,b-s);
   // In the snow pass, the transverse coordinate is signed distance from
   // the centerline measured in lanes. Align twin grooves with each axle.
   if(winter && m==ROAD)for(size_t j=vert.size()-6;j<vert.size();j++)vert[j].n.w+=x0/3.4f;
 }
}
void curb(int i,float from,float to,float x,float w,float h,int mode){
 for(float s=from;s<to-.02;s+=1.3){
   auto a=road[i].at(s,x,h*.5f).p,b=road[i].at(min(to,s+1.3f),x,h*.5f).p;
   V c=mode==1?rgb(0xada998):int((s-from)/1.3f+.5)%2?rgb(0x292a28):mode==2?rgb(0xe2b744):porcelain;
   beam(a,b,w,h,CURB,c);
 }
}
void lamp(int n,int i,float s,float offset,float h=11){
 auto a=road[i].at(s,offset);auto p=a.p;
 tube(p,p+up*h,.135,STEEL,granite,10,.064);
 tube(p,p+up*.98,.205,TRIM,graphite,10,.14);
 for(float k:{-1.f,1.f}){
  V b=p+up*(h+1.95f)+a.r*k*4.5;
  tube(p+up*(h-.46f),b,.056,STEEL,silver,7,.032);tube(p+up*(h-.96f),b-a.r*k*1.2f-up*.61f,.028,STEEL,silver,6);
  box3(b,a.r*1.54f,up*.135f,a.d*.28f,STEEL,granite);
  box3(b-up*.073f,a.r*1.32f,up*.024f,a.d*.23f,STONE,porcelain);
 }
 if(n%4==0)box3(p+up*4.96f,a.r*.1f,up*3.3f,a.d*.78f,WALL,rgb(0x96362b));
}
#include "junction.inc"
void street(){
 box(v(0,-.45,610),v(2450,.72,2200),PLAZA,rgb(0xb7b2a7));
 for(int i:{0,3}){
  float w=i==0?5.1f:6.53f;
  strip(i,0,road[i].len(),-w-.6,w+.6,0,ROAD,rgb(0x595754));
  for(float x=-w+3.4;x<w-.5;x+=3.4){
   for(float s=2.4;s<road[i].len();s+=9.3){
    float z=road[i].point(s).z;
    if((z>463&&z<496)||(z>685&&z<860))continue;
    strip(i,s,s+3.56,x-.072,x+.072,.014,ASPHALT,porcelain);
   }
  }
  for(float k:{-1.f,1.f})for(float s=1;s<road[i].len()-2;s+=2){
   auto a=road[i].at(s);
   if((k<0&&i==0&&a.p.z>453&&a.p.z<507)||(a.p.z>682&&a.p.z<860)||(a.p.z>465&&a.p.z<499))continue;
   strip(i,s,s+2,k*w-.071,k*w+.071,.012,ASPHALT,porcelain);
  }
  float e=i==0?805:road[i].len();
  if(i==0){
    strip(i,0,584,-7.7,-5.35,.009,ROAD,rgb(0x4b7969));
    strip(i,636,e,-7.7,-5.35,.009,ROAD,rgb(0x4b7969));
    strip(i,0,584,-7.63,-7.52,.015,ASPHALT,porcelain);
    strip(i,636,e,-7.63,-7.52,.015,ASPHALT,porcelain);
    strip(i,0,584,-15.2,-7.72,.16,PLAZA,rgb(0xc9c0ad));
    strip(i,633,e,-15.2,-7.72,.16,PLAZA,rgb(0xc9c0ad));
    strip(i,12,582,-10.2,-9.92,.168,STONE,rgb(0xd2b75e));
    for(float s=160;s<e;s+=5.6){
      auto a=road[i].at(s,-5.51);
      if((a.p.z>450&&a.p.z<510)||(a.p.z>190&&a.p.z<238))continue;
      box3(a.p+up*.079,a.r*.32,up*.146,a.d*1.91,CURB,rgb(0x989587));
      box3(a.p+up*.155,a.r*.24,up*.019,a.d*1.69,STONE,pine);
    }
    for(auto q:vector<U>{U{0,315},U{365,581},U{635,803}})curb(i,q.x,q.y,-7.67,.26,.24,0);
    for(auto q:vector<U>{U{0,581},U{629,813}})curb(i,q.x,q.y,5.48,.28,.32,1);
  }else curb(i,610,e,-7.13,.32,.26,0);
 }
 for(int i:{1,2}){
   strip(i,0,road[i].len(),-2.05,2.05,.013,ROAD,rgb(0x615956));
   for(float s=0;s<road[i].len()-2;s+=2){
     auto a=road[i].at(s);float z=a.p.z;
     if(z>693&&z<860)continue;
     strip(i,s,s+2,-1.77,-1.64,.022,ASPHALT,rgb(0xd5a55a));
   }
 }
 // Shared paved carriageway around the island
 V hub=v(11.3,-.022,775.6);
 for(int j=0;j<256;j++){
   auto polar=[](float a){return v(sinf(a),0,cosf(a));};
   V d=polar(j*pi/128),b=polar((j+1)*pi/128);
   quad(hub+d*44,hub+d*68,hub+b*68,hub+b*44,ROAD,rgb(0x585755),up,6,2);
   beam(hub+d*49.44+up*.16,hub+b*49.44+up*.16,.41,.35,CURB,j%2?porcelain:graphite);
 }
 strip(0,801,991,-6.1,6.1,.004,ROAD,rgb(0x595754));
 // Faded red bus guidance lines on the western quadrant.
 for(float off:{2.38f,3.69f}){
   strip(0,886,971,off,off+.56,.027,ASPHALT,rgb(0x9d5c50),.77);
 }
 strip(0,945,985,-4.81,-4.69,.024,ASPHALT,rgb(0xc8a561));
 strip(0,945,985,-5.12,-5.01,.024,ASPHALT,porcelain);
 for(float z:{476.8f,488.5f}){
   for(int j=0;j<22;j++)box(v((z<480?-.34f:16.35f)+j*.796,.033,z),v(.41,.019,4.15),ASPHALT,porcelain);
 }
 box(v(4.5,.019,469.6),v(11,.023,.52),ASPHALT,porcelain);
 box(v(-12,-.041,483),v(174,.056,24),ROAD,rgb(0x605d59));
 junction();
 signalArm(v(-3.7,0,469),1,4.65,6.27);
 signalArm(v(10.78,0,469),-1,2.42,6.62);
 signalArm(v(-11.6,0,697),1,4.46,6.61);
 signalArm(v(5.1,0,697),-1,3.51,6.65);
 box(v(-3.29,.023,697.15),v(12.5,.012,.438),ASPHALT,porcelain);
 for(int i=0;i<20;i++){
   float s=145+i*33.7,z=road[1].point(s).z;
   if(z<469||z>669)lamp(i,1,s,3.08);
 }
 for(int j=0;j<4;j++){
   auto a=road[0].at(127.5);
   if(j==0){
     for(float k:{-1.f,1.f})tube(a.p+a.r*8.35*k,a.p+a.r*8.35*k+up*7,.149,STEEL,granite,10);
     for(float y:{5.82f,6.95f})tube(a.p-a.r*8.35+up*y,a.p+a.r*8.35+up*y,.12,STEEL,silver,9);
     for(int k=0;k<16;k++)beam(a.p+a.r*(float(k)-8)+up*(k%2?6.95:5.82),a.p+a.r*(float(k)-7)+up*(k%2?5.82:6.95),.083,.083,STEEL,silver);
   }else{
     V q=a.p+a.r*(j-2.f)*3.6+up*6.44-a.d*.27;
     box3(q,a.r*3.4,up*1.98,a.d*.12,WALL,rgb(0x0d4489));
     label(q+up*.34-a.d*.071,a.r*3.34,.576,j==1?6:j==2?4:5,one);
     q-=a.d*.074+up*.43;
     beam(q,q+up*.31,.081,.08,STONE,porcelain);
     tri(q-a.r*.23,q+a.r*.23,q-up*.26,STONE,porcelain);
   }
 }
}
