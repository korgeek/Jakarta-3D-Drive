// An eight-panel nylon umbrella with a short curved handle. Origin at the feet.
void makeUmbrella(){
   V p=v(.145,1.171,.187),hub=v(.014,2.118,.066);
   tube(p-up*.052,hub,.013,STEEL,granite,7);
   ball(p,v(.043,.048,.033),WALL,rgb(0xb07a56),6,9);
   tube(hub-up*.16,hub+up*.054,.021,TRIM,rubber,8);
   for(int j=0;j<8;j++){
     auto surface=[&](float u,float r){
       V dir=radial((j+u)*pi/4);
       return hub+dir*(r*.618*(1.-.04*sin(pi*u)))-up*(r*(.082+.268*r)-.032*sin(pi*u)*r);
     };
     for(int t=0;t<6;t++){
        float a=t/6.f,b=(t+1)/6.f;
        for(int k=0;k<7;k++){
          float u0=k/7.f,u1=(k+1)/7.f;
          quad(surface(u0,a),surface(u1,a),surface(u1,b),surface(u0,b),PAINT,one*(j%2?.882:1.));
        }
        tube(surface(0,a),surface(0,b),.004,TRIM,graphite,4);
        tube(surface(a,1.),surface(b,1.),.005,STEEL,pewter,4);
     }
     tube(hub-up*.236,surface(0,.556),.005,STEEL,graphite,5);
   }
}
