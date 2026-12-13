#pragma once
#include "garden.hpp"
void guardPlants(){
 int trimmed=0;
 for(int id=canopy[0];id<=perennial;id++){
   auto& list=meshes[id].poses;
   std::erase_if(list,[&](const Pose& pt){
      for(int k=0;k<4;k++)for(unsigned j=0;j<road[k].pts.size();j+=2){
         float width=k==0?5.79f:k==3?6.9f:2.12f;
         V d=road[k].pts[j]-pt.P.xyz;
         if(d.x*d.x+d.z*d.z<width*width){trimmed++;return true;}
      }
      return false;
   });
 }
 fprintf(stderr,"Removed %d vegetation instances overlapping roadway buffers\n",trimmed);
}
void details(){
 for(int i=0;i<215;i++){
   float s=i*3.32+107;
   auto a=road[0].at(s,-8.78);
   float z=a.p.z;
   if(z<89){
    box3(a.p+up*.607,a.r*1.57,up*.94,a.d*3.36,STONETILE,rgb(0xd8d4c6));
    box3(a.p+up*1.02,a.r*1.63,up*.083,a.d*3.36,STONE,porcelain);
   }
   if((z>54&&z<183)||(z>240&&z<440)||(z>539&&z<689)){
    V c=a.p-a.r*(z<146?3.4f:4.95f);
    float height=(z<146?2.64f:1.08f);
    box3(c+up*(height*.5),a.r*.55,up*height,a.d*3.47,STONETILE,rgb(z<146?0xa59b88:0xb9b29f));
    box3(c+up*height,a.r*.62,up*.105,a.d*3.45,STONE,rgb(0xa09b8f));
    V p=c+up*height;
    for(int j=0;j<22;j++){
      V base=p+a.d*(j*.151-1.66);
      beam(base,base+up*1.12,.042,.042,STEEL,graphite);
    }
    beam(p+up*1.08-a.d*1.7,p+up*1.08+a.d*1.7,.082,.068,STEEL,graphite);
   }
 }
 for(int i=0;i<166;i++){
   float s=i*4.11+112;
   auto a=road[0].at(s,5.39);
   if(a.p.z>465&&a.p.z<507)continue;
   box3(a.p+up*.33,a.r*.25,up*.54,a.d*4.07,CURB,rgb(0xa3a093));
   box3(a.p+up*.614,a.r*.28,up*.064,a.d*4.09,STONE,rgb(0xbaa55f));
   for(int j=0;j<3;j++){
      V p=a.p-a.r*.137+a.d*(j*1.29-1.3)+up*.39;
      tube(p-a.r*.012,p+a.r*.017,.068,BRUSH,graphite,7,-1,true);
   }
 }
 for(int i=0;i<20;i++){
  V p=v(-8-i*.91,0,215);
  tube(p,p+up*.73,.061,STEEL,graphite,8);
  tube(p+up*.57,p+up*.68,.063,STONE,porcelain,8);
 }
 for(float z:{252.f,406.f}){
  V p=v(z<450?-5:-10,0,z);
  tube(p,p+up*7.66,.147,STEEL,graphite,8);
  for(int k=0;k<4;k++){
    box(p+up*(6.97-.91*k),v(3.34,.88,.23),STEEL,silver);
    label(p+up*(6.97-.91*k)-north*.137,east*3.25,.815,z<300?(k==0?40:k==1?11:k==2?8:10):(k==0?41:k==1?11:k==2?10:38),k==0?v(2,.12,.04):one);
  }
 }
 for(int k=0;k<3;k++){
    V p=v(6.7-.59*k,6.82,639+21*k);
    tube(p-up*6.82,p,.056,STEEL,granite,7);
    box(p,v(1.26,1.26,.085),STONE,rgb(0xefa724));
    for(float j:{-1.f,1.f})beam(p+v(-.32,0,-.058),p+v(.29,j*.56,-.058),.24,.22,TRIM,black);
 }
 for(float y:{13.f,16.f}){
   beam(v(-90,y,839.6),v(-31,y,842.6),.84,.64,STONE,rgb(0xb59d84));
 }
 band(v(-61,12.43,842),v(62,14,8),-.055,SHOPS,teal,2.22,5.2);
 band(v(-61,22.8,845),v(63,7.4,13),-.055,STONETILE,rgb(0xc0a48b),2.3,1.8);
 band(v(-61,6.2,841),v(62,3.6,8),-.055,STONETILE,rgb(0xceb69a),2.7,1.7);

 for(int i=0;i<22;i++){
    V p=v(-91+i*2.86,0,836.35+i*.151);
    box(p+up*12.7,v(.18,23.9,.28),STEEL,rgb(0x857e74));
    if(i%2==0){
       tube(p-east*1.2,p-east*1.2+up*16.2,.044,STEEL,porcelain,6);
       box(p+v(-.52,15.75,0),v(1.26,.41,.035),WALL,rgb(0xb62924));
       box(p+v(-.52,15.34,0),v(1.26,.41,.035),WALL,porcelain);
    }
 }
 for(float z:{151.f,267.f}){
    V p=v(z>220?42:41,0,z);
    tube(p,p+up*12,.79,STEEL,graphite,14);
    box(p+up*15,v(27,9,.62),WALL,graphite);
    label(p+v(0,15,-.34),east*17.3,2.41,z>220?9:38,one);
 }
}
