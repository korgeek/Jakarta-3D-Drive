 void lamps(int state){
    if(k==0){zenixLamps(state);return;}
    if(state==1)box(cabin(0,0,.99)+v(0,.02,-.24),v(.349,.017,.009),GLOW,v(3.21,.012,.007));
    const float h=shoulder(baseZ(-1))-(tall?.103f:reborn?.157f:compact?.127f:.082f);
    const float start=k==3?.198:compact?.567:tall?.176:reborn?.32:suv?.214:.285;
    const V oxblood=rgb(0x651019),ruby=rgb(0x9b101b),smoked=rgb(0x2b1719);
    if(!state&&tall){
        rect(-1,-.937,.937,h-.041,.27,.011,TINT,black);
        rect(-1,-.8,.8,h-.165,.011,.027,STEEL,granite);
    }
    for(float d:{-1.f,1.f}){
      if(state==2&&d<0)continue;
      // u runs across the hatch and wraps around the rear quarter.
      auto lens=[&](float u,float v0,float lift){
        float t=smooth(start,.799,u),a=smooth(.78,1.43,u);
        float top=h+(.027+.045*t)+.022*a;
        float low=h-.022-t*(reborn?.184:compact?.148:tall?.114:k==3?.092:.107);
        if(tall){low=h-.105;top=h+.071;}
        if(suv){low+=.056*t;top-=.02f;}
        if(veloz){top+=.021;low-=.028*smooth(.45,.71,u);}
        if(k==3){top=h-.032f+.011*t;low=h-.035f-.128f*smooth(.19,.55,u)-.019*t;}
        if(reborn){low-=.073f*smooth(.49,.69,u);top-=.012f;}
        if(suv){low=h-.081f-.054*t;top=h-.04f+.049*t;}
        low=low+(top-.013-low)*a;
        float y=low+(top-low)*v0;
        float bulge=.009f*sinf(v0*pi)+lift;
        float angle=smooth(.767,1.03,u);
        if(u<=1){
          V p=fascia(-1,u*d,y);
          return p+v(d*angle*bulge,0,-bulge*(1-angle));
        }
        float z=baseZ(-1)+(u-1)*(tall?.55f:compact?.491f:reborn?.76f:.81f);
        return sideAt(d,z,y)+east*bulge*d;
      };
      auto pane=[&](float a,float b,float lo,float hi,float depth,int mat,V colour,int segs){
        auto norm=[&](float t,float y){
          return unit(simd::cross(lens(t+.001,y,depth)-lens(t-.001,y,depth),lens(t,y+.001,depth)-lens(t,y-.001,depth)))*-d;
        };
        for(int j=0;j<segs;j++){
          float p=a+(b-a)*j/segs,q=a+(b-a)*(j+1)/segs;
          for(int i=0;i<3;i++){
            float t=lo+(hi-lo)*i/3,w=lo+(hi-lo)*(i+1)/3;
            patch(lens(p,t,depth),lens(q,t,depth),lens(q,w,depth),lens(p,w,depth),norm(p,t),norm(q,t),norm(q,w),norm(p,w),mat,colour);
          }
        }
      };
      if(!state){
        pane(start,1.43,0,1,.014,TRIM,smoked,66);
        pane(start+.014,1.4,.038,.956,.017,TRIM,tall?smoked:oxblood,66);
        if(!tall){
           pane(start+.064,.709,.182,.415,.021,STEEL,rgb(0x9e9493),16);
           pane(.744,1.29,.095,.887,.022,TRIM,k==3||suv?oxblood:ruby,44);
        }
        for(int j=0;j<46;j++){
           float u=start+(1.43-start)*j/46,nu=start+(1.43-start)*(j+1)/46;
           for(float y:{0.f,1.f})quad(lens(u,y,.015),lens(nu,y,.015),lens(nu,y,-.014),lens(u,y,-.014),TRIM,gunmetal);
        }
        for(float z:{start,1.43f})quad(lens(z,0,.014),lens(z,1,.014),lens(z,1,-.011),lens(z,0,-.011),TRIM,rubber);
        for(int j=0;j<20;j++)pane(.765+j*.011,.769+j*.011,.16,.89,.023,TRIM,oxblood,1);
        if(k==0||k==3||suv)pane(.715,.732,0,1,.029,TRIM,rubber,2);
        panel(-1,d*.656,d*.934,.368,.411,.428,.493,.018,TRIM,rubber);
        panel(-1,d*.697,d*.886,.397,.428,.422,.466,.024,TRIM,oxblood);
      }
      if(state==2){
         pane(.786,1.19,.16,.42,.043,GLOW,v(2.3,.61,.015),28);continue;
      }
      int mat=state?GLOW:TRIM;
      V color=state?v(3.03,.024,.01):rgb(0xc31b24);
      float depth=state?.036:.027;
      if(k==2){
        for(int j=0;j<13;j++){
           float x=.213+j*.057;
           pane(x,x+.036,.14,.86,depth,mat,color,3);
           pane(x+.036,x+.044,.23,.81,depth-.001,mat,state?color:oxblood,2);
        }
        pane(.956,1.28,.31,.73,depth,mat,color,22);
      }else if(k==3){
        pane(.215,1.316,.703,.852,depth,mat,color,69);
        pane(.774,.839,.172,.719,depth,mat,color,8);
        pane(.839,1.23,.513,.729,depth,mat,color,20);
        if(!state)pane(.782,.796,.1,.905,.03,TRIM,rubber,3);
      }else if(k==1){
        for(float y:{.182f,.694f})pane(.209,1.215,y,y+.123,depth,mat,color,65);
        pane(.944,1.073,.26,.73,depth,mat,color,12);
      }else{
        pane(start+.016,1.37,.62,.89,depth,mat,color,78);
        pane(.746,.814,.114,.67,depth,mat,color,5);
        if(k==0||veloz||suv)pane(start+.094,.758,.08,.193,depth,mat,color,27);
        if(reborn||compact)pane(.71,.892,.139,.497,depth,mat,color,15);
      }
    }
 }
