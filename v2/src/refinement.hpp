#pragma once
#include "podium.hpp"
// Additional facade depth from the two street photo traversals.
// Work in local east, elevation, north. Signs on lease panels are illustrative.
bool secondaryFacade(const Building& b){
 int id=b.id;
 if(id==120827522||id==481713084||id==120827523){
   bool eastEnd=id==120827523;
   mass(b,0,6,SHOPS,teal,1.8,3.2);
   mass(b,6,b.H-1,eastEnd?BLUE:RIBBON,eastEnd?rgb(0x274252):rgb(0xbab8ab),1.57,3.35);
   for(int j=0;j<2;j++)mass(b,b.H-1+j*.74,b.H-.68+j*.74,STONE,porcelain,1,1,1.019);
   mass(b,b.H-1,b.H+2.5,SCREEN,granite,1,1,.68);
   return true;
 }
 if(id==120827500||id==123620142){
   bool south=id==120827500;
   mass(b,0,6.12,SHOPS,teal,1.45,3.32);
   mass(b,6.12,b.H-1.67,south?BLUE:PIERS,south?rgb(0x264454):rgb(0x999281),1.67,3.61);
   mass(b,b.H-2,b.H,SCREEN,navy,.76,1);
   if(south){
     for(int j=0;j<6;j++){
       V p=v(-40.1+j*.86,0,211.5+j*2.38);
       box(p+up*24,v(.39,46,.29),STEEL,granite);
     }
     band(v(-47,17,210),v(10,34,5),.08,STONETILE,rgb(0xb6a995),1.02,1.52);
     for(int k=0;k<8;k++)box(v(-47,6.2+3.51*k,207.4),v(4.8,2,.5),TINT,navy);
   }
   return true;
 }
 if(id==120827473||id==120827474){
   mass(b,0,8.2,SHOPS,teal,2.1,4.1);
   mass(b,8.2,b.H,BLUE,rgb(0x1e4355),1.53,3.38);
   mass(b,b.H-.51,b.H+.51,STEEL,pewter,1,1,1.011);
   if(id==120827473){
      for(int j=0;j<5;j++)beam(v(-21.1,8.2+6.27*j,275),v(-21.6,8.2+6.27*j,301),.47,.59,STEEL,silver);
      for(int k=0;k<4;k++)box(v(-31+k*2,20,275.7),v(.52,39,1.73),STEEL,graphite);
   }
   return true;
 }
 return false;
}
void approach(){
 // A deeper, backset entrance. Continuous fascia panels wrap the curve.
 for(int j=0;j<24;j++){
    auto point=[](int k){float t=k/24.f;return v(-85.2+60.5*t,0,841.25-5.1*sinf(pi*t)+6.1*t*t);};
    V a=point(j),b=point(j+1);
    V n=unit(simd::cross(up,a-b));
    slab(a,b,.06,5.05,SHOPS,rgb(0x27434a),.81,4.6);
    slab(a+n*.54,b+n*.54,5.05,7.7,STONETILE,rgb(0xc8b098),2.47,2.42);
    slab(a,b,7.7,15.6,SHOPS,rgb(0x283331),2.2,4.2);
    slab(a+n*.19,b+n*.19,15.6,20.41,STONETILE,rgb(0xb6a189),1.26,2.35);
    for(float y:{5.06f,7.77f,15.62f,20.36f}){
       beam(a+up*y,b+up*y,1.72,.22,STONE,rgb(0x918678));
    }
    if(j%2==0){
      tube(a-n*.1,a+up*15.81-n*.1,.34,STONE,rgb(0xb8b4a6),16);
      tube(a+n*.29+up*7.76,a+n*.29+up*16.2,.069,STEEL,pewter,6);
    }
 }
 // Roadside hotel garden, semi-open balcony bays and structural concrete fins.
 for(int j=0;j<28;j++){
    float z=699.7+3.22*j;
    V a=v(-92.4+(z-743)*.021,0,z);
    box(a+up*23.8,v(.34,47.6,.49),STONE,rgb(0xd0cdbf));
    for(int k=0;k<12;k++){
       V c=a+v(.12,6.14+k*3.73,1.59);
       box(c,v(.63,.24,3.24),STONE,rgb(0xaaa797));
       box(c+v(-.24,1.75,0),v(.06,2.37,2.77),TINT,rgb(0x326466));
       for(float h:{.55f,.71f,.92f})beam(c+v(.22,h,-1.61),c+v(.22,h,1.61),.047,.048,STEEL,pewter);
    }
 }
 // Upper mechanical roof, edge cap, antenna array at Wisma Nusantara.
 band(v(84,119.5,893),v(36.4,4.92,17.5),-.012,SCREEN,granite,.31,4.8);
 for(int j=0;j<9;j++){
    V p=v(62+j*5.21,117,885+(j%3)*4.2);
    tube(p,p+up*(j%2?11:6),.129,STEEL,graphite,8,.043);
 }
 for(int i=0;i<5;i++){
    V p=v(-79.3+i*7.3,0,833.9);
    tube(p,p+up*12,.086,STEEL,pewter,10,.046);
    for(int j=0;j<8;j++){
       auto pt=[&](int k){return p+v(2.12*k/8,.142*sinf(k*.83+i)-.052*k,.28*sinf(i+k*.97))+up*11.97;};
       for(int b=0;b<2;b++)slab(pt(j),pt(j+1),-.64-b*.61,-b*.61,WALL,b?porcelain:rgb(0xbb2231));
    }
 }
 box(v(-84.35,18.8,833.9),v(8.05,16.8,.41),WALL,graphite);
 box(v(-84.35,18.8,833.61),v(7.87,16.53,.16),WALL,rgb(0xcf2335));
 for(int j=0;j<7;j++){
   V a=v(-88.19,12.7+.295*j,833.512);
   beam(a,a+v(7.68,1.97,0),.13,.14,WALL,rgb(0xf07364));
 }
 label(v(-84.35,21.1,833.506),east*7.37,1.4,15,one);
 label(v(-57.2,18.1,835.37),east*16.37,1.67,15,porcelain);
 label(v(-52.3,6.42,835.11),east*16.61,1.58,14,rgb(0xc8bba1));
 for(int j=0;j<30;j++){
   V p=v(-85+j*1.88,0,832.8);
   box(p+up*.39,v(1.87,.83,1.53),STONETILE,rgb(0x9b9584));
   box(p+up*1.035,v(1.94,.59,1.66),PLANT,rgb(0x374924));
 }
}
void eastFrontage(){
 // OSM 481919574 and the streets bounding this lot. The low building is
 // retained for the model epoch. Street-level elevation and fence details estimated.
 auto block=blocks.find(481919574);
 if(block!=blocks.end()){
    auto& b=block->second;
    mass(b,.08,3.8,SHOPS,teal,1.6,3.6);
    mass(b,3.8,12.16,RIBBON,rgb(0xb9a386),1.75,3.94);
    mass(b,12.16,12.87,STONE,porcelain,1,1,1.025);
 }
 for(auto pts: vector<vector<V>>{
      {v(32,0,846),v(40,0,843),v(125,0,832),v(240,0,814),v(255,0,812)},
      {v(65,0,766),v(71,0,750),v(74,0,746),v(86,0,731),v(101,0,714)},
      {v(96,0,706),v(83,0,722),v(70,0,730),v(50,0,731),v(39,0,728)}}){
   for(size_t j=1;j<pts.size();j++)beam(pts[j-1]-up*.081,pts[j]-up*.081,6.7,.114,ROAD,rgb(0x5e5c59));
 }
 for(int j=0;j<22;j++){
   V a=v(95-3*sinf(.11*j),.046,754+3.26*j);
   box(a+up*1.43,v(.41,2.87,3.35),STONETILE,rgb(0xa49d8c));
   box(a+up*2.92,v(.48,.17,3.35),STONE,granite);
   box(a+up*1.65,v(.56,3.3,.55),STONE,rgb(0x8a867c));
   for(int k=0;k<12;k++)tube(a+v(0,2.99,-1.58+k*.272),a+v(0,3.69,-1.58+k*.272),.033,STEEL,graphite,5);
   if(j%5==0){
     V p=a-east*3.6;
     tube(p,p+up*8.22,.138,STEEL,graphite,8,.076);
     for(int k=0;k<2;k++){
       V q=p+up*8.2+north*(k?1.1:-1.1);
       beam(p+up*7.21,q,.052,.057,STEEL,graphite);
       box(q,v(.38,.184,1.25),STEEL,pewter);
     }
   }
 }
}
