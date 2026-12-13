#pragma once
#include "coaches.hpp"
struct CrossSection{V center;float w,h,e;};
float signedPow(float u,float e){return copysignf(powf(fabsf(u),e),u);}
void loft(vector<CrossSection> s,V axis,int material,V col,int N=20,int M=3){
 V x=unit(simd::cross(fabsf(axis.y)>.85?north:up,axis));
 V y=unit(simd::cross(axis,x));
 auto atS=[&](int i){return s[std::clamp(i,0,(int)s.size()-1)];};
 auto curve=[&](float p,float a){
   int i=std::clamp(int(p),0,int(s.size())-2);
   auto point=[&](int k){
    auto r=atS(k);
    return r.center+x*(r.w*signedPow(cosf(a),r.e))+y*(r.h*signedPow(sinf(a),r.e));
   };
   V a0=point(i-1),a1=point(i),a2=point(i+1),a3=point(i+2);
   float t=p-i;
   return a1+.5f*t*(a2-a0+t*(a0*2-a1*5+a2*4-a3+t*(a1*3-a0-a2*3+a3)));
 };
 int n=(s.size()-1)*M;
 vector<V> points((n+1)*N),normals(points.size());
 for(int i=0;i<=n;i++)for(int j=0;j<N;j++){
   float a=j*2*pi/N,t=float(i)/M;
   V along=curve(t+.01,a)-curve(t-.01,a);
   V around=curve(t,a+.004)-curve(t,a-.004);
   points[i*N+j]=curve(t,a);normals[i*N+j]=unit(simd::cross(around,along));
 }
 for(int i=0;i<n;i++)for(int j=0;j<N;j++){
   int a=i*N+j,b=i*N+(j+1)%N,c=b+N,d=a+N;
   patch(points[a],points[b],points[c],points[d],normals[a],normals[b],normals[c],normals[d],material,col);
   if(!i)tri(points[a],points[b],s.front().center,material,col);
   if(i==n-1)tri(points[c],points[d],s.back().center,material,col);
 }
}
void softBar(V start,V end,float rx,float ry,int material,V col,float exponent=.7){
 V d=unit(end-start);float h=simd::length(end-start);
 float f=min(h*.24f,min(rx,ry)*.56f);
 loft({{start,rx*.62f,ry*.62f,exponent},{start+d*f,rx,ry,exponent},
       {end-d*f,rx,ry,exponent},{end,rx*.61f,ry*.61f,exponent}},d,material,col,16,3);
}
void elbow(V a,V b,V c,float r,float t,int mat,V col){
  loft({{a,r*.72f,r*.72f,.88f},{mix(a,b,.22),r,r,.91f},{mix(a,b,.78),r*.96f,r*.94f,.86f},{b,r*.91f,r*.86f,.91f}},unit(b-a),mat,col,16,3);
  ball(b,one*r*.884,mat,col,8,12);
  loft({{b,r*.86f,r*.84f,.92f},{mix(b,c,.29),r*.91f,r*.875f,.9f},{mix(b,c,.83),t,t,.89f},{c,t*.94f,t*.93f,.87f}},unit(c-b),mat,col,16,3);
}
