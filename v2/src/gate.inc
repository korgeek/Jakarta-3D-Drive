 // Cross-hatch proportions estimated from the straight-on Zenix G reference.
 // Map the crease between the lenses to the shoulder of the V body.
 float gateTop(){return shoulder(baseZ(-1));}
 void zenixLamps(int state){
   const float h=gateTop();
   for(float d:{-1.f,1.f}){
     if(state==2&&d<0) continue;
     // First section spans the hatch lid, then the rear quarter and side return.
     auto span=[&](float a,float b,float ya,float yb,float za,float zb,float depth,int mat,V col){
       auto point=[&](float q,float down){
          float x=a+(b-a)*q,y=h-((1-q)*((1-down)*ya+down*za)+q*((1-down)*yb+down*zb));
          float bulge=(depth+.003f*sinf(down*pi))*(1-.34f*smooth(.79f,1.f,x));
          float wrap=smooth(.81f,1.f,x);
          if(x>1)return sideAt(d,baseZ(-1)+(x-1)*.85f,y)+east*(d*bulge);
          return fascia(-1,x*d,y,bulge*(1-wrap))+east*(d*wrap*bulge);
       };
       int n=max(2,int((b-a)*86));
       for(int j=0;j<n;j++){
         float t=float(j)/n,w=float(j+1)/n;
         for(int i=0;i<4;i++){
           float p=i/4.f,q=(i+1)/4.f;
           auto norm=[&](float a,float b){return unit(simd::cross(point(a+.001,b)-point(a-.001,b),point(a,b+.001)-point(a,b-.001)))*d;};
           patch(point(t,p),point(w,p),point(w,q),point(t,q),norm(t,p),norm(w,p),norm(w,q),norm(t,q),mat,col);
         }
       }
     };
     if(!state){
       const V smoke=rgb(0x30191b);
       span(.35,.556,.027,.027,.034,.168,.014,TRIM,smoke);
       span(.556,.995,.027,.012,.168,.16,.014,TRIM,smoke);
       span(.995,1.34,.012,.008,.16,.027,.014,TRIM,smoke);
       span(.78,.99,.01,.004,.099,.096,.018,TRIM,rgb(0x921622));
       span(.394,.78,.044,.029,.046,.103,.019,TRIM,rgb(0x86101b));
       span(.508,.555,.111,.111,.113,.145,.02,STEEL,granite);
       span(.555,1.05,.111,.105,.145,.141,.02,STEEL,rgb(0xbbbdc3));
       for(int j=0;j<23;j++){
         float u=.559+.018*j;
         span(u,u+.005,.112,.112,.14,.14,.022,STEEL,granite);
       }
       span(.758,.771,.011,.011,.169,.169,.028,TRIM,black);
     }
     if(state==2){
       span(.786,1.056,.105,.105,.144,.138,.033,GLOW,v(2.7,.74,.032));
     }else{
       V led=state?v(3.84,.031,.018):rgb(0xc62625);
       float depth=state?.036:.025;
       int m=state?GLOW:TRIM;
       span(.419,.5,.056,.056,.057,.086,depth,m,led);
       span(.5,.754,.056,.05,.086,.082,depth,m,led);
       span(.779,.997,.044,.034,.081,.081,depth,m,led);
       span(.997,1.293,.034,.019,.081,.029,depth,m,led);
     }
   }
   if(state==1){
      V p=cabin(0,0,.99);
      box(p+v(0,.02,-.24),v(.349,.017,.009),GLOW,v(3.21,.012,.007));
   }
 }
 void zenixGate(){
    const float h=gateTop(),y=h-.262f;
    const V brushed=rgb(0xb0b3b4);
    rect(-1,-.775,.775,h-.012,.024,.011,STEEL,pewter);
    rect(-1,-.336,.336,y+.095,.026,.026,TRIM,rubber);
    V mount=fascia(-1,0,y,.04);
    box(mount+north*.013,v(.484,.164,.031),TRIM,rubber);
    label(mount-north*.004,east*.45,.139,0,black);
    for(float d:{-1.f,1.f}){
      auto p=[&](float x,float y,float dep=.016){return fascia(-1,d*x,y,dep);};
      // Tapered surround, rear hatch seam, top edge of bumper.
      trimLine({p(0,h-.025),p(.349,h-.025),p(.562,h-.162),p(.699,h-.163)},.004,TRIM,gunmetal);
      trimLine({p(.329,h-.17,.023),p(.45,h-.271,.022),p(.528,h-.343,.011)},.009,PAINT,one);
      for(int j=0;j<28;j++){
         float v=h-j*.022f;
         cut(p(.766,v),p(.766,v-.022),.004);
      }
      trimLine({p(.766,h-.616),p(.763,h-.631),p(.741,h-.636),p(.434,h-.636),p(0,h-.636)},.004,TRIM,rubber);
      panel(-1,d*.001,d*.755,h-.716,h-.711,h-.643,h-.644,.016,TRIM,rubber);
      panel(-1,d*.001,d*.376,.275,.27,h-.723,h-.721,.029,STEEL,brushed);
      panel(-1,d*.376,d*.558,.27,.261,h-.721,h-.725,.029,STEEL,brushed);
      panel(-1,d*.558,d*.761,.261,.266,h-.725,.278,.029,STEEL,brushed);
      panel(-1,d*.564,d*.735,.478,.272,.51,.505,.023,TRIM,rubber);
      panel(-1,d*.73,d*.902,.272,.288,.527,.53,.023,TRIM,rubber);
      panel(-1,d*.603,d*.858,.497,.495,.519,.522,.033,TRIM,rearRed);
      for(int i=0;i<4;i++){
        float v=.324+.033*i;
        float x=.72-.03*i;
        panel(-1,d*x,d*.889,v,v+.006,v+.009,v+.017,.036,TRIM,gunmetal);
      }
      trimLine({p(.001,.352,.041),p(.226,.348,.041),p(.32,.373,.041)},.004,STEEL,granite);
      for(float u:{.287f,.826f})ball(p(u,h-.604,.019),v(.011,.011,.006),TRIM,gunmetal,5,8);
      for(int j=0;j<(d<0?9:5);j++){
        float u=.681-.021*j;
        panel(-1,d*u,d*(u-.016),h-.368,h-.368,h-.351,h-.351,.021,CHROME,pewter);
      }
    }
    V a=v(.615,.249,-L+.022);
    tube(a,a+north*.155,.052,STEEL,pewter,20);
    tube(a,a+north*.009,.043,TRIM,rubber,18,-1,true);
 }
