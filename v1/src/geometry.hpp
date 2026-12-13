#pragma once
#include <simd/simd.h>
#include <cmath>
#include <algorithm>
#include <random>
#include <vector>
#include <string>
#include <array>
#include <functional>
using V=simd::float3;
using F=simd::float4;
using U=simd::float2;
using std::vector;
using std::max;using std::min;
constexpr float pi=3.14159265;
V v(float x,float y,float z){return V{x,y,z};}
F f(V p,float u=0){return F{p.x,p.y,p.z,u};}
V rgb(int c){return v((c>>16)&255,(c>>8)&255,c&255)/255.f;}
V one={1,1,1}, up={0,1,0}, east={1,0,0}, north={0,0,1};
V unit(V a){return simd::length_squared(a)<1.e-12f?up:simd::normalize(a);}
V mix(V a,V b,float t){return a+(b-a)*t;}
std::mt19937 gen(6318);
float rnd(){return float(gen()>>8)/16777216.f;}
float ran(float a,float b){return a+(b-a)*rnd();}
enum {STONE=1,GLASS,ROAD,GLOW,STEEL,PAINT,TINT,RUBBER,LEAF,PLAZA,CURB,WALL,SHOPS,BRUSH,CHROME,PLANT,ASPHALT,TYRE,TRIM, SIGN=30};
struct Vertex{F p,n,c;};
struct Pose { F X,Y,Z,P,paint; };
struct Mesh{unsigned start,len;vector<Pose> poses;};
vector<Vertex> vert;
vector<Mesh> meshes;
int current;
int beginMesh(){current=meshes.size();meshes.push_back({unsigned(vert.size()),0,{}});return current;}
void endMesh(){meshes[current].len=unsigned(vert.size())-meshes[current].start;}
void place(int id,V p={},float angle=0,V col=one,V scale=one,float spin=0){
    float a=cosf(angle),b=sinf(angle),c=cosf(spin),s=sinf(spin);
    V x={a,0,-b},z={b,0,a};
    meshes[id].poses.push_back({f(x*scale.x),f((up*c+z*s)*scale.y),f((z*c-up*s)*scale.z),f(p,float(meshes[id].start)),f(col,float(id))});
}
void at(V p,V n,int m,V col,float u=0,float t=0){vert.push_back({f(p,float(m)),f(n,u),f(col,t)});}
void quad(V a,V b,V c,V d,int m,V col,V norm={},float u=1,float t=1){
    V n=simd::length_squared(norm)>0?norm:unit(simd::cross(b-a,d-a));
    at(a,n,m,col);at(b,n,m,col,u);at(c,n,m,col,u,t);
    at(a,n,m,col);at(c,n,m,col,u,t);at(d,n,m,col,0,t);
}
void patch(V a,V b,V c,V d,V na,V nb,V nc,V nd,int m,V col){
    at(a,na,m,col);at(b,nb,m,col);at(c,nc,m,col);
    at(a,na,m,col);at(c,nc,m,col);at(d,nd,m,col);
}
void box3(V p,V x,V y,V z,int m,V col){
    x*=.5f;y*=.5f;z*=.5f;
    for(int i=0;i<3;i++){
        for(float sign:{-1.f,1.f}){
            V h=p+z*sign;
            quad(h-x-y,h+x-y,h+x+y,h-x+y,m,col,unit(z)*sign,simd::length(x)*2,simd::length(y)*2);
        }
        std::swap(x,y);std::swap(y,z);
    }
}
void box(V p,V s,int m,V c){box3(p,east*s.x,up*s.y,north*s.z,m,c);}
void beam(V a,V b,float w,float h,int m,V c){
    V z=unit(b-a),x=unit(simd::cross(fabsf(z.y)<.99?up:east,z));
    box3((a+b)*.5f,x*w,simd::cross(z,x)*h,b-a,m,c);
}
void tube(V a,V b,float r,int m,V col,int seg=8,float r2=-1,bool caps=false){
    if(r2<0)r2=r;
    V z=unit(b-a),x=unit(simd::cross(fabsf(z.y)<.99?up:east,z)),y=simd::cross(z,x);
    V u=x;
    for(int i=1;i<=seg;i++){
        float t=2*pi*i/seg;
        V w=x*cosf(t)+y*sinf(t);
        patch(a+u*r,a+w*r,b+w*r2,b+u*r2,u,w,w,u,m,col);
        if(caps){
            at(a,-z,m,col);at(a+w*r,-z,m,col);at(a+u*r,-z,m,col);
            at(b,z,m,col);at(b+w*r2,z,m,col);at(b+u*r2,z,m,col);
        }
        u=w;
    }
}
void ball(V p,V s,int m,V col,int rings=6,int sides=10){
    auto dir=[](float a,float b){return v(cosf(a)*cosf(b),sinf(b),sinf(a)*cosf(b));};
    for(int j=0;j<rings;j++)for(int i=0;i<sides;i++){
        float a=2*pi*i/sides,b=pi*(float(j)/rings-.5f),t=a+2*pi/sides,h=b+pi/rings;
        V A=dir(a,b),B=dir(t,b),C=dir(t,h),D=dir(a,h);
        patch(p+s*A,p+s*B,p+s*C,p+s*D,unit(A/s),unit(B/s),unit(C/s),unit(D/s),m,col);
    }
}
void label(V p,V width,float height,int id,V tint){
    V x=.5f*width,y=.5f*height*up;
    quad(p-x-y,p+x-y,p+x+y,p-x+y,SIGN+id,tint);
}
const V warm={7,3.9,1.4}, ice={4,6,7},red={8,.048,.013}, black=rgb(0x111824),silver=rgb(0x9faeb3);
struct Camera{F eye,right,top,look,params,extra;};
constexpr float speed=14;
float heroZ(float t){return t*speed;}
const float lane=6.85;
Camera camera(float t,float ratio,float jx,float jy,int sample,int samples,int quality){
    V p=v(-lane,0,heroZ(t)),eye,aim;
    float fov=50,bank=0;
    if(t<6){
        float u=t/6; eye=v(16-20*u,78-43*u+5*cosf(u*pi),-136+143*u);
        aim=v(-7+14*u,19-18*u,eye.z+146-50*u); fov=54-8*u;bank=.025f*(1-u);
    }else if(t<12){
        float u=(t-6)/6;eye=p+v(-2.64f+3.36f*u,1.05f+1.72f*u*u,-6.3f-2.5f*u);
        aim=p+v(.55f,.93f+2.2f*u,1.9f);fov=39+9*u;
    }else if(t<17){
        float u=(t-12)/5,ang=.98f-.68f*u;
        eye=p+v(-6.85f*sinf(ang),.8f+.68f*u,6.85f*cosf(ang));
        aim=p+v(.12f,.86f,.15f); fov=29+3*u;
    }else if(t<22){
        float u=(t-17)/5;eye=p+v(18.4f-17*u,20+22*u,7-24*u);
        aim=p+v(5.5f,0,2+11*u);fov=50;bank=-.07f*sinf(pi*u);
    }else{
        float u=(t-22)/8;
        eye=p+v(-1.64f+15*u*u,1.42f+75*u*u*u,-7-14*u-35*u*u);
        aim=p+v(1+8*u,1.1f+26*u*u,6+128*u*u);fov=42+9*u;
    }
    V z=unit(aim-eye),x=unit(simd::cross(up,z)),y=simd::cross(z,x);
    float lens=tanf(fov*pi/360);
    return {f(eye,t),f(x*cosf(bank)+y*sinf(bank),lens*ratio),f(y*cosf(bank)-x*sinf(bank),lens),f(z,0),F{jx,jy,float(sample),float(samples)},F{float(quality),0,0,0}};
}
