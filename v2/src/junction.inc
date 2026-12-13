// West fork at Jalan Teluk Betung. Local metric points from OSM ways
// 18069454, 1378151561, 1263586500 and 1376627595, rounded to 0.1 m.
void junction(){
  auto ribbon=[](const vector<std::pair<double,double>>& points,float w,float y,int m,V col){
    V prevL={},prevR={};
    for(size_t j=0;j<points.size();j++){
      auto pt=[&](int i){return v(points[i].first,y,points[i].second);};
      V d=unit(pt(min(j+1,points.size()-1))-pt(j==0?0:j-1));
      V r=simd::cross(up,d)*(w*.5f);
      V a=pt(j)-r,b=pt(j)+r;
      if(j)quad(prevL,prevR,b,a,m,col,up,w/3.4,simd::length(a-prevL));
      prevL=a;prevR=b;
    }
  };
  V asphalt=rgb(0x575654);
  ribbon({{4,455.8},{1.3,458.4},{-7.6,466.5},{-12,471.4},{-28.4,490.6}},6.6,.004,ROAD,asphalt);
  ribbon({{-28.4,490.6},{-20.1,486.7},{-16.4,485.7},{-13.8,485.7},{-11.1,486.1},{-7.9,487.8},{-6,489.7},{-4.3,492.4},{-3.1,494.8},{-1.6,499.7},{.2,507.1}},3.5,.005,ROAD,asphalt);
  ribbon({{.38,454.9},{-1.2,456.3},{-10.1,464.4},{-14.4,469.3},{-30.9,488.4}},.128,.024,ASPHALT,rgb(0xe6c675));
  ribbon({{.34,468.1},{-1.5,468.5},{-4.7,470.2},{-8.4,473.7},{-16,482.3}},.126,.026,ASPHALT,porcelain);
  // Flush bicycle crossing interrupted where the lanes merge.
  for(float z=455;z<505;z+=2.45){
    for(float x:{-2.49f,-.31f})box(v(x,.024,z),v(.13,.012,1.13),ASPHALT,porcelain);
  }
  for(int j=0;j<8;j++){
    V a=v(-10+.64*j,.03,464+.64*j);
    box3(a,v(.32,0,.32),up*.025,v(-2.51,0,2.51),ASPHALT,porcelain);
  }
  // Reference 0231: temporary barriers outside the bike crossing and main lanes.
  for(int j=0;j<3;j++){
     V p=v(-4.45-.27*j,0,466.8+1.2*j);
     V red=rgb(j==1?0xc64a1d:0xcc4927);
     box(p+up*.12,v(.534,.212,1.17),TRIM,red);
     box(p+up*.425,v(.275,.565,1.17),TRIM,red);
     for(float d:{-1.f,1.f}){
       beam(p+v(d*.224,.136,0),p+v(d*.116,.539,0),1.146,.087,TRIM,red);
       box(p+v(d*.131,.591,0),v(.027,.093,.74),TRIM,porcelain);
     }
     for(float q:{-.43f,.43f})tube(p+north*q+up*.70,p+north*q+up*.746,.049,TRIM,red,7);
  }
  ribbon({{-3.7,474},{-4.7,478},{-6.5,481},{-8,482.7}},.26,.178,CURB,rgb(0xe8d894));
  for(int j=0;j<10;j++){
     V p=v(-3.4-j*.63,0,483.2-.02*j);
     box(p+up*.16,v(.61,.31,1.52),CURB,j%2?graphite:porcelain);
     box(p+up*.417,v(.69,.333,1.26),PLANT,pine);
  }
  for(int j=0;j<6;j++){
    auto a=road[0].at(570+j*3.43);
    for(float x:{-1.7f,1.7f})
      box3(a.p+a.r*x+up*.021,a.r*.143,up*.016,a.d*3.5,ASPHALT,porcelain);
  }
}
void signalArm(V origin,float direction,float reach,float h){
   V arm=east*direction;
   tube(origin,origin+up*.6,.2,STONE,granite,12,.154);
   tube(origin+up*.52,origin+up*(h-1.01),.112,STEEL,granite,12,.071);
   auto bend=[&](float u){return origin+up*(h-1+sin(u*pi/2))+arm*(1-cos(u*pi/2));};
   for(int i=0;i<10;i++)tube(bend(i*.1),bend((i+1)*.1),.071,STEEL,granite,10);
   V top=origin+up*h+arm*reach;
   tube(bend(1),top,.068,STEEL,granite,10,.045);
   for(V c:{top-north*.18,origin+up*3.14-north*.21}){
     tube(c+north*.1,c+north*.24,.067,STEEL,graphite,10);
     box(c,v(.494,1.37,.274),TRIM,graphite);
     box(c-north*.117,v(.464,1.33,.092),TRIM,black);
     for(int k=-1;k<=1;k++){
       V b=c+v(0,k*.417,-.171);
       tube(b,b-north*.052,.168,TRIM,graphite,20,-1,true);
       tube(b-north*.053,b-north*.061,.145,k==-1?GLOW:TINT,k==-1?v(.024,2.07,.63):black,20,-1,true);
       for(int j=0;j<14;j++){
         auto hood=[&](int j,float z){
           float theta=(j-7)*pi/13;
           return b+v(.173*sin(theta),.174*cos(theta),-.029-z*(.16+.084*cos(theta)));};
         quad(hood(j,0),hood(j+1,0),hood(j+1,1),hood(j,1),TRIM,black);
       }
     }
   }
}
