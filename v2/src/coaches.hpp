#pragma once
#include "path.hpp"
// Local convention is metres, centre of body at XZ origin, vehicle nose faces +Z.
// The sculpture above the sill is controlled by per-variant hard points.
struct Spec {
 const char *name;
 float length,width,height,wheelbase,clearance,tread,tire,sidewall,rim,rearOverhang;
 float hip,glassBase,frontGlassBase,roofStart,roofEnd,backGlassBase,backGlassTop,curve,waistDrop;
 float radius()const{return .5f*rim*.0254f+tire*sidewall*.00001f;}
 float rear()const{return -.5f*length+rearOverhang;}
 float front()const{return rear()+wheelbase;}
};
Spec models[]={
 {"Kijang Innova Zenix V",4.755,1.850,1.795,2.850,.185,1.575,215,60,17,1.003,1.127,1.114,1.334,.277,-1.954,-2.232,-1.961,.165,.077},
 {"Vellfire 2.5 HEV",5.010,1.850,1.945,3.000,.16,1.600,225,55,19,1.042,1.196,1.127,1.612,.427,-2.230,-2.411,-2.235,.122,.037},
 {"Alphard 2.5 HEV",5.010,1.850,1.945,3.000,.16,1.600,225,55,19,1.042,1.167,1.102,1.604,.464,-2.224,-2.399,-2.233,.132,.043},
 {"Avanza 1.5 G",4.395,1.730,1.700,2.750,.195,1.505,195,60,16,.845,1.065,1.04,1.203,.226,-1.917,-2.094,-1.863,.162,.074},
 {"Kijang Innova Reborn V",4.735,1.830,1.795,2.750,.18,1.540,205,65,16,1.108,1.152,1.102,1.242,.205,-2.037,-2.274,-1.981,.137,.093},
 {"Brio Satya E",3.795,1.680,1.485,2.405,.165,1.475,175,65,14,.642,.984,.987,.919,.076,-1.388,-1.732,-1.405,.184,.087},
 {"Vario 160",1.929,.679,1.088,1.277,.140,0,120,70,14,.354,0,0,0,0,0,0,0,0,0},
 {"Transjakarta rigid",12.0,2.5,3.45,6.0,.21,2.12,295,80,22.5,3.31,0,0,0,0,0,0,0,0,0},
 {"Veloz Q",4.475,1.750,1.700,2.750,.205,1.515,205,50,17,.902,1.094,1.052,1.223,.229,-1.908,-2.155,-1.872,.153,.067},
 {"Fortuner GR Sport",4.795,1.855,1.835,2.745,.225,1.555,265,60,18,1.117,1.195,1.148,1.187,.218,-1.927,-2.267,-1.947,.175,.075}
};
constexpr int types=sizeof(models)/sizeof(Spec);
int coach[types],wheel[types],braking[types],indicator[types],taxiLamp,trimCabin[types];
bool secondaryOnly(unsigned k){return std::find(trimCabin,trimCabin+types,int(k))!=trimCabin+types && int(k)>0;}
V rubber=rgb(0x222427),gunmetal=rgb(0x393d41),pewter=rgb(0xbec3c6),rearRed=rgb(0xac1020),pale=rgb(0xdbd9d2);
void trimLine(const vector<V>& points,float radius,int m,V c,int n=6){
 for(size_t i=1;i<points.size();i++)tube(points[i-1],points[i],radius,m,c,n);
}
void alloy(int k){
 auto s=models[k];float r=s.radius(),b=s.tire*.0005f,R=s.rim*.0127f;
 bool moto=k==6;
 int N=moto?32:48;
 auto pt=[](float a){return v(0,cosf(a),sinf(a));};
 for(float sign:{-1.f,1.f}){
  vector<U> profile={U{0,r},U{b*.62f,r},U{b*.79f,r-.006f},U{b*.945f,r-.025f},U{b,r*.86f},U{b*.964f,R+.016f},U{b*.914f,R}};
  for(int i=0;i<N;i++){
   V a=pt(i*2*pi/N),d=pt((i+1)*2*pi/N);
   for(unsigned j=1;j<profile.size();j++){
    U q=profile[j-1],w=profile[j];
    V x=east*sign;
    auto n=[&](V p){return unit(p*(w.x-q.x)+x*(q.y-w.y));};
    patch(x*q.x+a*q.y,x*q.x+d*q.y,x*w.x+d*w.y,x*w.x+a*w.y,n(a),n(d),n(d),n(a),TYRE,rubber);
   }
   for(float rad:{R+.003f,R-.006f,R+.029f}){
     V offset=east*(sign*b*.991f);
     tube(offset+a*rad,offset+d*rad,.0038,rad>R+.01?TYRE:STEEL,pewter,5);
   }
   if(i%2==0){
     V offset=east*(sign*b);
     beam(offset+a*(R+.035),offset+d*(R+.045),.002,.006,TYRE,graphite);
   }
  }
  V o=east*(b*sign*.82);
  if(!moto)tube(o-east*.006,o+east*.006,R-.007,TRIM,rubber,N,-1,true);
  tube(o+east*.009*sign,o+east*.017*sign,R*(moto?.59f:.77f),STEEL,granite,28,-1,true);
  int n=k==1?10:k==2?14:k==3?5:k==0?5:moto?5:k==8?8:6;
  for(int i=0;i<n;i++){
   V z=pt(i*2*pi/n);
   V start=o+z*.038f+east*.014*sign;
   for(float t:{-.14f,.13f}){
    V p=pt(i*2*pi/n+t);
    V end=o+p*R*.98+east*.015*sign;
    beam(start,end,moto?.012:k==0?.043:k==3?.044:.026,.015,STEEL,t<0?gunmetal:pewter);
    if(!moto)beam(start+east*.006*sign,end+east*.007*sign,.012,.009,STEEL,pewter);
   }
  }
  V c=o+east*.018*sign;
  tube(c,c+east*.009*sign,moto?.028:.054,STEEL,gunmetal,20,-1,true);
  for(int j=0;j<5;j++){
    V p=c+pt(j*2*pi/5)*.034;
    tube(p,p+east*.015*sign,.006,CHROME,silver,7,-1,true);
  }
 }
}
struct Body{
 int k;Spec s;
 float W,L,H,R,belt;
 bool tall,compact,reborn,suv,veloz;
 Body(int i):k(i),s(models[i]),W(s.width*.5),L(s.length*.5-.035),H(s.height),R(s.radius()),belt(s.hip),tall(i==1||i==2),compact(i==5),reborn(i==4),suv(i==9),veloz(i==8){}
 float baseZ(float side)const{return side>0?L-.28f:-L+.215f;}
 float shoulder(float z)const{return belt-s.waistDrop*(z/L+.19f)+.024f*smooth(.35f,1.f,-z/L)-.058f*smooth(s.frontGlassBase,L,z);}
 float flare(float z)const{return max(1-smooth(.12,.63,abs(z-s.front())),1-smooth(.12,.63,abs(z-s.rear())));}
 float flank(float z,float t)const{
   float lower=smooth(.0,.136,t),waist=smooth(.81,.94,t),crease=smooth(.96,1,t);
   float sculpture=.026f*sinf(pi*t)*sinf(6.2*t+.28f*z)+.008f*expf(-930*(t-.74f)*(t-.74f));
   return W-.053f+.026f*lower+.018f*waist-.03f*crease-.012f*sinf(pi*t)+.017f*flare(z)*(1-waist)+sculpture-.010f*(1-waist);
 }
 float floorY(float z)const{
   float y=s.clearance+.044f;
   float u=min(abs(z-s.front()),abs(z-s.rear()));
   float a=R+(suv?.084f:.041f);
   if(u<a)y=max(y,R+sqrtf(a*a-u*u));
   return y;
 }
 V sideAt(float side,float z,float y)const{
   float t=std::clamp((y-s.clearance-.044f)/(shoulder(z)-s.clearance-.044f),0.f,1.f);
   return v(side*flank(z,t),y,z);
 }
 V fascia(float dir,float u,float y,float depth=0)const{
   float x=abs(u),z=baseZ(dir);
   float relief=(dir>0?.28f:.215f)*(powf(x,4.f)*.44f+powf(x,13.f)*.31f+powf(x,30.f)*.25f);
   float wave=.013f+.038f*smooth(.46,.64,y)-.036f*smooth(.82,1.02,y)+.039f*(1-smooth(.24,.39,y));
   if(dir<0&&k==0)wave=.006+.055*smooth(.76,.92,y)*(1-smooth(.96,1.085,y))*(1-smooth(.313,.657,x))+.018*(1-smooth(.518,.848,y));
   if(dir<0&&k!=0)wave+=.018*(1-smooth(.23,.58,x))*smooth(.552,.657,y)*(1-smooth(.823,.911,y));
   if(dir>0)wave+=.031*smooth(.19,.46,x)*smooth(.61,.89,y);
   return v(flank(z,std::clamp((y-s.clearance-.044f)/(shoulder(z)-s.clearance-.044f),0.f,1.f))*u,y,dir*(L-relief-wave*(1-powf(x,5))+depth));
 }
 V topAt(float side,float z,float u)const{
   float t=smooth(s.roofStart,s.frontGlassBase,z),rear=1-smooth(s.backGlassBase,s.roofEnd,z);
   float taper=s.curve*(u*.37+u*u*.63)+.015*t+.033*rear;
   return v(side*(W-.039-taper),shoulder(z)*(1-u)+(H-.061f-.026f*powf(z/L,2))*u,z);
 }
 void cut(V a,V b,float r=.004){tube(a,b,r,TRIM,rubber,5);}
 void shell(){
   vector<float> z;
   for(int j=0;j<=64;j++)z.push_back(baseZ(-1)+(baseZ(1)-baseZ(-1))*j/64);
   for(float axle:{s.rear(),s.front()})for(int i=0;i<35;i++)z.push_back(axle+(R+(suv?.084f:.041f))*cosf(pi*i/34));
   std::sort(z.begin(),z.end());
   for(float d:{-1.f,1.f}){
     for(size_t i=1;i<z.size();i++){
       float a=z[i-1],b=z[i];
       auto pos=[&](float v0,float t){return sideAt(d,v0,max(floorY(v0),s.clearance+.044f+(shoulder(v0)-s.clearance-.044f)*t));};
       const float bands[]={0,.08,.14,.22,.38,.49,.66,.79,.89,.94,.965,1};
       for(int band=0;band<11;band++){
         float t=bands[band],next=bands[band+1];
         auto normal=[&](float x,float u){
           V zaxis=v(d*(flare(x+.014)-flare(x-.014))*.017,0,.028);
           V yaxis=v(d*(flank(x,min(1.f,u+.02f))-flank(x,max(0.f,u-.02f))),.04,0);
           return unit(simd::cross(yaxis,zaxis))*d;
         };
         if(pos(a,next).y<=pos(a,t).y&&pos(b,next).y<=pos(b,t).y)continue;
         patch(pos(a,t),pos(b,t),pos(b,next),pos(a,next),normal(a,t),normal(b,t),normal(b,next),normal(a,next),band==0?TRIM:PAINT,band==0?rubber:one);
       }
       V f0=pos(a,0),f1=pos(b,0);
       quad(f0,f1,f1-east*d*.24,f0-east*d*.24,TRIM,rubber);
       if(f0.y>s.clearance+.057||f1.y>s.clearance+.057){
        tube(f0,f1,suv?.020:.014,(k==0||suv||veloz)?TRIM:PAINT,(k==0||suv||veloz)?rubber:one,7);
        tube(f0+up*.052,f1+up*.052,.013,PAINT,one,6);
       }
     }
     V start=sideAt(d,s.rear()+R+.069,s.clearance+.094),end=sideAt(d,s.front()-R-.067,s.clearance+.094);
     beam(start,end,.058,.053,TRIM,rubber);
     beam(start+up*.012+east*d*.035,end+up*.012+east*d*.035,.013,.018,STEEL,pewter);
     if(suv)beam(start+east*d*.004-up*.061,end+east*d*.004-up*.061,.071,.059,STEEL,graphite);
   }
   box(v(0,(s.clearance+.87)*.5,.013),v(s.width-.621,.87-s.clearance,s.length-.58),TRIM,rubber);
   for(float dir:{-1.f,1.f}){
     float z=baseZ(dir),h=shoulder(z);
     for(int j=0;j<60;j++){
       float a=j/30.f-1,b=(j+1)/30.f-1;
       for(int i=0;i<26;i++){
         float c=s.clearance+.044f+(h-s.clearance-.044f)*i/26;
         float e=s.clearance+.044f+(h-s.clearance-.044f)*(i+1)/26;
         auto norm=[&](float x,float y){return unit(simd::cross(fascia(dir,x+.002,y)-fascia(dir,x-.002,y),fascia(dir,x,y+.002)-fascia(dir,x,y-.002)))*dir;};
         patch(fascia(dir,a,c),fascia(dir,b,c),fascia(dir,b,e),fascia(dir,a,e),norm(a,c),norm(b,c),norm(b,e),norm(a,e),i<1?TRIM:PAINT,i<1?rubber:one);
       }
     }
     for(float side:{-1.f,1.f}){
       float a=s.clearance+.044f;
       quad(fascia(dir,side,a),sideAt(side,z,a),sideAt(side,z,h),fascia(dir,side,h),PAINT,one);
     }
   }
 }
 V cabin(float side,float t,float u){
   float r=s.backGlassBase+(s.roofEnd-s.backGlassBase)*u;
   float f=s.frontGlassBase+(s.roofStart-s.frontGlassBase)*u;
   return topAt(side,r+t*(f-r),u);
 }
 void canopy(){
   for(float sign:{-1.f,1.f}){
     for(int j=0;j<20;j++){
       float a=j/20.f,b=(j+1)/20.f;
       auto cap=[&](float t,float u){
         V l=cabin(-1,t,u),r=cabin(1,t,u);
         V q=mix(l,r,(sign+1)*.5f);
         return q;
       };
       for(int i=0;i<10;i++){
         float u=i*.1f,w=u+.1f;
         V n=unit(v(sign,.18+.6*u,0)),m=unit(v(sign,.18+.6*w,0));
         patch(cap(a,u),cap(b,u),cap(b,w),cap(a,w),n,n,m,m,PAINT,one);
       }
     }
     auto window=[&](float u,float z,float lift){
       V p=topAt(sign,z,u);return p+east*sign*lift;
     };
     float A=s.frontGlassBase-.102,B=tall?.227f:compact?.045f:.146f,C=tall?-1.069f:compact?-.863f:-.982f,D=s.backGlassBase+.157;
     float At=s.roofStart-.045,Bt=B-(tall?.125f:.19f),Ct=C+(tall?.08f:.116f),Dt=s.roofEnd+.145;
     if(k==3||veloz){D+=.068;Dt+=.289;C+=.066;Ct+=.082;}
     if(reborn){D-=.061;Dt+=.147;C-=.121;Ct-=.103;}
     if(k==0){D+=.052;Dt+=.074;C-=.04;Ct-=.045;}
     if(compact){C-=.154;Ct+=.072;}
     if(tall){D-=.076;Dt-=.075;B+=.109;Bt+=.083;}
     if(suv){D-=.029;Dt+=.074;C-=.093;Ct-=.003;}
     // Darkened wrap between the rear side glass and the hatch.
     if(tall||suv){
       for(int j=0;j<20;j++){
         auto returnPt=[&](float u,float t){
            float z=s.backGlassBase+(s.roofEnd-s.backGlassBase)*u;
            float edge=D+(Dt-D)*u+.043;

            return window(u,z+max(.001f,edge-z)*t,.007);
         };
         float u=j*.05,w=u+.05;
         if((suv&&u<.24f)||(tall&&u<.198f)||u>.912f)continue;
         quad(returnPt(u,0),returnPt(u,1),returnPt(w,1),returnPt(w,0),TINT,black);
       }
     }
     auto pane=[&](float z0,float z1,float z2,float z3,float h0,float h1,float h2,float h3){
       auto p=[&](float u,float t,float lift){
         float y=(h0*(1-t)+h1*t)*(1-u)+(h3*(1-t)+h2*t)*u;
         float z=(z0*(1-t)+z1*t)*(1-u)+(z3*(1-t)+z2*t)*u;
         float bend=(1-smooth(.0,.113,t)) - (1-smooth(.0,.113,1-t));
         float curve=(1-smooth(.0,.133,u))*.038+(1-smooth(.0,.14,1-u))*.072;
         if(tall&&z1<B&&z0<C){
           y+=.205f*(1-u);
           z+=.079f*(1-u);
         }
         if(veloz&&z1<B&&z0<C)y+=.046*(1-u);
         return window(y,z+bend*curve,lift);
       };
       for(int j=0;j<9;j++)for(int i=0;i<8;i++){
         const float stops[]={0,.028,.093,.226,.416,.601,.795,.931,.978,1};
         float t=i/8.f,w=(i+1)/8.f,u=stops[j],q=stops[j+1];
         V n=unit(v(sign,.131+.28*u,0)),m=unit(v(sign,.131+.28*q,0));
         patch(p(u,t,.013),p(u,w,.013),p(q,w,.013),p(q,t,.013),n,n,m,m,WINDSCREEN,navy);
         if(i==0||i==7||j==0||j==8){
           auto trim=[&](V a,V b){tube(a,b,.014,TRIM,rubber,6);};
           if(i==0)trim(p(u,t,.018),p(q,t,.018));
           if(i==7)trim(p(u,w,.018),p(q,w,.018));
           if(j==0)trim(p(u,t,.018),p(u,w,.018));
           if(j==8)trim(p(q,t,.018),p(q,w,.018));
         }
       }
     };
     float low=tall?.024:suv?.034:.061;
     pane(B+.045,A,At,Bt+.038,low,low+.049,.824,.953);
     pane(C+.045,B-.045,Bt-.038,Ct+.044,tall?.215f:suv?.238f:veloz?.168f:low,tall?.212f:low,.953,.943);
     if(!compact){
        float rise=reborn?.415f:k==3?.252f:veloz?.241f:tall?.012f:suv?.27f:.177f;
        pane(D,C-.048,Ct-.049,Dt,rise,suv?.243f:veloz?.17f:low,.932f,reborn?.81f:k==3?.79f:tall?.919f:.769f);
     }
     for(auto uv:{U{B,Bt},U{C,Ct}}){
       if(compact&&uv.x==C)continue;
       for(int j=0;j<8;j++){
        auto q=[&](float u,float z){return window(u,uv.x+z+(uv.y-uv.x)*u,.009);};
        float t=j/8.f,w=t+.125f;
        float low=tall?(uv.x==C?.213f:.084f):(suv&&uv.x==C?.237f:.063f);
        t=low+t*(.951f-low);w=low+w*(.951f-low);
        quad(q(t,-.058),q(t,.058),q(w,.058),q(w,-.058),TRIM,rubber);
       }
     }
     for(int j=0;j<42;j++){
       auto bottom=[&](float u){
         float z=A+(D-A)*u;
         float h=low+.025*smooth(.6,.95,u);
         if(z<C)h+=smooth(.002,C-D,C-z)*(reborn?.318f:k==3?.182f:tall?.071f:.119f);
         if(tall)h=low+.185f*smooth(B+.068,B-.058,z)+.025*smooth(C,D,z);
         if(suv)h=low+.203*smooth(B-.08,C+.16,z)+.04*smooth(C,D,z);
         return window(h,z,.026);
       };
       V p=bottom(j/42.f),q=bottom((j+1)/42.f);
       tube(p,q,tall?.012:.008,tall||suv?STEEL:TRIM,tall||suv?pewter:rubber,6);
     }
     for(float z:{A-.13f,B,C}){
       V last={};
       for(int j=0;j<=15;j++){
         float a=j/15.f,t=z+(z==C?.15f*(1-a):z==B?-.04f*(1-a):.08f*(1-a));
         float h0=max(s.clearance+.118f,floorY(t));
         V pt=sideAt(sign,t,h0+a*(shoulder(t)-h0))+east*sign*.0016;
         if(j)cut(last,pt);
         last=pt;
       }
     }
     for(float z:{B+.16f,tall?B-.157f:C+.188f}){
       V p=sideAt(sign,z,shoulder(z)-.101)+east*sign*.012;
       ball(p,v(.017,.028,.112),TRIM,gunmetal,5,12);
       ball(p+east*sign*.021,v(.022,.017,.093),STEEL,pewter,5,10);
     }
     V p=window(.091,A-.112,.003),q=p+v(sign*.116,.075,-.058);
     tube(p,q,.034,TRIM,rubber,8,.028,true);
     ball(q,v(.104,.064,.117),TRIM,rubber,7,12);
     ball(q+up*.017,v(.102,.052,.112),PAINT,one,7,12);
     if(winter)ball(q+up*.063,v(.084,.022,.084),POWDER,one,5,9);
     ball(q-north*.082,v(.085,.043,.018),CHROME,silver,6,12);
     tube(q+v(-.051,.004,.106),q+v(.052,.004,.106),.006,STEEL,porcelain,5);
   }
   for(int i=0;i<24;i++)for(int j=0;j<18;j++){
     auto roof=[&](float u,float t){
       V p=topAt(u,s.roofEnd+(s.roofStart-s.roofEnd)*t,1);
       p.y+=.063*(1-u*u*u*u)+.004*sinf(t*pi);return p;
     };
     float a=i/12.f-1,b=(i+1)/12.f-1,t=j/18.f,w=(j+1)/18.f;
     V n=unit(v(a*a*a*.32,1,0)),m=unit(v(b*b*b*.32,1,0));
     patch(roof(a,t),roof(b,t),roof(b,w),roof(a,w),n,m,m,n,PAINT,one);
     if(winter){
       auto mantle=[&](float x,float y){
        float edge=smooth(0,.144,1-abs(x))*smooth(0,.086,min(y,1-y));
        float depth=(.063f+.011f*sinf(14*x+11*y+k)+.006f*cosf(23*y-21*x))*(k==3?.43f:1.f);
        return roof(x,y)+up*(edge*depth-.004f);
       };
       auto normal=[&](float x,float y){
        return unit(simd::cross(mantle(x,y+.004)-mantle(x,y-.004),mantle(x+.004,y)-mantle(x-.004,y)));
       };
       patch(mantle(a,t),mantle(b,t),mantle(b,w),mantle(a,w),normal(a,t),normal(b,t),normal(b,w),normal(a,w),POWDER,one);
     }
   }
   for(float dir:{-1.f,1.f}){
     bool front=dir>0;
     auto glass=[&](float u,float t){
       V p=cabin(u,front?1:0,t);
       p.y+=.061*(1-u*u*u*u)*t;
       p.z+=dir*(.09+.041*sinf(t*pi))*(1-u*u);
       return p;
     };
     for(int i=0;i<28;i++){
       float a=i/14.f-1,b=(i+1)/14.f-1;
       for(int j=0;j<17;j++){
         float t=j/17.f,w=(j+1)/17.f;
         int m=j==0||j==16||i==0||i==27?TRIM:WINDSCREEN;
         if(!front){
           if(k==0||k==3||veloz||tall){
              if((i==0||i==27)&&(j>13||k==0))m=PAINT;
              if(j==15||((i==1||i==26)&&j>11))m=TRIM;
           }else if(j<2||i==0||i==27||((i==1||i==26)&&j>12))m=PAINT;
         }
         auto n=[&](float u,float v){return unit(simd::cross(glass(u+.01,v)-glass(u-.01,v),glass(u,v+.01)-glass(u,v-.01)))*dir;};
         patch(glass(a,t),glass(b,t),glass(b,w),glass(a,w),n(a,t),n(b,t),n(b,w),n(a,w),m,m==PAINT?one:black);
       }
       auto hood=[&](float u,float t){
         V p=fascia(dir,u,shoulder(baseZ(dir)));
         p=mix(p,glass(u,0),t);
         p.y+=(front?.038:.016)*sinf(pi*t)*(.68+.32*(1-u*u));
         if(front)p.y+=.017*smooth(.45,.69,abs(u))*sinf(pi*t);
         return p;
       };
       for(int j=0;j<8;j++){
         float t=j/8.f,w=t+.125f;
         quad(hood(a,t),hood(b,t),hood(b,w),hood(a,w),PAINT,one);
         if(winter){
            auto flurry=[&](float u,float l){
              float ridge=sinf(pi*l)*smooth(.92,.74,abs(u));
              float thaw=front?.36f+.64f*smooth(.1,.62,abs(u)):.85f;
              return hood(u,l)+up*(ridge*thaw*(.032+.013*sinf(21*u+9*l))-.003);
            };
            quad(flurry(a,t),flurry(b,t),flurry(b,w),flurry(a,w),POWDER,one);
         }
         if(front&&(i==4||i==24))cut(hood(a,t),hood(a,w),.003);
       }
       if(front)cut(hood(a,.016),hood(b,.016),.005);
     }
     if(!front){
       V p=glass(0,.99);
       for(int j=0;j<28;j++){
         float a=j/14.f-1,b=(j+1)/14.f-1;
         auto lip=[&](float u,float w){return glass(u,.988)+v(u*.018,.012-.012*u*u-.012*w,-w*(tall?.16f:.145f-.026f*u*u));};
         quad(lip(a,0),lip(b,0),lip(b,1),lip(a,1),PAINT,one);
         if(winter){
            auto cap=[&](float u,float t){
              return lip(u,t)+up*(smooth(1,.86,abs(u))*(.036+.008*cosf(u*24))*(1.f-.45f*t)-.002f);
            };
            quad(cap(a,0),cap(b,0),cap(b,1),cap(a,1),POWDER,one);
            quad(lip(a,1),lip(b,1),cap(b,1),cap(a,1),POWDER,one);
            quad(lip(a,0),lip(b,0),cap(b,0),cap(a,0),POWDER,one);
         }
         quad(lip(a,1),lip(b,1),lip(b,1)-up*.042,lip(a,1)-up*.042,PAINT,one);
         quad(lip(a,0)-up*.042,lip(b,0)-up*.042,lip(b,1)-up*.042,lip(a,1)-up*.042,TRIM,black);
       }
       box(p+v(0,-.042,-.124),v(.349,.018,.044),TRIM,rearRed);
       V a=glass(.035,.103)-north*.008,b=glass(-.259,.148)-north*.004;
       tube(a,b,.012,TRIM,rubber,6);tube(b-east*.194,b+east*.219,.012,TRIM,rubber,6);
       for(int j=0;j<8;j++){
        float t=.249+j*.076;
        for(int k=0;k<8;k++)tube(glass(-.84+.21*k,t)-north*.002,glass(-.63+.21*k,t)-north*.002,.0014,TRIM,graphite,4);
       }
     }
   }
   if(suv||veloz)for(float d:{-1.f,1.f}){
      auto rail=[&](float t){
         float z=s.roofEnd+.13+t*(s.roofStart-s.roofEnd-.38);
         return v(d*(W-.288f),H-.03-.04f*powf(2*t-1,4),z);
      };
      for(int j=0;j<18;j++){
         V a=rail(j/18.f),b=rail((j+1)/18.f);
         beam(a,b,.051,.038,STEEL,pewter);
         beam(a-up*.027,b-up*.027,.053,.034,TRIM,rubber);
      }
   }
   ball(v(0,H-.029,s.roofEnd+.26),v(.026,.044,.124),PAINT,one,6,10);
 }
 // Body-following polygon, split along the transverse axis to wrap into the lamp corners.
 void panel(float dir,float x0,float x1,float lo0,float lo1,float hi0,float hi1,float thickness,int mat,V col){
   int n=max(3,int(abs(x1-x0)*26));
   auto pt=[&](float i,bool high){
     float t=i/n,x=x0+(x1-x0)*t;
     float y=high?hi0+t*(hi1-hi0):lo0+t*(lo1-lo0);
     return fascia(dir,x,y,thickness);
   };
   for(int i=0;i<n;i++)quad(pt(i,false),pt(i+1,false),pt(i+1,true),pt(i,true),mat,col);
 }
 void rect(float dir,float a,float b,float y,float h,float off,int mat,V c){
    panel(dir,a,b,y-h*.5,y-h*.5,y+h*.5,y+h*.5,off,mat,c);
 }
#include "gate.inc"
#include "tails.inc"
 void rearTrim(){
   if(k==0){zenixGate();return;}
   float y=compact?.638:tall?.761:k==3?.84f:veloz?.793f:suv?.842f:.762f;
   float h=shoulder(baseZ(-1));
   if(suv)rect(-1,-.657,.657,h-.098,.083,.034,TRIM,gunmetal);
   if(veloz)rect(-1,-.52,.52,h-.062,.056,.039,TRIM,rearRed);
   if(reborn)rect(-1,-.557,.557,h-.061,.024,.015,STEEL,pewter);
   if(suv)rect(-1,-.65,.65,h-.086,.027,.021,TRIM,rubber);
   rect(-1,-.338,.338,y+.108,.028,.022,STEEL,gunmetal);
   V mount=fascia(-1,0,y,.024);
   mount.z=min(mount.z,fascia(-1,0,y+.079,.013).z);
   box(mount+north*.012,v(.487,.168,.029),TRIM,rubber);
   int row[]={0,1,22,23,24,25,26,27,28,29};
   label(mount-north*.004,east*.451,.141,row[k],black);
   rect(-1,-.836,.836,s.clearance+.086,.072,.026,TRIM,rubber);
   rect(-1,-.634,.634,s.clearance+.069,.041,.034,STEEL,granite);
   for(float d:{-1.f,1.f}){
     trimLine({fascia(-1,d*.7,h,.009),fascia(-1,d*.751,h-.199,.024),fascia(-1,d*.795,.59,.018),fascia(-1,d*.737,.531,.016),fascia(-1,d*.497,.513,.016),fascia(-1,0,.508,.016)},.005,TRIM,rubber);

     for(int j=0;j<2;j++)ball(fascia(-1,(.31f+j*.422)*d,.421,.021),v(.011,.011,.006),TRIM,gunmetal,5,7);
   }
 }
 void grille(){
   float y=shoulder(baseZ(1))-.059f;
   float upper=tall?.627f:compact?.59f:veloz?.517:k==3?.469f:.46f;
   float lower=tall?.585f:compact?.48f:veloz?.458:k==3?.701f:.549f;
   float top=k==3?y-.112f:y+.023f,bottom=k==0?y-.382f:y-(tall?.616f:.496f);
   auto border=[&](float t){return upper+(lower-upper)*t+(k==0||veloz?.115f*sinf(t*pi):0);};
   for(int j=0;j<16;j++){
     float t=j/16.f,w=(j+1)/16.f,h=top+(bottom-top)*t,h1=top+(bottom-top)*w;
     float a=border(t),b=border(w);
     rect(1,-a,a,(h+h1)*.5,h-h1+.006,.017,TRIM,black);
     for(float d:{-1.f,1.f}){
        tube(fascia(1,a*d,h,.031),fascia(1,b*d,h1,.031),tall?.021:.014,STEEL,k==3?gunmetal:pewter,6);
     }
     if(k==2){
       for(int i=-7;i<=7;i++)rect(1,(i-.34f)*a/7.6f,(i+.34f)*a/7.6f,h,.022,.023,STEEL,(i+j)%2?pewter:granite);
     }else if(k==0||veloz){
       if(j%2)for(int i=-6;i<=6;i++){
         float x=i*(a/6.7f);
         panel(1,x-.044,x,h,h-.017,h+.01,h-.008,.024,STEEL,granite);
         panel(1,x,x+.044,h-.017,h,h-.008,h+.01,.024,STEEL,granite);
       }
     }else if(j%3==0)rect(1,-a,a,h,.024,.026,STEEL,k==1||reborn?pewter:gunmetal);
   }
   if(k==1){
     rect(1,-.713,.713,top-.131,.035,.043,CHROME,pewter);
     rect(1,-.743,.743,top-.196,.058,.042,TRIM,black);
     rect(1,-.68,.68,bottom+.034,.024,.041,STEEL,pewter);
   }
   if(k==0||suv||reborn)rect(1,-.62,.62,s.clearance+.174,.153,.026,TRIM,black);
   rect(1,-.86,.86,s.clearance+.081,.071,.026,STEEL,gunmetal);
   for(float d:{-1.f,1.f}){
     panel(1,upper*d,.987*d,y-.082,y-.039,y+.041,y+.063,.026,TRIM,black);
     float inside=upper+.026f;
     panel(1,inside*d,.952*d,y-.054,y-.019,y+.014,y+.045,.032,TRIM,gunmetal);
     panel(1,inside*d,.936*d,y+.006,y+.031,y+.017,y+.044,.038,STEEL,pewter);
     if(k==0||suv||tall||veloz){
       float u=tall?.722f:.641f;
       panel(1,(upper+.052f)*d,u*d,y-.054,y-.053,y-.043,y-.042,.041,GLOW,v(1.13,1.21,1.29));
       panel(1,u*d,.941*d,y-.053,y-.016,y-.042,y-.006,.041,GLOW,v(1.13,1.21,1.29));
       if(k==0||suv)panel(1,.937*d,.975*d,y-.016,y+.032,y-.002,y+.038,.041,GLOW,v(.96,1.01,1.05));
     }else{
       panel(1,inside*d,.955*d,y-.056,y-.021,y-.039,y-.005,.041,STEEL,pewter);
     }
     int count=tall?3:k==3||compact||reborn?1:2;
     for(int j=0;j<count;j++){
       float u=upper+.063f+j*.085f+(count==1?.121f:.001f);
       V centre=fascia(1,u*d,y-.019+.009*j,.042);
       V aim=unit(v(.13f*d,0,1));
       float r=count==1?.034:.024;
       tube(centre-aim*.006,centre+aim*.002,r,STEEL,pewter,16,-1,true);
       tube(centre+aim*.003,centre+aim*.005,r*.87f,TINT,black,16,-1,true);
       ball(centre+aim*.006,v(.64*r,.64*r,.31*r),CHROME,gunmetal,7,12);
       tube(centre+aim*.013,centre+aim*.014,r*.22f,GLOW,v(.68,.722,.81),10,-1,true);
     }
     for(int j=0;j<7;j++){
       float u=.839+j*.013;
       panel(1,d*u,d*(u+.004),y+.002,y+.002,y+.027,y+.029,.038,STEEL,granite);
     }
     if(k==3){rect(1,-.545,.545,y,.028,.047,CHROME,silver);rect(1,-.474,.474,y-.052,.065,.036,TRIM,rubber);}
     if(k==1||suv)panel(1,.507*d,.906*d,y-.154,y-.092,y-.102,y-.068,.032,STEEL,gunmetal);
     float y0=s.clearance+.127;
     panel(1,d*.711,d*.931,y0+(tall?.08:.161),y0+.014,y-.141,y-.097,.018,TRIM,rubber);
     panel(1,d*.744,d*.911,y0+.02,y0-.016,y0+.139,y0+.023,.027,STEEL,gunmetal);
     tube(fascia(1,d*.706,y0+.071,.027),fascia(1,d*.923,y0+.013,.034),.011,CHROME,pewter,6);
     if(k==0||compact||suv||reborn){
       if(suv)panel(1,d*.631,d*.944,y0+.008,y0+.043,y-.112,y-.116,.029,TRIM,rubber);
       V p=fascia(1,d*.817,y-(suv?.326:compact?.251:.283),.036);
       V dir=unit(v(d*.43,0,1));
       tube(p-dir*.009,p+dir*.006,.047,STEEL,granite,16,-1,true);
       tube(p+dir*.007,p+dir*.009,.038,TRIM,black,16,-1,true);
       ball(p+dir*.009,v(.027,.028,.018),CHROME,silver,8,14);
       if(k==0)panel(1,d*.696,d*.884,y-.181,y-.165,y-.167,y-.146,.038,STEEL,pewter);
       if(suv)for(int j=0;j<3;j++)panel(1,d*.716,d*.86,y-.187-j*.027,y-.152-j*.027,y-.169-j*.027,y-.138-j*.027,.041,STEEL,gunmetal);
     }
     if(tall)for(int i=0;i<4;i++)rect(1,d*(.754+i*.044),d*(.765+i*.044),y0+.206,.342,.024,STEEL,gunmetal);
   }
   if(compact){
     rect(1,-.665,.665,y-.033,.075,.049,TRIM,black);
     rect(1,-.51,.51,y-.064,.028,.055,STEEL,pewter);
   }
   if(k==0){
      for(int j=0;j<5;j++)rect(1,-.514,.514,y-.419-j*.022,.01,.039,TRIM,graphite);
      rect(1,-.482,.482,s.clearance+.088,.038,.033,STEEL,pewter);
   }
   float emblemZ=k==3?y-.056f:tall?y-.112f:y-.089f;
   marque(fascia(1,0,emblemZ,.052),1);
   float plate=compact?.48:.558;
   box(fascia(1,0,plate,.052),v(.477,.161,.015),TRIM,rubber);
   label(fascia(1,0,plate,.061),-east*.45,.139,k==0?0:k==1?1:20+k,black);
 }
#include "finish.inc"
#include "seating.inc"
 void build(){shell();canopy();lamps(0);rearTrim();grille();accents();variant();}
};
void cars(){
 for(int k=0;k<types;k++)if(k!=6&&k!=7){
   Body b(k);
   coach[k]=beginMesh();b.build();endMesh();
   trimCabin[k]=beginMesh();b.upholstery();endMesh();
   wheel[k]=beginMesh();alloy(k);endMesh();
   braking[k]=beginMesh();b.lamps(1);endMesh();
   indicator[k]=beginMesh();b.lamps(2);endMesh();
 }
}
void driveCar(int k,V p,float yaw,V c,float dist,float steer=0,float suspension=0,bool brake=false,bool blink=false){
 auto s=models[k];V z=v(sinf(yaw),0,cosf(yaw)),x=simd::cross(up,z);
 place(coach[k],p+up*suspension,yaw,c);
 if(k!=7)place(trimCabin[k],p+up*suspension,yaw,c);
 if(brake)place(braking[k],p+up*suspension,yaw);
 if(blink)place(indicator[k],p+up*suspension,yaw);
 for(float side:{-1.f,1.f})for(int j=0;j<2;j++){
   V a=p+x*side*s.tread*.5+z*(j?s.front():s.rear())+up*s.radius();
   place(wheel[k],a,yaw+(j?steer:0),one,one,dist/s.radius());
 }
}
