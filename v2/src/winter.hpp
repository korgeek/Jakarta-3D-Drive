#pragma once
// Seasonal add-ons use the established road frame and leave the base meshes alone.
namespace Advent {
const V honey=v(8.6,3.89,.73),ruby=v(5.15,.075,.028),ivory=v(7.8,5.65,2.67),jade=v(.045,2.61,.651);
const V fir=rgb(0x144634),cord=rgb(0x263c32);
const V center=v(11.26,0,775.9);
// A small octahedron retains a highlight on every view and in reflections.
void bulb(V p,float r,V light,float elong=1){
 V q=p+up*r*elong,l=p-up*r*elong;
 V edge[]={p+east*r,p+north*r,p-east*r,p-north*r,p+east*r};
 for(int i=0;i<4;i++){
   tri(q,edge[i],edge[i+1],DECOR,light);
   tri(l,edge[i+1],edge[i],DECOR,light*.87f);
 }
}
void star(V p,V right,float radius,V tint=honey){
 V front=unit(simd::cross(up,right));
 auto point=[&](int i){
   float a=i*pi/5;
   return p+(up*cosf(a)+right*sinf(a))*radius*(i%2?.428f:1.f);
 };
 for(int i=0;i<10;i++){
   auto a=point(i),b=point(i+1);
   for(float side:{-1.f,1.f})tri(p+front*(radius*.18f*side),a,b,DECOR,tint*(i%2?.306f:.923f));
   beam(a,b,.033f,.024f,DECOR,ivory);
 }
}
void flake(V p,V right,float size){
 for(int k=0;k<6;k++){
    float a=k*pi/3;V d=right*sinf(a)+up*cosf(a),w=right*cosf(a)-up*sinf(a);
    beam(p,p+d*size,.023,.027,DECOR,ivory*.67f);
    for(float side:{-1.f,1.f})beam(p+d*size*.53f,p+(d*.773f+w*side*.228f)*size,.018,.021,DECOR,honey*.53f);
    bulb(p+d*size,.029,ivory);
 }
}
void spruce(int variant){
 V wood=rgb(0x755333);
 tube(v(0,0,0),up*4.94,.144,BRUSH,wood,9,.039);
 // Ten staggered whorls of tapered boughs. Snow follows their upper surfaces.
 for(int j=0;j<10;j++){
    float level=.45f+j*.443f;
    float radius=1.38f-.125f*j;
    int branches=18-j;
    tube(up*(level+.11f),up*(level+1.02f),radius*.79f,NEEDLES,fir*.78f,14,.04f);
    for(int k=0;k<branches;k++){
      V d=radial(k*2*pi/branches+j*1.98f+variant*.71f),w=simd::cross(up,d);
      float span=radius*ran(.79,1.09),h=level+ran(-.126,.119);
      V base=up*(h+.674f),tip=d*span+up*h;
      float width=.098f+span*.15f;
      V green=fir*ran(.72f,1.42f);
      for(int n=0;n<4;n++){
         float a=n*.25f,b=(n+1)*.25f;
         auto mid=[&](float u){return mix(base,tip,u)-up*(.176f*sinf(pi*u));};
         for(float side:{-1.f,1.f}){
           auto edge=[&](float u){return mid(u)+w*side*width*(1-u*u)-up*(.11f*(1-u));};
           V A=mid(a),B=mid(b),C=edge(b),D=edge(a);
           quad(A,B,C,D,NEEDLES,green);
           V f=w*side*.047f;
           quad(A+up*.085f,B+up*.056f,C+up*.024f-f*.22f,D+up*.025f-f*.27f,POWDER,one);
           for(int r=0;r<2;r++){
             V q=mix(D,C,r*.45f);
             tri(q-w*side*.064f,q+w*side*.056f,q+d*ran(.09,.265)+w*side*.074-up*ran(.09,.19),NEEDLES,green*.8f);
           }
         }
      }
      if(k%3==j%3){
        V p=tip-up*.102f;
        tube(tip,p,.008f,STEEL,silver,4);
        ball(p,v(.083,.092,.083),TRIM,(k+j+variant)%4?rgb(0xe01a2e):rgb(0xfbc235),4,7);
        bulb(p+d*.065f,.027f,(k+j)%4?ruby:ivory);
      }
    }
 }
 // Slow helical strings of bulbs wrap the full circumference.
 V last{};
 for(int k=0;k<=228;k++){
   float u=k/228.f;
   V d=radial(u*2*pi*7.73f);
   V p=up*(.56f+4.336f*u+.064f*sinf(u*74.f))+d*(1.482f-1.359f*u);
   if(k)beam(last,p,.019,.018,NEEDLES,cord);
   bulb(p,k%3?.045f:.059f,k%7==1?ruby:k%13==0?jade:k%3?honey:ivory);
   last=p;
 }
 tube(up*4.9,up*5.4,.05,STEEL,granite,6);
 star(up*5.367f,east,.394f);
 star(up*5.367f,north,.391f);
 ball(up*.22f,v(1.136,.386,1.172),POWDER,one,6,13);
}
// Deep scalloped mounds against curbs. End caps fall into the ground at driveways.
void bank(int roadId,float a,float b,float offset,float width,float top,float floor){
 int steps=int(ceilf((b-a)/.54f));
 auto point=[&](float i,float t){
    float s=a+(b-a)*i/steps;
    Axis ax=road[roadId].at(s,offset);
    float undulation=.057*sinf(.48f*s+offset)+.039f*cosf(1.36f*s)+.022f*sinf(s*3.16f+t*3);
    float spread=width*(1+.165f*sinf(1.13f*s+.61f*t)+.078f*cosf(s*2.6f));
    float center=.087f*cosf(.94f*s+offset);
    float weight=smooth(0,1.9f,std::min(s-a,b-s));
    float bell=powf(max(.0f,1-t*t),.638f);
    float cap=(top+undulation)*weight*bell;
    return ax.p+ax.r*(t*spread+center)+up*(floor+cap-.026f);
 };
 for(int i=0;i<steps;i++){
    for(int k=0;k<8;k++){
      float x=k*.25f-1,y=x+.25f;
      auto n=[&](float id,float t){
        return unit(simd::cross(point(id+.19f,t)-point(id-.19f,t),point(id,t+.044f)-point(id,t-.044f)));
      };
      patch(point(i,x),point(i,y),point(i+1,y),point(i+1,x),n(i,x),n(i,y),n(i+1,y),n(i+1,x),POWDER,one);
    }
 }
}
void avenue(){
 auto prior=gen;
 for(U range:{U{102,315},U{370,579},U{643,805}}){
   bank(0,range.x,range.y,-7.93f,.931f,.69f,0);
   bank(0,range.x,range.y,-8.81f,.619f,.29f,.78f);
   bank(0,range.x,range.y,-5.53f,.36f,.31f,.0f);
   // Break up the ploughed edges into overlapping windrows and low shoulders.
   // Nothing extends into the travel lane.
   for(float s=range.x+2;s<range.y-2;s+=ran(2.65,8.13)){
      auto a=road[0].at(s,-8.26f,.291f);
      float r=ran(.64f,1.08f);
      ball(a.p,v(.84f*r,.669f*r,1.72f*r),POWDER,one,6,11);
      ball(a.p+a.d*.871f+a.r*.45f-up*.133f,v(.804f,.4f*r,1.193f),POWDER,one,6,10);
   }
 }
 for(U range:{U{108,586},U{637,810}}){
   bank(0,range.x,range.y,5.48f,.513f,.57f,0);
   for(float s=range.x+2;s<range.y-1;s+=.54){
      auto a=road[0].at(s,5.49f,.75f);
      if(s+1<range.y)beam(a.p,road[0].at(s+.551,5.49f,.75f).p,.027,.024,NEEDLES,cord);
      if(int(s*10)%36<6)tube(a.p-up*.46f,a.p,.021,STEEL,granite,5);
      bulb(a.p,.048f,int(s*2)%7==0?ruby:honey*.84f);
   }
 }
 // Rounded snow along the circular plaza and around the rim of the water.
 for(float a=0;a<2*pi;a+=ran(.046,.123)){
    auto p=center+radial(a)*ran(46.08f,47.62f)+up*.16f;
    ball(p,v(1.69f,ran(.334,.678),1.64f),POWDER,one,6,12);
    ball(p+radial(a-.89f)*1.22f,v(1.142f,.32f,1.175f),POWDER,one,5,10);
 }
 gen=prior;
 for(int i=0;i<420;i++){
    V d=radial(i*2*pi/420),e=radial((i+1)*2*pi/420);
    for(float R:{40.22f,48.94f}){
      auto pt=[&](V dir,float t){
        float h=.39f+.063f*sinf(dir.x*69+dir.z*71)+.024f*sinf(dir.z*140);
        return center+dir*(R+t*(R>45?.821f:.45f))+up*(.14f+h*sqrtf(max(0.f,1.f-t*t)));
      };
      for(int k=0;k<6;k++){
        float a=k/3.f-1,b=(k+1)/3.f-1;
        patch(pt(d,a),pt(d,b),pt(e,b),pt(e,a),unit(up+d*a),unit(up+d*b),unit(up+e*b),unit(up+e*a),POWDER,one);
      }
    }
    auto rim=[&](float t){
      V dir=radial(t*2*pi/420.f);
      return center+dir*43.22f+up*(.961f+.212f*cosf(t*2*pi/14));
    };
    V a=rim(i),b=rim(i+1);
    beam(a,b,.177,.148,NEEDLES,fir);
    beam(a+up*.093,b+up*.093,.165,.083,POWDER,one);
    for(int k=0;k<3;k++)bulb(mix(a,b,k/3.f)+d*.104f,.063f,k?ivory:ruby);
    if(i%14==0){
       tube(center+d*43.22f,a,.071f,STEEL,granite,6);
       star(a+up*.117f,simd::cross(up,d),.29f);
    }
 }
}
void span(){
 // The local X axis spans the street. The low point clears traffic.
 for(float x:{-8.41f,5.49f}){
    tube(east*x,east*x+up*8.53f,.091f,STEEL,graphite,10,.052);
    for(int i=0;i<56;i++){
       V p=v(x,.72f+.114f*i,0)+radial(i*1.331f)*.105f;
       bulb(p,.046f,i%3?honey:ruby);
    }
 }
 for(int j=0;j<2;j++){
    auto knot=[&](float t){
      float z=j?.146f:-.043f;
      return v(-8.41f+t*13.9f,(j?8.43f:8.1f)-(j?.63f:1.45f)*sinf(t*pi),z);
    };
    for(int k=0;k<78;k++){
      V a=knot(k/78.f),b=knot((k+1)/78.f);
      beam(a,b,j?.021f:.078f,j?.024f:.079f,NEEDLES,fir);
      bulb(a-north*.047f,j?.043f:.056f,j?ivory:k%4?honey:ruby);
      if(!j&&k%9==3){
        V p=a-up*(k==39?.63f:.43f);
        beam(a,p,.013,.012,STEEL,granite);
        if(k%2==0)flake(p,east,.309f);
        else star(p,east,k==39?.433f:.235f);
      }else if(!j&&k%3==0){
        float depth=.22f+.198f*sinf(k*4.38f);
        beam(a,a-up*depth,.015,.015,DECOR,honey*.47f);
        bulb(a-up*depth,.029,ivory);
      }
    }
 }
}
void wreath(){
 // A festoon around the lamp standard.
 for(int i=0;i<36;i++){
    auto p=[&](int k){float t=k*pi/18;return east*(.62f*cosf(t))+up*(.62f*sinf(t));};
    V a=p(i),b=p(i+1);
    beam(a,b,.22,.198,NEEDLES,fir);
    ball(a,one*.128f,NEEDLES,fir*ran(.69f,1.28f),3,6);
    bulb(a-north*.135f,.049f,i%3?honey:ruby);
    if(a.y>.15)ball(a+up*.109f,v(.122,.065,.121),POWDER,one,3,6);
 }
 for(float d:{-1.f,1.f}){
   V p=v(d*.19f,.597f,-.17f);
   ball(p,v(.242f,.14f,.119f),TRIM,rgb(0xd31132),4,7);
   beam(v(0,.581f,-.179f),v(d*.24f,.205f,-.171f),.129,.035,TRIM,rgb(0xee1636));
 }
 bulb(v(0,.58,-.297),.108,ruby);
}
void attach(){
 auto save=gen;
 gen.seed(113962);
 int snow=beginMesh();avenue();endMesh();place(snow);
 int pineIds[2];
 for(int j=0;j<2;j++){pineIds[j]=beginMesh();spruce(j);endMesh();}
 int arch=beginMesh();span();endMesh();
 int ring=beginMesh();wreath();endMesh();
 for(float s:{174.f,258.f,306.f,401.f,480.f,560.f,674.f,744.f,796.f}){
   auto a=road[0].at(s);
   place(arch,a.p,a.yaw);
   overhead.push_back({f(a.p+up*6.25f,1),f(v(3.8f,1.37f,.183f))});
 }
 int j=0;
 auto plant=[&](V p,float yaw,float h){
    place(pineIds[j++%2],p,yaw,one,one*h);
    overhead.push_back({f(p+up*(1.83f*h),1),f(v(2.61f,.838f,.164f)*h)});
 };
 for(int s=142;s<=801;s+=30){
   auto a=road[0].at(s,-9.08,.165f);
   if((a.p.z>183&&a.p.z<244)||(a.p.z>441&&a.p.z<518))continue;
   plant(a.p,a.yaw,ran(.84f,1.114f));
 }
 for(int s=151;s<825;s+=48){
   auto a=road[1].at(s,3.57f,.19f);
   if(a.p.z<0||a.p.z>445)continue;
   plant(a.p,a.yaw,ran(.96f,1.31f));
 }
 for(int n=0;n<31;n++){
    auto a=road[0].at(113+n*29.4,-8.41,.14);
    if(a.p.z<0||a.p.z>784||(a.p.z>449&&a.p.z<511)||(a.p.z>196&&a.p.z<234))continue;
    place(ring,a.p+up*4.57f-a.d*.22f,a.yaw);
 }
 for(float phi:{-.095f,.036f,.163f,2.78f,2.93f,3.08f}){
    V p=center+radial(phi)*45.8f+up*.165f;
    plant(p,phi,phi==.036f||phi==2.93f?2.14f:1.37f);
 }
 for(int i=0;i<6;i++)plant(v(-68+i*10,.16,831),-.16,1.48f);
 gen=save;
}
}
void winterScenes(){Advent::attach();}
