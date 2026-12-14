#pragma once
#include "coaches.hpp"
int riders[3],walkers[4],smaller;
void bus(){
 V blue=rgb(0x125aa7),aqua=rgb(0x2399d2);
 box(v(0,1.55,0),v(2.31,2.51,11.97),WALL,blue);
 box(v(0,2.12,0),v(2.46,1.85,11.87),TRIM,black);
 box(v(0,3.064,0),v(2.38,.17,11.82),WALL,porcelain);
 box(v(0,3.237,-1.83),v(1.86,.291,4.15),RIDGE,silver);
 if(winter){
   box(v(0,3.181,0),v(2.392,.077,11.84),POWDER,one);
   ball(v(0,3.389,-1.83),v(.939,.102,2.079),POWDER,one,6,18);
 }
 for(int i=0;i<14;i++)box(v(0,3.394,-3.1+i*.183),v(1.62,.02,.043),TRIM,graphite);
 for(float d:{-1.f,1.f}){
   float x=d*1.222;
   for(float z:{-5.847f,5.847f})tube(v(x*.94,.34,z),v(x*.94,3.02,z),.091,STEEL,blue,12);
   for(int j=0;j<13;j++){
      float z=-5.52+j*.914;
      bool door=j==1||j==2||j==6||j==7||j==11||j==12;
      V p=v(x,2.198,z);
      box(p,v(.056,1.29,.883),TINT,navy);
      if(door){
        box(v(x,1.39,z),v(.053,.36,.886),TRIM,black);
        box(v(x+d*.032,1.91,z),v(.018,1.86,.054),STEEL,pewter);
        box(v(x+d*.036,1.73,z),v(.015,.12,.883),WALL,rgb(0xf4c54a));
      }
      box(v(x,1.134,z),v(.074,.211,.906),WALL,door?blue:porcelain);
      box(v(x,2.951,z),v(.081,.117,.916),WALL,aqua);
   }
   for(int j=0;j<120;j++){
     float z=j*.098-5.83;
     float a=min(abs(z+2.69f),abs(z-3.31f));
     float y=a<.6f?.525f+sqrtf(.36f-a*a):.302f;
     box(v(x,(y+1.09)*.5,z),v(.071,1.095-y,.1),WALL,blue);
     if(y<.8)box(v(x+d*.041,y+.156,z),v(.026,.128,.103),WALL,aqua);
   }
   label(v(d*1.271,.822,0),north*d*3.52,.521,2,one);
   box(v(.016,2.174,d*5.979),v(2.241,1.29,.037),TINT,black);
   box(v(0,1.393,d*5.998),v(2.31,.184,.012),WALL,aqua);
   label(v(0,2.956,d*6.009),east*(-d*1.91),.315,3,v(2.6,1.15,.24));
   label(v(0,.67,d*6.002),east*(-d*.64),.155,42,v(1,.714,.09));
   label(v(0,1.395,d*6.017),east*(-d*1.65),.207,2,one);
   box(v(d*.98,.878,-6.005),v(.175,.72,.041),TRIM,rubber);
   for(int j=0;j<3;j++)tube(v(d*.98,.68+.2*j,-6.026),v(d*.98,.68+.2*j,-6.05),.071,TRIM,j==2?rearRed:pewter,12,-1,true);
   box(v(d*.916,.754,6.012),v(.451,.184,.053),STEEL,pale);
   tube(v(d*1.109,2.78,5.95),v(d*1.418,2.74,6.19),.031,TRIM,rubber);
   box(v(d*1.421,2.456,6.196),v(.183,.532,.16),TRIM,graphite);
 }
 for(int i=0;i<6;i++)box(v(0,.84+i*.071,-5.999),v(1.67,.04,.022),TRIM,gunmetal);
}
#include "vario.hpp"
void pedestrian(int i){
 V shirt=rgb(i==0?0x66829b:i==1?0xf4ead4:i==2?0x674944:0x96a89b),skin=rgb(0xa57048);
 ball(v(0,1.556,0),v(.099,.132,.106),WALL,skin,7,10);
 ball(v(0,1.614,-.015),v(.102,.086,.108),TRIM,black,7,10);
 if(winter){
    V wool=rgb(i==1?0xc32b31:i==3?0x906332:0x2a4552);
    ball(v(0,1.662,0),v(.121,.119,.124),WALL,wool,7,10);
    ball(v(0,1.766,-.014),one*.043,TRIM,porcelain,4,7);
    tube(v(0,1.342,0),v(0,1.458,0),.149,TRIM,wool,12,.117,true);
    tube(v(0,.74,0),v(0,1.317,0),.195,WALL,shirt*.66f,12,.188,true);
 }
 if(i==2)ball(v(0,1.536,-.065),v(.122,.193,.121),WALL,rgb(0x9b7b74),8,12);
 tube(v(0,.822,0),v(0,1.357,0),.149,WALL,shirt,10,.181,true);
 tube(v(0,1.32,0),v(0,1.46,0),.091,WALL,skin,8);
 for(float d:{-1.f,1.f}){
   V elbow=v(d*.21,1.064,0);
   tube(v(d*.152,1.337,0),elbow,.069,WALL,shirt,8,.058,true);
 }
}
void publicFleet(){
 coach[7]=beginMesh();bus();endMesh();
 coach[6]=beginMesh();matic();endMesh();
 for(int i:{6,7}){wheel[i]=beginMesh();alloy(i);endMesh();}
 for(int i=0;i<3;i++){riders[i]=beginMesh();rider(i);endMesh();}
 for(int i=0;i<4;i++){walkers[i]=beginMesh();pedestrian(i);endMesh();}
 taxiLamp=beginMesh();
 box(v(0,1.766,.035),v(.434,.117,.171),WALL,porcelain);
 label(v(0,1.766,-.055),east*.407,.111,31,one);
 for(float d:{-1.f,1.f})label(v(d*.87,.849,.694),north*d*.711,.147,30,v(.7,.92,1));
 endMesh();
}
void bike(V p,float yaw,V colour,float dist,int brand,float steer=0){
 place(coach[6],p,yaw,colour);place(riders[brand],p,yaw);
 for(int i=0;i<2;i++){
   float r=models[6].radius();
   place(wheel[6],p+up*r+radial(yaw)*(i?.666f:-.611f),yaw+(i?steer:0),one,one,dist/r);
 }
}
