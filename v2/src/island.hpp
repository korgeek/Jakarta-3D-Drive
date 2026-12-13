#pragma once
#include "path.hpp"
V radial(float a){return v(sinf(a),0,cosf(a));}
void figure(V base,float side){
 V bronze=rgb(0x47433a),edge=rgb(0x595248);
 auto local=[&](float x,float h,float z){return base+v(x*side,h,z);};
 auto bone=[&](V a,V b,float r,float r2){tube(a,b,r,BRUSH,bronze,16,r2,true);};
 bool dress=side<0;
 V root=local(0,2.58,0),neck=local(-.16,4.26,.1);
 bone(root,neck,.495,dress?.47:.635);
 ball(root,v(.63,.55,.51),BRUSH,bronze,10,16);
 ball(local(-.13,3.9,.11),v(dress?.64:.76,.52,.52),BRUSH,bronze,10,16);
 bone(neck,neck+up*.45,.24,.235);
 ball(local(-.2,4.93,.18),v(.377,.483,.409),BRUSH,bronze,10,16);
 ball(local(-.2,5.09,.066),v(.416,.355,.438),BRUSH,edge,10,16);
 ball(local(-.2,4.9,.54),v(.106,.146,.13),BRUSH,bronze,6,10);
 if(dress){
   ball(local(-.17,4.92,-.34),v(.36,.35,.31),BRUSH,bronze,8,12);
   bone(local(.02,1.43,-.09),local(0,3.07,0),.86,.46);
 }
 for(float k:{-1.f,1.f}){
   V hip=local(.317*k,2.57,0),knee=local(.51*k,1.35,.43*k+.14),heel=local(.82*k,.2,.83*k);
   bone(hip,knee,.355,.246);bone(knee,heel,.254,.155);
   ball(knee,v(.24,.243,.24),BRUSH,bronze);
   ball(heel+north*.113,v(.216,.182,.435),BRUSH,bronze,8,12);
   if(!dress)bone(knee,heel+up*.24,.281,.253);
 }
 V shoulder=local(.37,4.12,0),elbow=local(.86,5.34,.31),wrist=local(1.18,6.48,.51);
 bone(shoulder,elbow,.249,.164);bone(elbow,wrist,.177,.11);
 ball(wrist+up*.17,v(.168,.252,.105),BRUSH,bronze,8,10);
 for(int k=-2;k<=2;k++)bone(wrist+up*.26+east*(k*.049),wrist+up*(.59-.036*abs(k))+east*(k*.096),.037,.026);
 shoulder=local(-.63,4,.07);elbow=local(-.96,3.48,.74);wrist=local(-.68,3.87,1.52);
 bone(shoulder,elbow,.247,.163);bone(elbow,wrist,.169,.115);ball(wrist,v(.181,.19,.21),BRUSH,bronze);
 if(dress)for(int j=0;j<12;j++){
   V b=wrist+v(ran(-.5,.5),ran(.75,1.6),ran(.04,.74));
   bone(wrist-up*.32,b,.042,.022);ball(b,v(.18,.22,.16),BRUSH,edge);
 }
}
void selamat(){
 V o=v(11.26,0,775.9);
 tube(o-up*.07,o+up*.157,49.24,STONETILE,rgb(0xc3b7a6),240,-1,true);
 tube(o+up*.16,o+up*.32,40,POOL,rgb(0x377477),240,-1,true);
 for(int k=0;k<240;k++){
   auto a=radial(k*pi/120),b=radial((k+1)*pi/120);
   for(int j=0;j<3;j++){
     V c=o+up*(.25+.088*j);
     beam(c+a*(40.3-.27*j),c+b*(40.3-.27*j),.37,.145,STONE,j==1?granite:porcelain);
   }
   if(k%2==0)beam(o+a*40.5+up*.163,o+a*49.14+up*.163,.052,.018,STONE,granite);
 }
 for(int j=0;j<5;j++)tube(o+up*(.2+.19*j),o+up*(.45+.19*j),7.1-.55*j,BRUSH,graphite,100,-1,true);
 V metal=rgb(0x534f45);
 for(float side:{-1.f,1.f}){
   V p=o+east*side*1.63;
   box(p+up*11.72,v(.99,21.57,1.45),BRUSH,metal);
   for(float z:{-.74f,.74f})box(p+v(0,11.72,z),v(.73,21.44,.028),STEEL,rgb(0x464742));
   figure(o+up*23.03+east*side*.995,side);
 }
 box(o+up*22.44,v(4.26,1.23,1.56),BRUSH,metal);
 box(o+up*23.04,v(4.38,.18,1.73),STEEL,graphite);
 for(int j=0;j<56;j++){
   float a=j*2*pi/56;
   V r=radial(a),t=radial(a+pi*.5);
   for(int k=0;k<2;k++){
     float reach=k==0?11.3:8.7,height=k==0?5.55:4.26;
     auto jet=[&](float u){return o+r*(35.2-reach*u-k*.39)+up*(.39+4*height*u*(1-u))+t*(k?1.9:-1.4)*u;};
     for(int i=0;i<22;i++){
       float u=i/22.f;
       V b=jet(u);
       tube(b,jet(u+1/22.f),.022+.024*u,SPRAY,rgb(0xcfdbda),4);
       for(int l=0;l<3;l++){
          V p=b+v(ran(-.19,.19),ran(-.21,.21),ran(-.18,.18))*(u+.024f);
          tri(p,p+east*ran(.016,.092),p+up*ran(.032,.157),SPRAY,porcelain);
       }
     }
   }
   for(int k=0;k<12;k++){
     V p=o+r*ran(7.41,8.3)+t*ran(-.35,.35)+up*.32;
     tube(p,p+up*ran(3.17,5.74)+r*ran(0.,1.25),ran(.02,.11),SPRAY,porcelain,4,.011);
   }
 }
}
void pinisi(float z0,float z1,float x0,float x1,int sign){
 float len=z1-z0;
 auto axis=[&](float s){return v(x0+(x1-x0)*s/len,0,z0+s);};
 auto width=[&](float s){return 1.26+.75*smooth(0,12,s)*smooth(0,12,len-s);};
 for(float s=0;s<len;s+=2){
   V a=axis(s),b=axis(min(len,s+2));
   float w=width(s),w1=width(s+2),rise=2.09*(1-smooth(0,22,min(s,len-s)));
   for(float k:{-1.f,1.f}){
     V p=a+east*k*w,q=b+east*k*w1;
     slab(p,q,.1,1.17,STONE,granite);
     if(s>7&&s<len-8){
       slab(p-east*.28*k,q-east*.28*k,1.17,4.93,SHOPS,navy,.97,3.75);
       if(int(s)%6==0){
          tube(p+up*.98,p+up*5.32,.102,STEEL,silver,8);
          beam(p+up*4.56,q+up*4.56,.32,.29,WALL,rgb(0x145499));
       }
     }
     slab(p,q,4.79,5.51,STEEL,porcelain);
     beam(p+up*6.51,q+up*6.51,.064,.067,STEEL,silver);
     tube(p+up*5.5,p+up*6.53,.045,STEEL,granite,7);
     if(s>13&&s<len-13){
       if(int(s)%4==0){
        tube(p+up*5.4,p+up*(8.46+rise)+east*k*.69,.081,STEEL,silver,8);
        beam(p+up*5.,q+up*8.58+east*.64*k,.094,.083,STEEL,porcelain);
       }
       slab(p-east*.54*k,q-east*.54*k,5.5,8.43+rise,SHOPS,teal,1,3);
       for(int i=0;i<4;i++){
        V pt=mix(p,q,i*.25f);
        beam(pt+up*5.23,pt+up*(8.5+rise)+east*.6*k,.087,.087,STEEL,porcelain);
       }
     }
     if(s>7&&s<len-8)beam(p+up*(8.54+rise)+east*.64*k,q+up*(8.54+rise)+east*.64*k,.28,.39,STEEL,porcelain);
   }
   beam(a+up*5.18,b+up*5.18,2*w,.35,STEEL,silver);
   if(s>8&&s<len-8)beam(a+up*(8.56+rise),b+up*(8.56+rise),2*w+1.21,.25,STEEL,porcelain);
 }
 for(float s=17;s<len-8;s+=32.)label(axis(s)+v(-2.38,4.34,0),-north*5.71,1.04,sign,one);
 label(axis(0)+v(0,5.18,-.09),east*3.18,.72,sign,one);
}
void transit(){
 pinisi(512,659,15.48,12.38,7);pinisi(858,1011,5.51,4.43,34);
 for(V p:{v(-10.1,0,168),v(-37,0,16),v(-38,0,174),v(-53,0,97),v(-74,0,12)}){
   box(p+up*.44,v(4.31,.87,12),STONETILE,granite);
   for(int j=0;j<6;j++)for(float k:{-1.f,1.f}){
     V q=p+v(1.96*k,0,j*2.31-5.71);
     tube(q,q+up*3.3,.103,STEEL,silver,8);
     beam(q+up*3.3,q+up*4-east*1.96*k,.16,.24,STEEL,silver);
     if(j<5)slab(q,q+north*2.31,.73,2.98,GLASS,teal,1.15,2.21);
   }
   for(float k:{-1.f,1.f})box3(p+v(k*1.17,3.62,0),v(2.42,-.77*k,0),up*.22,north*12.54,STEEL,silver);
   label(p+v(0,3.02,-6.14),east*4.31,.78,12,one);
 }
}
