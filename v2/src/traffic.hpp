#pragma once
#include "cyclists.hpp"
int cabinId;
void interior(){
 V graphite=rgb(0x42403e),stitch=rgb(0x9d8062);
 // Eye is 370 mm to the right of centre. Front defroster lip and instrument brow.
 for(int i=0;i<64;i++){
   auto p=[](float x,float u){return v(x,-.345+.058*u+.012*sinf(4.9*u)-.034*powf(x+.37,2),.31+.817*u-.146*powf(x+.37,2));};
   float a=-1.29f+i*1.84f/64,b=-1.29f+(i+1)*1.84f/64;
   for(int j=0;j<8;j++){
     float u=j/8.f,w=u+.125f;
     quad(p(a,u),p(b,u),p(b,w),p(a,w),INTERIOR,graphite);
   }
   tube(p(a,.773)+up*.003,p(b,.773)+up*.003,.003,INTERIOR,stitch,5);
   tube(p(a,.981),p(b,.981),.017,INTERIOR,rubber,7);
   if(i>12&&i<49){
     V q=p(a,.906);
     box(q+up*.004,v(.027,.005,.064),INTERIOR,black);
     beam(q-up*.002-north*.027,q+up*.009+north*.024,.003,.004,INTERIOR,graphite);
   }
 }
 ball(v(.005,-.385,.594),v(.304,.202,.276),INTERIOR,rubber,12,30);
 box(v(-.436,-.303,.573),v(.295,.228,.044),INTERIOR,graphite);
 box(v(-.436,-.296,.546),v(.267,.199,.018),INTERIOR,black);
 for(int j=0;j<76;j++){
   auto p=[](int i){return v(.177*cosf(i*pi/38),-.343+.177*sinf(i*pi/38),.368-.064*sinf(i*pi/38));};
   tube(p(j),p(j+1),.018,INTERIOR,rubber,8);
 }
 for(float x:{-.992f,.481f}){
   V a=v(x,-.375,.995),b=v(x*.975,.487,-.031);
   beam(a,b,.054,.062,INTERIOR,rubber);
   beam(a+east*.014,b+east*.014,.05,.061,INTERIOR,granite);
 }
 box(v(.497,-.396,.211),v(.097,.166,1.45),INTERIOR,rubber);
 ball(v(.638,-.246,.693),v(.145,.098,.112),INTERIOR,graphite,15,36);
 // A slightly convex, inboard-facing side mirror.
 for(int i=0;i<48;i++){
   auto ring=[](int k,float f){float a=pi*k/24;float dx=.124*cosf(a)*f;return v(.624+.84*dx,-.244+.072*sinf(a)*f,.559-.54*dx+.007*f*f);};
   for(int j=0;j<9;j++)quad(ring(i,j/9.f),ring(i+1,j/9.f),ring(i+1,(j+1)/9.f),ring(i,(j+1)/9.f),CHROME,pewter);
   tube(ring(i,1),ring(i+1,1),.009,INTERIOR,rubber,6);
 }
 tube(v(.484,-.299,.696),v(.636,-.296,.625),.038,INTERIOR,rubber,12);
}
struct Motion{int kind;Axis axis;float s,steer,roll;};
V paintwork(int i){
 constexpr int swatch[]={0xf8f5eb,0x26292b,0xb8b8b5,0x555b5d,0xf2f1e9,0x202325,0x617282,0xe6e4dd,0x863437,0x797c77,0x292d30,0xf2f2ed};
 return rgb(swatch[(i+12000)%12]);
}
void traffic(float t,V eye){
 float pos=station(t);
 auto ego=driver(t);
 if(!survey)place(cabinId,ego.p,ego.yaw);
 static FILE* audit=getenv("AUDIT")?fopen("build/vehicles.csv","w"):nullptr;
 int count=0;
 auto auditAt=[&](int k,V p,float yaw,int lane){
   if(audit)fprintf(audit,"%.4f,%d,%d,%d,%.4f,%.4f,%.5f,%.3f,%.3f\n",t,count,lane,k,p.x,p.z,yaw,models[k].length,models[k].width);
   count++;
 };
 auditAt(0,road[0].at(pos).p,ego.yaw,0);
 auto car=[&](int route,float s,float offset,int kind,int shade,float seed,bool brake=false,bool turn=false){
   Road& path=road[route];
   if(s<7||s>=path.len()-8)return;
   if(route==1)offset-=.71f*smooth(599,657,s)*smooth(832,781,s);
   if(route==3)offset-=1.46f*smooth(454,510,s)*smooth(602,542,s);
   auto a=path.at(s,offset);
   float radiusAdjust=1.f;
   float kappa=(path.at(s+4).yaw-path.at(s-4).yaw)/8.f;
   if(abs(kappa)<.14)radiusAdjust=1.f-kappa*offset;
   if(simd::length_squared(a.p-eye)>360*360)return;
   float steer=(path.at(s+3).yaw-path.at(s-3).yaw)*models[kind].wheelbase/(6*radiusAdjust);
   if(abs(steer)>.6)steer=0;
   auditAt(kind,a.p,a.yaw,route);
   if(afterDark&&simd::length_squared(a.p-eye)<110*110){
      auto model=models[kind];
      bool front=simd::dot(eye-a.p,a.d)>0;
      V p=a.p+a.d*(model.length*.5)*(front?1.f:-1.f);
      if(kind==6){
         traveling.push_back({f(p+up*.74,3),f(front?v(.47,.49,.51):v(.51,.012,.002))});
      }else for(float sign:{-1.f,1.f}){
         V center=p+up*(front?.82f:1.03f)+a.r*model.width*.367*sign;
         V c=front?v(1.22,1.30,1.38):(brake?v(2.93,.046,.018):v(.793,.009,.003));
         if(turn&&sign>0&&fmodf(t+seed,1.01)<.46)c=v(2.29,.625,.036);
         traveling.push_back({f(center,3),f(c)});
      }
   }
   if(kind==6){bike(a.p,a.yaw,paintwork(shade),s,(shade+1200)%3,steer);return;}
   float bounce=.006f*sinf(9*t+seed)+.002f*sinf(17*t+seed*4);
   driveCar(kind,a.p,a.yaw,shade==99?rgb(0x499dcc):paintwork(shade),s,steer,bounce,brake,turn&&fmodf(t+seed,1.01)<.46);
   if(shade==99)place(taxiLamp,a.p+up*bounce,a.yaw);
 };
 // Curves are evaluated at each shutter sample. Phase offsets remain continuous across chunk boundaries.
 int left[]={3,4,3,9,5,8,0,3},right[]={1,2,0,8,3,9,5,0},main[]={0,5,4,3,1,9,8,0};
 for(int i=-3;i<8;i++){
   int j=(i+8)%8;
   float phase=i*2.397f;
   float lag=6.25f*sinf(.257*t+phase)+3.61f*sinf(.39*t+.74*phase);
   float slow=smooth(14+i*.53,24+i*.53,t)-smooth(27+i*.68,40+i*.68,t);
   float z=pos+20+51*i-2.64*t+lag-9.6f*slow;
   bool brake=(cosf(.257*t+phase)<-.72&&sinf(.257*t+phase)>.18)||(t>16.3+i*.53&&t<19.3+i*.53);
   car(0,z,-3.39+.056*sinf(.44*t+phase),left[j],j==0||j==5?99:2*j+1,i,brake|| (z>732&&z<759),z>779&&z<834);
   float run=5.2*sinf(.317*t+phase*.7)+5.97*sinf(.175*t+i);
   z=pos+23+55*i+1.29*t+run-6.84f*slow;
   car(0,z,3.405+.051*sinf(.37*t+phase),right[j],j==0?1:j+3,i+.43,z>770&&z<795,z>803&&z<863);
   if(i>=0||i<=-2){
     float delta=6.1f*sinf(.265*t+i*.78)+4.77f*sinf(.427*t+i*1.84);
     float pulse=smooth(8+i*.4,22+i*.4,t)-smooth(26+i*.4,36+i*.4,t);
     z=pos+36+64*i+delta-17.62*pulse+8.12*smooth(38,45,t);
     bool slowLamp=(t>11+i*.4&&t<13.64+i*.4)||(t>16.85+i*.4&&t<18.06+i*.4)||(z>746&&z<782);
     car(0,z,.046*sinf(.335*t+phase),main[j],j==0?2:3*j,i+.71,slowLamp,z>803&&z<869);
   }
 }
 for(int i=0;i<5;i++){
   float z=pos+48+107*i+.37*t+3.3*sinf(.398*t+i);
   car(0,z,-1.695+.021*sinf(.92*t+i),6,i+11,i);
   car(0,z-24+.19*t,1.677+.023*sinf(t*.79+i),6,i+7,i);
 }
 // Separate traffic on the return carriageway, and a bus decelerating into Tosari.
 for(int j=0;j<3;j++)for(int i=-9;i<29;i++){
   float z=58*i+j*17.9+(11.8+j*1.26)*t;
   car(3,z,-4.22+3.346*j,(i+31+j)%6,(i+12)*3+j,i+j*.38);
 }
 for(int i=-2;i<15;i++)car(3,95*i+14.7*t+24,-2.553,6,i+8,i);
 float tt=max(0.f,t-24.f),stop=min(6.f,tt);
 float s=348+14*min(t,24.f)+14*stop-7*stop*stop/6;
 float leave=max(0.f,t-43);
 s+=min(leave,8.f)*min(leave,8.f)*.74+max(0.f,leave-8)*11.84;
 car(1,s,0,7,0,1);car(2,639+12*t,0,7,0,2);car(2,907+12*t,0,7,0,2);
 for(int j=0;j<7;j++)cycle(t,j);
 for(int i=0;i<57;i++){
   float s=116+14.6*i+((i%2)?1:-1)*1.16*t;
   auto a=road[0].at(s,-10.98-.42*sinf(i*2.78),.16);
   if(simd::length_squared(a.p-eye)>146*146||s>803||(a.p.z>444&&a.p.z<502))continue;
   a.yaw+=(i%2?0:pi);a.d=radial(a.yaw);a.r=simd::cross(up,a.d);walk(i%4,a,t+.52*i);
 }
}
