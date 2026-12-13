#pragma once
#include "path.hpp"
struct Building {
 int id;float H;int floors;vector<V> outline,roof;
 V center()const{V p={};for(auto a:outline)p+=a;return p/float(outline.size());}
};
std::map<int,Building> blocks;
void mass(const Building& b,float low,float high,int m,V c,float bay,float floor,float inset=1){
 V center=b.center();
 auto at=[&](V p){return center+inset*(p-center);};
 for(size_t i=0;i<b.outline.size();i++){
   V a=at(b.outline[i]),z=at(b.outline[(i+1)%b.outline.size()]);
   slab(a,z,low,high,m,c,bay,floor);
 }
 for(size_t i=0;i<b.roof.size();i+=3)tri(at(b.roof[i])+up*high,at(b.roof[i+1])+up*high,at(b.roof[i+2])+up*high,STONE,granite);
}
void band(V c,V size,float yaw,int m,V col,float bay,float floor){
 V z=v(sinf(yaw),0,cosf(yaw))*size.z*.5,x=v(cosf(yaw),0,-sinf(yaw))*size.x*.5;
 V p=c-up*(size.y*.5f);
 vector<V> pts={p-x-z,p+x-z,p+x+z,p-x+z};
 for(int j=0;j<4;j++)slab(pts[j],pts[(j+1)%4],0,size.y,m,col,bay,floor);
 quad(c-x-z+up*(size.y*.5f),c+x-z+up*(size.y*.5f),c+x+z+up*(size.y*.5f),c-x+z+up*(size.y*.5f),STONE,granite);
}
void nine(const Building& b,bool autograph){
 float h=b.H;V c=b.center();float yaw=rad(7.2);
 mass(b,0,28,SHOPS,teal,2.4,5);
 for(int j=0;j<3;j++){
   float a=j==0?28:j==1?.38*h:.72*h,end=j==0?.38*h:j==1?.72*h:h-12;
   V p=c+up*((a+end)*.5f)+v(j==1?2:-1,0,autograph?-1:1);
   band(p,v(47-j*1.3,end-a,47-j*1.8),yaw,GLASS,rgb(0x6090a5),1.42,4.76);
   band(p+v(-4,0,1),v(45,end-a,37),yaw,PIERS,rgb(0x758a95),2.44,4.76);
   band(p+v(4,0,1),v(44,end-a,34),yaw,GLASS,teal,1.8,4.7);
   band(c+up*(end-2),v(48,4,46),yaw,RIDGE,granite,2,1);
 }
 float k=autograph?-1:1;
 band(c+v(2,h-35,k*24),v(37,23,18),yaw,GLASS,navy,1.8,5.7);
 for(float y:{h-46,h-23})box(c+v(2,y,k*24),v(39,1.7,19),STEEL,porcelain);
 band(c+up*(h-6),v(40,12,40),yaw,SCREEN,silver,1.4,4);
}
void cityTower(const Building& b){
 mass(b,0,8,SHOPS,navy,2.4,4,1.05);
 mass(b,8,147,BLUE,rgb(0x142e4a),1.34,4.28,.975);
 for(int j=0;j<44;j++){
   auto p=[](int i){float t=i/44.f;return v(48.1+8.5*powf(2*t-1,2),0,279+73*t);};
   V a=p(j),z=p(j+1);
   slab(a,z,7,150,BLUE,rgb(0x153a58),1.71,4.18);
   beam(a+up*7,a+up*150,.111,.164,STEEL,rgb(0x596b7d));
   for(int k=2;k<=34;k++){
      V y=up*(k*4.16f);
      beam(a+y,z+y,.185,.135,STEEL,rgb(0x778693));
   }
   if(j%3==0)tube(a,a+up*9,.33,STONE,porcelain,10);
 }
 for(float k:{-1.f,1.f}){
   V a=v(56,0,315+k*36.2);
   beam(a+up*6,a+up*150,1.64,1.5,STEEL,rgb(0x718397));
   band(a+v(5,95,-k*4),v(7,104,11),k*.64,GLASS,navy,1.9,4.1);
 }
 label(v(63,104,277),east*15,3.45,9,one);
}
void uob(const Building& b){
 mass(b,-.1,12,SHOPS,navy,2.7,6);
 mass(b,12,171,GLASS,rgb(0x365877),1.51,4.3);
 for(int j=0;j<4;j++){
  float h=177+5*j;
  band(v(-92+16.7*j,h*.5+5,332+j*.95),v(18,h-10,25+j*1.1),-.045,BLUE,rgb(0x375673),1.39,4.21);
  box(v(-84+16.7*j,h*.5,318.6+j*.42),v(.63,h,2.25),STEEL,navy);
 }
 band(v(-32,99,335),v(13,190,30),-.04,GLASS,rgb(0x42596b),1.01,4.31);
 for(int j=0;j<45;j++){
   float y=9+j*4.14;
   beam(v(-26,y,320),v(-26.9,y,349.6),.51,.58,STEEL,rgb(0x99a3a5));
   beam(v(-26,y,319),v(-64,y,317.6),.5,.66,STEEL,rgb(0x838a8c));
 }
 box(v(-27.35,99,319.35),v(2.1,189,1.1),TRIM,navy);
 label(v(-37,181,316.9),east*17,4.8,8,one);
 for(float z=324;z<350;z+=5)tube(v(-22,0,z),v(-22,9,z),.68,STONE,porcelain,10);
 box(v(-29,8.7,336),v(21,.77,30),STEEL,silver);
 label(v(-18.44,6.03,336),north*7.6,1.6,8,one);
}
void bca(const Building& b){
 mass(b,0,28,SHOPS,teal,2.1,5.6);
 mass(b,28,222,GLASS,rgb(0x48736e),1.49,4.04,.978);
 for(int j=0;j<48;j++){
   auto p=[](int i){float t=i/48.f;return v(-24.2f-6.3f*t*t,0,537+52*t);};
   V a=p(j),z=p(j+1);
   slab(a,z,22,228,GLASS,rgb(0x477574),1.3,4.19);
   beam(a+up*24,a+up*229,.12,.12,STEEL,rgb(0x7f9891));
 }
 for(int j=0;j<50;j++){
   V y=up*(28+3.94*j);
   beam(v(-24,0,536.5)+y,v(-84,0,582)+y,.41,.42,STEEL,rgb(0x93a99c));
 }
 band(v(-33,128,557),v(3,204,38),-.087,PIERS,rgb(0xb0c2b9),1.72,4.1);
 label(v(-33.7,207,542),v(16,0,-12),4,11,one);
}
void indonesia(const Building& b){
 mass(b,-.2,32,STONETILE,rgb(0xc9b09a),2.1,1.45);
 band(v(-33,15,582),v(20,30,98),-.013,SHOPS,navy,2.12,5);
 for(int j=0;j<15;j++)for(int i=0;i<5;i++){
   float z=534+j*6.35,y=7.9+i*4.85;
   float x=-22.56-.014*(z-534);
   V a=v(x,y,z),d=v(x,y+4.8,z),c=d+north*6.3,b=a+north*6.3;
   V q=(a+c)*.5+east*(j%2==0?2.72:1.68);
   tri(a,b,q,STONE,rgb(0xa58270));tri(b,c,q,STONE,rgb(0xddd1bc));
   tri(c,d,q,STEEL,rgb(0x786459));tri(d,a,q,STONE,rgb(0xe7dcc7));
 }
 for(int k=0;k<12;k++){
   float z=537+k*8.1;
   tube(v(-19,0,z),v(-19,5,z),.35,STONE,porcelain);
   for(int j=0;j<9;j++){
     V p=v(-24,4.8+1.87*sinf(j*pi/9),z+8.1*j/9),q=v(-24,4.8+1.87*sinf((j+1)*pi/9),z+8.1*(j+1)/9);
     quad(p,q,q+east*8,p+east*8,WALL,porcelain);
   }
 }
 label(v(-20,7.22,573),north*25,2.21,10,one);
}
void hotels(const Building& b){
 int id=b.id;
 if(id==120691276){
  mass(b,0,10,SHOPS,teal,3,5);
  for(int i=0;i<2;i++){
    V base=i?v(-105.3,0,743):v(-88,0,692);
    V s=i?v(23,51,98):v(119,40,18);
    band(base+up*((s.y+6)*.5f),s-up*6,.021,GRID,rgb(0xd4d8c9),3.73,3.52);
    for(int j=0;j<12;j++){
      float y=6+(s.y-6)*j/12;
      box(base+up*y,v(s.x+1.6,.29,s.z+1.7),STONE,porcelain);
    }
    for(int j=0;j<31;j++){
      V a=base+(i?v(11.9,0,-48+3.18*j):v(-57+3.84*j,0,9.93));
      box(a+up*(s.y*.5),v(.28,s.y,.39),STONE,porcelain);
    }
    box(base+up*s.y,v(s.x+1.75,1.23,s.z+1.5),STONE,porcelain);
  }
  label(v(-94,8.12,756),north*20,2.2,16,one);
  return;
 }
 if(id==538319724)return;
 if(id==374263986){
   mass(b,8,109,GRID,rgb(0xd6d3c1),3.76,4.31);
   mass(b,109,114,STONE,rgb(0xdad4c7),2,2,1.03);
   mass(b,8,11,STONE,porcelain,2,2,1.075);
   label(v(74,111,626),v(18,0,-10),2.87,17,one);
   for(int j=0;j<=14;j++){
     float a=pi*j/14;
     beam(v(56.7,90,643),v(56.7,90+3*sinf(a),643+3*cosf(a)),.21,.16,STEEL,rgb(0xe4bb5c));
   }
   return;
 }
 if(id==120691360){
   mass(b,0,8,SHOPS,teal,2.35,4);
   mass(b,8,116,RIBBON,rgb(0xd1d3c9),1.72,3.64);
   for(int i=0;i<31;i++)mass(b,7.8+3.6*i,8.5+3.6*i,STONE,porcelain,1,1,1.012);
   box(v(82,117,893),v(47,1.2,26),STEEL,granite);
   for(float x:{62.f,87.f,93.f,97.f})tube(v(x,118,892),v(x,128,892),.13,STEEL,graphite);
   label(v(84,114,878.2),east*21,2.67,21,one);return;
 }
 if(id==120691230){
   mass(b,0,5.6,SHOPS,teal,3,5.6);
   mass(b,5.6,44.7,RIBBON,rgb(0xcac1aa),2.75,3.91);
   // West wing, long recessed balcony runs and the overhung upper landing.
   for(int j=0;j<11;j++){
      float h=5.72+j*3.83;
      beam(v(60.95,h,921),v(59.95,h,1003),2.21,.31,STONE,rgb(0xdad4c8));
      if(j<10){
        beam(v(59.99,h+.65,921),v(59.04,h+.65,1003),.13,1.07,STONE,rgb(0xd2c9b6));
        beam(v(59.99,h+1.24,921),v(59.04,h+1.24,1003),.094,.105,STEEL,granite);
      }
   }
   for(int i=0;i<25;i++)box(v(61.2-i*.044,24.8,921.4+i*3.39),v(1.94,38.41,.237),STONE,rgb(0xc6bca7));
   box(v(60.91,25,922.8),v(2.17,40.1,3.79),STONE,rgb(0xc4bba5));
   label(v(61,42,965),-north*20,3,19,one);return;
 }
 if(id==860284928){
   mass(b,19,116,RIBBON,porcelain,1.82,4.26);
   mass(b,116,117.5,STEEL,granite,2,3,1.02);
   label(v(132,111,705),v(14,0,-15),3,18,one);return;
 }
 if(id==120827489){
   mass(b,0,10,SHOPS,teal,2,5);mass(b,10,62,RIBBON,rgb(0xbcb7a3),1.79,3.95);
   label(v(-15,5.52,402),north*20,2.7,41,v(1,.15,.06));return;
 }
 if(id==483368939){
   mass(b,22,207,PIERS,rgb(0x73777a),2.7,4.4);mass(b,207,208,STEEL,silver,2,1,1.02);
   band(v(-53,211,951),v(16,7,17),.05,SCREEN,navy,1,2);return;
 }
 if(id==538319726||id==120691223||id==374263985){
   mass(b,0,5.9,SHOPS,teal,2.4,5.9);mass(b,5.9,b.H,STONETILE,rgb(id==538319726?0xc6a694:0xd4c8b1),2.2,1.4);
   if(id==374263985)box(v(46,5.56,657),v(10,.54,27),STEEL,porcelain);
   return;
 }
 if(id==605550229){
   mass(b,0,4.8,SHOPS,navy,2.1,4.8);mass(b,4.8,6,RIDGE,silver,2,1,1.025);return;
 }
 if(id==303431059||id==851599144||id==851599145||id==1340527906){
   mass(b,0,9,SHOPS,teal,2,4.5);mass(b,9,b.H, id==1340527906?GRID:GLASS,id==1340527906?rgb(0xc4b8a7):teal,1.8,b.H/b.floors);
   mass(b,b.H-8,b.H,SCREEN,silver,2,4,.78);return;
 }
 if(b.H<17){mass(b,.01,b.H*.54,SHOPS,teal,1.82,4);mass(b,b.H*.54,b.H*.62,STONE,porcelain,1,1,1.04);}
 else {
   mass(b,0,5,SHOPS,teal,2.7,5);
   mass(b,5,b.H,b.H>80?GLASS:GRID,b.H>80?rgb(0x516d7d):rgb(0xb9baaf),b.H>80?1.63:2.84,b.H/b.floors);
 }
}
bool secondaryFacade(const Building& b);
void buildings(){
 std::ifstream in("data/footprints.txt");int n,t;Building b;
 while(in>>b.id>>b.H>>b.floors>>n>>t){
   b.outline.resize(n);b.roof.resize(t*3);
   for(auto& p:b.outline){float x,z;in>>x>>z;p=v(x,0,z);}
   for(auto& p:b.roof){float x,z;in>>x>>z;p=v(x,0,z);}
   blocks[b.id]=b;
 }
 check(blocks.size()>1000,"footprints missing");
 for(auto& [id,m]:blocks){
   switch(id){
    case 120691263:cityTower(m);break;
    case 120827509:uob(m);break;
    case 851599141:case 851599140:nine(m,id==851599141);break;
    case 492250605:bca(m);break;
    case 120691243:indonesia(m);break;
    case 481919574:case 1225962464:case 1226072557:break;
    default:if(!secondaryFacade(m))hotels(m);
   }
 }
}
