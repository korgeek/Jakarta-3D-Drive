#pragma once
#include "sculpt.hpp"
void rider(int brand){
 const V cloth=brand==0?rgb(0x2a703e):brand==1?rgb(0x247b4b):rgb(0x514941);
 const V denim=rgb(0x29303a),seam=rgb(0x505760),trim=rgb(0x232726),skin=rgb(0xa67049);
 V hips=v(0,.864,-.139),neck=v(0,1.364,.018);
 loft({{hips-up*.045,.132,.102,.73},{hips+up*.047,.178,.149,.72},{hips+v(0,.127,.022),.172,.144,.74},
       {hips+v(0,.178,.035),.181,.154,.72},{hips+v(0,.222,.044),.17,.145,.77},
       {hips+v(0,.361,.104),.205,.14,.73},{neck-up*.076,.214,.127,.72},{neck-up*.009,.113,.094,.82}},up,WALL,cloth,28,4);
 tube(neck-up*.047,neck+up*.098,.076,WALL,skin,12);
 tube(neck-up*.049,neck+up*.019,.094,TRIM,trim,18,.091,true);
 loft({{hips-up*.096,.127,.094,.86},{hips-up*.045,.172,.158,.73},{hips+up*.054,.183,.147,.68}},up,WALL,denim,18,3);
 for(int j=0;j<3;j++){
  float h=.924+j*.014;
  softBar(v(-.16,h,-.266),v(.16,h,-.266),.011,.009,WALL,trim);
 }
 for(float d:{-1.f,1.f}){
  V hip=hips+east*d*.116,knee=v(.194*d,.62,.184),ankle=v(.148*d,.294,.112);
  elbow(hip,knee,ankle,.098,.056,WALL,denim);
  trimLine({hip+east*d*.089,knee+east*d*.084,ankle+east*d*.054},.003,TRIM,seam,4);
  for(int j=0;j<3;j++){
    V p=mix(ankle,knee,.1f+.083*j);
    tube(p,p+up*.016,.062+j*.004,WALL,denim*1.17f,12,.065+j*.004,true);
  }
  V foot=ankle+v(0,-.034,.04);
  loft({{foot-north*.115,.039,.042,.62},{foot-north*.067,.055,.061,.7},{foot+north*.019,.056,.055,.75},{foot+north*.106-up*.014,.063,.039,.8},{foot+north*.156-up*.025,.038,.025,.81}},north,TRIM,trim,16,3);
  softBar(foot+v(0,-.055,-.119),foot+v(0,-.055,.166),.06,.014,TRIM,granite,.52);
  for(int j=0;j<4;j++)tube(foot+v(-.035,.044-j*.006,j*.016),foot+v(.035,.044-j*.006,j*.016),.003,TRIM,graphite,4);
  V shoulder=v(.183*d,1.282,.005),elbowPt=v(.279*d,1.066,.172),grip=v(.269*d,1.018,.444);
  elbow(shoulder,elbowPt,grip,.087,.044,WALL,brand==0?trim:cloth);
  ball(shoulder,v(.087,.084,.091),WALL,cloth,8,15);
  V uv=unit(grip-elbowPt);
  tube(elbowPt+uv*.116,elbowPt+uv*.138,.063,WALL,brand==2?trim:pale,14,.061);
  tube(grip-uv*.047,grip,.048,TRIM,trim,14,.044,true);
  ball(grip+v(0,.011,.019),v(.049,.038,.051),TRIM,trim,7,12);
  for(int j=0;j<4;j++){
    V p=grip+v((j-1.5)*.019,.022,.026);
    tube(p,p+v(0,-.038,.031),.011,TRIM,rubber,7);
    tube(p+v(0,-.038,.031),p+v(0,-.052,.009),.01,TRIM,rubber,7);
  }
  ball(grip+v(-d*.034,-.018,-.005),v(.019,.019,.039),TRIM,rubber,6,9);
  softBar(v(d*.128,.98,-.237),v(d*.137,1.293,-.116),.026,.015,TRIM,trim);
 }
 // Seamed day pack attached to both shoulders.
 loft({{v(0,.945,-.27),.112,.045,.59},{v(0,.985,-.264),.151,.081,.53},{v(0,1.12,-.218),.153,.091,.61},
       {v(0,1.256,-.164),.143,.078,.61},{v(0,1.292,-.154),.113,.059,.78}},up,TRIM,trim,20,3);
 for(float d:{-1.f,1.f}){
   trimLine({v(.126*d,.992,-.318),v(.135*d,1.121,-.285),v(.121*d,1.241,-.229),v(.104*d,1.28,-.201)},.005,TRIM,seam);
 }
 beam(v(-.122,1.039,-.341),v(.122,1.039,-.341),.011,.013,STEEL,granite);
 if(brand<2){
   V p=v(0,1.157,-.301);
   V a=east*.11,b=v(0,.022,.0095);
   quad(p-a-b,p+a-b,p+a+b,p-a+b,SIGN+(brand?32:33),porcelain);
 }
 V h=v(0,1.534,.055);V body=brand<2?cloth:rubber;
 loft({{h+v(0,-.136,.035),.112,.117,.75},{h+v(0,-.089,.014),.137,.161,.81},{h,.146,.172,.92},
      {h+v(0,.093,-.019),.127,.139,.93},{h+v(0,.146,-.018),.073,.085,.99},{h+v(0,.163,-.018),.012,.017,1}},up,STEEL,body,32,4);
 for(int j=0;j<34;j++){
   auto shield=[&](float a,float u){
     float t=(a/34.f-.5f)*3.1;
     return h+v(.149*sinf(t)*(1-.078*u*u),-.086+.166*u,.043+.166*cosf(t)-.052*u*u);
   };
   for(int i=0;i<9;i++)quad(shield(j,i/9.f),shield(j+1,i/9.f),shield(j+1,(i+1)/9.f),shield(j,(i+1)/9.f),TINT,black);
   for(float y:{0.f,1.f})tube(shield(j,y),shield(j+1,y),.0061,TRIM,rubber,6);
 }
 for(float d:{-1.f,1.f}){
   tube(h+east*d*.139,h+east*d*.151,.03,TRIM,gunmetal,14,-1,true);
   for(int j=0;j<16;j++){
     auto q=[&](float a){a*=pi/22;return h+v(d*(.058+.077*sinf(a)),.031+.019*sinf(2*a),-.156*cosf(a));};
     tube(q(j),q(j+1),.006,STEEL,pale,6);
   }
   softBar(h+v(d*.046,.065,-.141),h+v(d*.083,.074,-.117),.007,.012,TRIM,rubber);
 }
 tube(h+v(0,-.127,.03),h+v(0,-.144,.03),.128,TRIM,rubber,26,.122,true);
}
void matic(){
 V graphite=rgb(0x383c42);
 auto body=[&](vector<CrossSection> s,int m,V col){loft(s,north,m,col,24,4);};
 body({{v(0,.73,-.853),.077,.039,.8},{v(0,.688,-.672),.161,.115,.68},{v(0,.583,-.405),.184,.137,.72},
       {v(0,.471,-.204),.182,.181,.84},{v(0,.37,-.072),.144,.142,.76},{v(0,.282,.008),.133,.059,.68}},PAINT,one);
 body({{v(0,.79,-.774),.101,.036,.7},{v(0,.8,-.639),.152,.066,.65},{v(0,.767,-.372),.159,.066,.82},
       {v(0,.721,-.232),.131,.068,.73},{v(0,.714,-.033),.09,.048,.79},{v(0,.653,.008),.053,.025,.85}},TRIM,rubber);
 body({{v(0,.354,-.458),.091,.072,.76},{v(0,.306,-.237),.147,.145,.68},{v(0,.208,-.051),.19,.086,.59},
       {v(0,.17,.12),.191,.043,.54},{v(0,.189,.248),.185,.054,.58},{v(0,.247,.398),.169,.067,.76}},TRIM,graphite);
 loft({{v(0,.146,.314),.136,.076,.61},{v(0,.227,.348),.171,.113,.68},{v(0,.414,.45),.17,.144,.58},
       {v(0,.578,.502),.182,.144,.68},{v(0,.765,.489),.172,.14,.79},{v(0,.887,.44),.094,.064,.71}},up,TRIM,rubber,24,3);
 body({{v(0,.689,.371),.139,.094,.7},{v(0,.73,.493),.175,.158,.66},{v(0,.726,.584),.194,.144,.69},
       {v(0,.661,.688),.176,.092,.76},{v(0,.605,.803),.092,.043,.8}},PAINT,one);
 loft({{v(0,.817,.464),.133,.061,.52},{v(0,.927,.451),.171,.097,.63},{v(0,.999,.446),.152,.075,.76},
       {v(0,1.032,.431),.091,.06,.82}},up,TRIM,graphite,16,3);
 for(float d:{-1.f,1.f}){
    auto P=[&](float x,float y,float z){return v(d*x,y,z);};
    V a=P(.15,.758,-.714),b=P(.187,.63,-.346),c=P(.145,.398,-.108),e=P(.187,.518,-.36);
    quad(a,b,c,e,PAINT,one);
    tri(e,a,P(.097,.692,-.832),TRIM,graphite);
    trimLine({a,b,c},.008,STEEL,granite);
    trimLine({P(.133,.824,-.503),P(.139,.833,-.721),P(.109,.847,-.86),P(.063,.806,-.871)},.016,TRIM,rubber,9);
    trimLine({P(.158,.735,-.653),P(.168,.69,-.363),P(.108,.664,-.044)},.005,TRIM,graphite);
    for(int j=0;j<4;j++)tube(P(.122,.212,.019+j*.054),P(.197,.212,.019+j*.054),.006,TRIM,rubber,5);
    V fork=P(.081,.258,.666);
    tube(fork,P(.081,.568,.571),.027,TRIM,graphite,12);
    tube(P(.081,.539,.58),P(.081,.773,.513),.018,CHROME,pewter,10);
    tube(P(.061,.263,-.611),P(.12,.679,-.464),.024,STEEL,gunmetal,9);
    for(int j=0;j<68;j++){
       auto spring=[&](int j){float a=j*.83;return P(.109+.031*cosf(a),.38+j*.00379,-.568+.031*sinf(a)+j*.00129);};
       tube(spring(j),spring(j+1),.0048,STEEL,granite,5);
    }
    softBar(P(.091,.269,-.611),P(.108,.287,-.168),.044,.036,STEEL,gunmetal);
    softBar(P(.188,.586,.47),P(.177,.334,.381),.022,.069,PAINT,one);
    quad(P(.066,.592,.812),P(.169,.64,.727),P(.188,.784,.593),P(.069,.686,.765),TINT,black);
    tri(P(.072,.617,.808),P(.167,.675,.72),P(.074,.667,.784),STEEL,silver);
    trimLine({P(.028,.609,.807),P(.154,.641,.753),P(.181,.703,.682)},.009,GLOW,v(1.13,1.29,1.42));
    tube(P(.224,1.039,.459),P(.291,1.231,.519),.008,STEEL,graphite,8);
    ball(P(.301,1.247,.518),v(.071,.043,.037),TRIM,black,8,13);
    ball(P(.301,1.247,.495),v(.057,.032,.012),CHROME,pewter,6,10);
    softBar(P(.142,1.014,.473),P(.338,1.017,.446),.021,.019,TRIM,rubber);
    tube(P(.198,1.018,.48),P(.328,1.018,.522),.006,STEEL,silver,6);
 }
 for(int j=0;j<20;j++){
    auto p=[&](int i,float d){float t=-1.15+i*.114;return v(.084*d,.258+.293*cosf(t),.666+.293*sinf(t));};
    quad(p(j,-1),p(j,1),p(j+1,1),p(j+1,-1),PAINT,one);
 }
 softBar(v(.149,.383,-.833),v(.128,.247,-.319),.076,.074,TRIM,rubber,.72);
 softBar(v(.201,.396,-.791),v(.201,.311,-.413),.037,.063,STEEL,granite,.5);
 tube(v(.153,.394,-.837),v(.153,.381,-.794),.053,STEEL,gunmetal,16,-1,true);
 tube(v(.153,.395,-.844),v(.153,.381,-.824),.036,TRIM,black,16,-1,true);
 softBar(v(-.11,.287,-.673),v(-.12,.311,-.186),.063,.082,TRIM,graphite);
 for(int i=0;i<7;i++)tube(v(-.18,.274+i*.01,-.534),v(-.18,.275+i*.01,-.358),.0034,STEEL,granite,5);
 softBar(v(0,.706,-.802),v(0,.428,-.96),.094,.022,TRIM,rubber,.44);
 softBar(v(0,.724,-.864),v(0,.772,-.815),.123,.041,TRIM,rearRed,.53);
 for(float d:{-1.f,1.f}){
    V p=v(d*.019,.709,-.886),q=v(d*.13,.76,-.828);
    tube(p,q,.019,TRIM,rearRed,10);tube(p-north*.018,q-north*.018,.009,GLOW,v(1.09,.011,.006),7);
    tube(v(0,.624,-.824),v(d*.131,.622,-.887),.011,TRIM,black,7);
    ball(v(d*.134,.621,-.89),v(.032,.017,.021),STEEL,pewter);
 }
 box(v(0,.479,-.983),v(.252,.099,.021),TRIM,black);
 label(v(0,.479,-.997),east*.237,.086,23,porcelain);
 box(v(0,.844,.671),v(.245,.108,.031),TRIM,rubber);
 label(v(0,.844,.693),-east*.236,.086,23,porcelain);
}
