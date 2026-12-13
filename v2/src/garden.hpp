#pragma once
#include "island.hpp"
int canopy[5],hedge,fanPalm,shrubs,flowers,perennial;
void spray(V p,V extent,int n,float size,V base){
 for(int i=0;i<n;i++){
   float a=ran(-pi,pi),b=ran(-1,1),sr=sqrtf(1-b*b);
   V u=v(sinf(a)*sr,b,cosf(a)*sr),q=p+u*extent*cbrtf(rnd());
   V forward=unit(u+v(ran(-1,1),ran(-.57,.31),ran(-1,1))),side=unit(simd::cross(forward,up));
   float l=ran(.46,1.3)*size;
   V c=base*ran(.68,1.21)*(1+.28*b);
   V tip=q+forward*l-up*l*.27;
   V mid=mix(q,tip,.46)+up*l*.153;
   tri(q,mid+side*l*.32,tip,LEAF,c);tri(q,mid-side*l*.32,tip,LEAF,c*.92);
 }
}
void tree(float radius,float rise){
 V stem=v(ran(-.35,.35),rise,ran(-.32,.32));
 V wood=rgb(0x675842);
 tube(v(0,0,0),stem*.36,.22,TRIM,wood,10,.16);
 tube(stem*.36,stem,.166,TRIM,wood,10,.061);
 for(int i=0;i<13;i++){
   V d=radial(i*2.4f);
   V root=stem*ran(.46,.95);
   V fork=stem+d*ran(.62,1.32)+up*ran(-.75,1.31);
   tube(root,fork,.087,BRUSH,wood,7,.048);
   for(int j=0;j<3;j++){
     V end=fork+radial(i*2.4f+ran(-.82,.82))*radius*ran(.15,.61)+up*ran(.4,1.9);
     tube(fork,end,.049,BRUSH,wood,6,.018);
     for(int k=0;k<4;k++){
       V q=end+v(ran(-1,1),ran(-.4,.6),ran(-1,1));
       tube(end,q,.024,TRIM,wood,4,.005);
       V green=mix(rgb(0x374c21),rgb(0x688440),rnd())*(.65+.14*(q.y-rise));
       spray(q,v(.97,.58,.94),65,.34,green);
     }
   }
 }
}
void palm(){
 V top=v(.36,10.9,0);
 for(int j=0;j<40;j++)tube(top*(j/40.f),top*((j+1)/40.f),.222-j*.0017,BRUSH,rgb(0x887d68)*ran(.7,1),9,.204-j*.0017);
 for(int i=0;i<23;i++){
   V d=radial(i*2.4),s=simd::cross(up,d);
   float bend=i/22.f;
   auto tip=[&](float u){return top+d*u*(3.9-1.55*bend)+up*(5.4*u-(7.2-5.6*bend)*u*u);};
   V c=mix(rgb(0x34471b),rgb(0x738f39),rnd());
   for(int j=0;j<32;j++){
     float t=j/32.f;
     V a=tip(t),b=tip(t+.03125);
     beam(a,b,.036,.031,PLANT,c);
     for(float k:{-1.f,1.f}){
       V end=a+(d*.62+s*k*ran(.47,.74)-up*ran(.53,.91))*sinf(pi*t+.02);
       tri(a,b,end,LEAF,c*ran(.71,1.26));
     }
   }
 }
}
void vegetation(){
 for(int j=0;j<5;j++){canopy[j]=beginMesh();tree(3.1+j*.37,4.7+.71*j);endMesh();}
 fanPalm=beginMesh();palm();endMesh();
 hedge=beginMesh();
 box(v(0,.347,0),v(1.24,.61,2.74),PLANT,rgb(0x354d23));
 for(int i=0;i<8;i++)spray(v(0,.59,i*.36-1.31),v(.81,.37,.58),105,.179,rgb(0x597330));
 endMesh();
 shrubs=beginMesh();
 for(int j=0;j<14;j++)spray(v(0,.35+.106*j,0),v(.74-.033*j,.33,.72-.032*j),58,.147,rgb(0x455f2b));
 endMesh();
 flowers=beginMesh();
 for(int j=0;j<33;j++)spray(v(ran(-.5,.5),ran(.3,.64),ran(-1.4,1.4)),v(.245,.22,.28),12,.121,j%3==0?rgb(0xc84e2a):rgb(0x758b31));
 endMesh();
 perennial=beginMesh();
 for(int j=0;j<160;j++){
   V r=radial(j*2.4),q=simd::cross(r,up);
   V a=v(ran(-.3,.3),.035,ran(-1.25,1.25)),b=a+r*ran(.12,.39)+up*ran(.22,.58);
   tri(a-q*.039,a+q*.039,b,LEAF,mix(rgb(0x4f6322),rgb(0x8e9f3b),rnd()));
 }
 endMesh();
 auto plantTree=[&](V p,float scale){float h=ran(.82,1.42)*scale;place(canopy[gen()%5],p,ran(0,6.28),one,v(h,scale,h));};
 for(int s=102;s<808;s+=3){
   auto a=road[0].at(s,-8.8,.22);
   if((a.p.z>190&&a.p.z<241)||(a.p.z>453&&a.p.z<514))continue;
   if(a.p.z>65)place(hedge,a.p,a.yaw,one,v(.71,.74,1.06));
   if(a.p.z<88)place(flowers,a.p+up*.75,a.yaw,one,v(1.23,.72,1.09));
   if(s%15==0&&a.p.z>77)plantTree(a.p,ran(.57,.93));
   if(a.p.z>17&&a.p.z<170){
     place(shrubs,a.p+up*.66,a.yaw,one,v(1.36,ran(.62,1.1),1.93));
     place(flowers,a.p+up*1.03,a.yaw,one,v(1.49,.86,1.16));
     if(s%12==0)plantTree(a.p-a.r*2.43,ran(.84,1.47));
   }
   if(s%21==0&&a.p.z<50)plantTree(a.p-east*3,1.24);
   if(s%24==0&&a.p.z>290&&a.p.z<658)place(fanPalm,a.p-a.r*6,a.yaw,one,one*ran(.8,1.31));
 }
 for(int s=126;s<834;s+=3){
   auto a=road[1].at(s,3.51,.03);
   if((a.p.z>469&&a.p.z<507)||(a.p.z>506&&a.p.z<660))continue;
   place(hedge,a.p,a.yaw,one,v(1.46,1.15,1.05));
   if(s%6==0)place(shrubs,a.p+up*.62,a.yaw,one,one*ran(.88,1.71));
   if(s%24==0&&s%5)plantTree(a.p+up*.15,ran(.51,.86));
 }
 for(int i=0;i<100;i++){
   float z=i*7.41;
   V p=v(42.4f+ran(-2,4),.05,z);
   if(z<220||z>342)plantTree(p,ran(.69,1.21));
   if(i%3==0&&z>81)plantTree(v(-20-ran(0,5),0,z),ran(.75,1.21));
 }
 for(int s=810;s<1020;s+=3){
   Axis a=road[0].at(s,-7.85,.16);
   if(a.p.z<705)continue;
   if(s<967&&s>943)continue;
   place(perennial,a.p,a.yaw,one,v(1.84,1.19,1.32));
   if(s%15==0)plantTree(a.p-5.f*a.r,ran(.75,1.16));
 }
 for(float x=-99;x<9;x+=11.43){
    place(fanPalm,v(x,0,837.6),ran(0,6),one,one*ran(.91,1.52));
    if(x< -20)place(shrubs,v(x,0,831),0,one,one*1.38);
 }
 for(int s=0;s<68;s++){
   float z=680+s*2.44;
   if(z<803){
     place(hedge,v(-83,.08,z),0,one,v(1.6,2.21,1));
     place(flowers,v(-82,.31,z),0);
     if(s%4==0)plantTree(v(-84,0,z),1.07);
   }
   place(hedge,v(81,.12,z),0);
   if(s%4==0)plantTree(v(81,0,z),1.29);
 }
 for(float x=-116;x<161;x+=11.7)if(fabsf(x)>34){
   plantTree(v(x,0,868),.92);plantTree(v(x,0,919),1.2);
 }
}
void easternPlanting(){
 for(int j=0;j<75;j++){
   float z=703+j*2.52;
   if((z>744&&z<825)||z>860){
     if(j%3==0)place(canopy[gen()%5],v(ran(98,123),0,z),ran(0,6),one,v(1.67,ran(1.25,2.53),1.81));
     place(hedge,v(90,.14,z),0,one,v(1.43,1.56,1.06));
     if(j%6==0)place(fanPalm,v(88,0,z),j*.87,one,one*ran(.82,1.48));
     if(j%2==0)place(shrubs,v(89,.22,z),0,one,v(1.63,1.38,1.84));
   }
   if(j%2)place(canopy[gen()%5],v(ran(167,227),0,z),ran(0,6),one,v(1.87,ran(1.42,2.36),1.93));
 }
}
