#pragma once
#include "coaches.hpp"
#include "architecture.hpp"
void grandHyatt(){
 V limestone=rgb(0xbaa98f),buff=rgb(0xb8aa93);
 band(v(-83,16.5,877),v(46,29,48),-.02,STONETILE,rgb(0xc5aa97),1.52,1.26);
 band(v(-49,18,890),v(41,27,72),-.026,SHOPS,teal,3.6,5.3);
 band(v(-70,72,905),v(66,100,24),-.022,GRID,buff,3.05,3.89);
 band(v(-82,71,881),v(24,100,66),-.016,GRID,limestone,3.1,3.81);
 band(v(-55,64,885),v(48,83,20),-.035,GRID,rgb(0xb9a991),3.04,3.77);
 band(v(-49,54,872),v(32,64,19),-.034,GRID,rgb(0xb9a88d),3.02,3.77);
 for(int j=0;j<4;j++){
    float z=852+9*j;
    band(v(-72.5+1.74*j,67-j*2.1,z),v(11,104-j*4.21,9.43),0,GRID,buff,2.89,3.87);
 }
 for(int j=0;j<15;j++){
    float x=-78+j*3.07;
    box(v(x,63,874.46+(x+55)*.035),v(.28,83,.53),STONE,buff);
 }
 for(int j=0;j<11;j++)box(v(-64+j*3.03,54,862.28+j*.096),v(.206,62,.72),STONE,buff);
 for(float x:{-85.f,-77.f,-71.f,-66.f,-31.5f}){
   float h=x< -66?117:82;
   band(v(x,h*.5,849+(x+83)*.23),v(2.45,h,3.6),0,STONETILE,rgb(0xdbc9ac),1.29,1.56);
 }
 label(v(-76.5,113,846),east*9,1.55,15,one);
 // Narrow illuminated vertical panel on the end of the wing.
 box(v(-79.8,19.65,844.92),v(7.46,17.64,.17),WALL,rgb(0xbf2538));
 label(v(-79.8,20,844.79),east*6.94,1.14,15,one);
 for(int j=0;j<26;j++)box(v(-96+j*2.34,30.1,850),v(2.43,.82,2.75),PLANT,rgb(0x35522a));
}
void mall(){
 V sand=rgb(0xcac4ac),copper=rgb(0xaa7762);
 band(v(-56,17,529),v(56,34,26),-.02,STONETILE,sand,2.31,1.6);
 band(v(-39,26,525),v(21,49,26),-.031,GLASS,rgb(0x2c4541),1.4,3.46);
 for(int i=0;i<45;i++){
   V p=v(-49.2+i*.48,0,511.07+i*.014);
   beam(p+up*6,p+up*48,.071,.19,STEEL,rgb(0x70847a));
 }
 for(int i=0;i<6;i++){
   float h=8+i*4.83;
   band(v(-67,h,515.3),v(35,2.68,1.64),-.02,GLASS,teal,2.4,3.1);
   box(v(-67,h+1.5,514.9),v(37,.51,1.68),STEEL,granite);
 }
 box(v(-32,22.7,510.55),v(10.87,20,.21),STEEL,graphite);
 box(v(-32,23.1,510.41),v(10.25,18.72,.14),WALL,rgb(0x167d82));
 for(int j=0;j<9;j++)beam(v(-36.85,15.65+j*.51,510.29),v(-27.15,17.64+j*.55,510.29),.055,.54,WALL,j%3==0?copper:rgb(0xc9683e));
 label(v(-32,26,510.22),east*9.8,1.38,10,one);
 for(int j=0;j<8;j++){
   V a=v(-20.87,0,539+11.8*j);
   tube(a,a+up*7.85,.317,STEEL,granite,12);
   box(a+up*7.23,v(5.76,.384,11.9),STEEL,gunmetal);
   if(j%3==0)label(a+v(3.13,6.84,0),north*9.81,1.65,10,v(.98,.82,.45));
 }
 for(int j=0;j<9;j++){
   V a=v(-19.47,0,555+6.71*j);
   box(a+up*3.53,v(.26,7.2,6.21),TINT,navy);
   for(int k=0;k<4;k++)box(a+v(.19,3.19,-3.05+k*1.65),v(.19,6.2,.076),STEEL,pewter);
   box(a+v(1.08,.49,0),v(1.67,.92,6.61),STONETILE,rgb(0xa29d89));
 }
}
void streetfront(){
 for(float z=244;z<340;z+=4.68){
   V p=v(-14.95,0,z);
   tube(p,p+up*5.82,.162,STEEL,granite,10);
   box(p+up*5.63,v(6,.45,4.71),STEEL,graphite);
   box(p+up*5.87,v(6,.044,4.71),STEEL,pewter);
 }
 band(v(-29.5,9.2,308.42),v(18.1,18.32,24.21),-.008,GLASS,rgb(0x22475b),1.64,2.62);
 band(v(-29.6,8.8,355.92),v(18.7,17.42,18.32),-.02,BLUE,rgb(0x224151),1.42,2.5);
 for(int j=0;j<9;j++){
   box(v(-20.14,8.74,347.65+j*1.74),v(.17,17.4,.153),STEEL,silver);
 }
 for(int j=0;j<8;j++)box(v(-20.1,1.3+j*2.14,355.92),v(.15,.116,17.96),STEEL,pewter);
 for(float z:{313.f,352.f}){
   V p=v(-12.16,0,z);
   for(float d:{-1.f,1.f})tube(p+north*d*3.7,p+north*d*3.7+up*3.91,.09,STEEL,graphite,8);
   box(p+up*3.91,v(2.36,.27,8.44),STEEL,graphite);
   box(p+up*.44,v(.57,.121,4.21),STEEL,pewter);
   for(float k:{-1.f,1.f})tube(p+north*k*1.56,p+north*k*1.56+up*.44,.06,STEEL,granite,8);
 }
 for(float z:{173.f,230.f,317.f,366.f,596.f,621.f}){
   V p=road[0].at(z+131,-11.7).p;
   box(p+up*2.5,v(.38,4.8,2.2),STONE,graphite);
   label(p+v(.22,4.17,0),north*2.09,.48,12,one);
 }
 for(int j=0;j<16;j++){
    V p=v(47.3-.9*cosf((j-8)*.19f),0,296.4+j*2.27);
    tube(p,p+up*12,.126,STEEL,pewter,10);
    box(p+up*6.69,v(5.24,.38,2.33),STEEL,granite);
    box(p+v(-3,1.63,0),v(1.14,3.12,2.37),PLANT,rgb(0x354724));
 }
 label(v(44.18,9.1,318),-north*9.18,1.76,9,one);
 for(int j=0;j<16;j++){
   V p=v(-91.5,.12,707+j*5.51);
   box(p+up*.961,v(.46,1.91,5.57),STONETILE,rgb(0xaea38e));
   for(int k=0;k<23;k++)box(p+v(0,2.37,k*.25-2.75),v(.065,.91,.054),STEEL,graphite);
   box(p+up*2.82,v(.068,.069,5.55),STEEL,graphite);
 }
 for(int j=0;j<8;j++){
   V p=v(-56,0,811+j*2.65);
   box(p+up*.44,v(16,.72,2.69),PLANT,pine);
 }
 for(int j=0;j<32;j++){
    float t=j*pi/16;
    V p=v(11,0,776)+radial(t)*76.6;
    if(p.z>827||p.z<724)continue;
    tube(p,p+up*6.75,.091,STEEL,graphite,9,.061);
    V x=radial(t+pi*.5);
    for(float k:{-1.f,1.f})beam(p+up*5.62,p+up*6.94+x*k*.76,.081,.061,STEEL,granite);
    beam(p+up*6.95-x*.84,p+up*6.95+x*.84,.14,.085,STEEL,pewter);
 }
}
