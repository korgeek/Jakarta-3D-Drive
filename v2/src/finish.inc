 // Raised metal emblems follow the local orientation of the hatch and grille.
 void marque(V p,float sign){
    V face=north*sign;
    float size=sign>0?1.21f:1.f;
    ball(p,v(.071f*size,.045f*size,.009),TRIM,rubber,8,18);
    auto ring=[&](float rx,float ry,float y,float r){
       auto q=[&](float a){return p+v(rx*cosf(a*pi/15),y+ry*sinf(a*pi/15),.011f*sign)*size;};
       for(int j=0;j<30;j++)tube(q(j),q(j+1),r*size,CHROME,pewter,6);
    };
    ring(.064,.037,0,.0036);
    if(!compact){
      ring(.014,.033,-.002,.0038);
      ring(.046,.016,.017,.0037);
    }else{
       for(float d:{-1.f,1.f})tube(p+face*.012+v(.028*d,.024,0),p+face*.012+v(.022*d,-.024,0),.005,CHROME,pewter,6);
       tube(p+face*.012-east*.023,p+face*.012+east*.023,.005,CHROME,pewter,6);
    }
 }
 void accents(){
   const float h=shoulder(baseZ(-1));
   const V steel=rgb(0x91989c);
   // Separate sill mouldings and bumper returns.
   for(float d:{-1.f,1.f}){
      if(k==0)continue;
      if(tall){
         for(float a:{.231f,.249f,.31f}){
            panel(-1,.209*d,.92*d,a,a+.036,a+.009,a+.049,.031,STEEL,steel);
         }
         panel(-1,d*.723,d*.923,.364,.38,.444,.568,.024,TRIM,rubber);
         panel(-1,d*.761,d*.887,.39,.407,.428,.506,.034,TRIM,rearRed);
         trimLine({fascia(-1,d*.917,.532,.027),fascia(-1,d*.722,.365,.029),fascia(-1,d*.312,.309,.031)},.008,CHROME,silver,7);
         // Rear-sliding-door guide, tucked into the shoulder.
         for(int j=0;j<12;j++){
           auto p=[&](float x){return sideAt(d,x,shoulder(x)-.129)+east*d*.005;};
           cut(p(-2.05+j*.077),p(-2.05+(j+1)*.077),.006);
         }
         for(int j=0;j<8;j++){
           float t=j*.125,w=(j+1)*.125;
           auto pt=[&](float t,float z){return topAt(d,s.backGlassBase+(s.roofEnd-s.backGlassBase)*t+z,t)+east*d*.009;};
           quad(pt(t,.018),pt(t,.182),pt(w,.182),pt(w,.018),TINT,black);
         }
      }else if(k==3||veloz){
         panel(-1,.24*d,.872*d,.301,.332,.386,.418,.027,PAINT,one);
         panel(-1,.422*d,.897*d,.357,.381,.383,.447,.032,TRIM,graphite);
         panel(-1,.657*d,.879*d,.386,.399,.412,.439,.041,TRIM,rearRed);
         panel(-1,.006*d,.444*d,.262,.256,.314,.378,.035,STEEL,granite);
         panel(-1,.202*d,.485*d,.828,.691,.842,.701,.01,PAINT,one);
      }else if(suv||k==0){
         panel(-1,.013*d,.648*d,.283,.297,.342,.412,.021,TRIM,rubber);
         panel(-1,.001*d,.527*d,.293,.251,.349,.362,.037,STEEL,steel);
         panel(-1,.482*d,.942*d,.316,.352,.396,.548,.024,TRIM,graphite);
         panel(-1,.686*d,.91*d,.394,.432,.436,.487,.037,TRIM,rearRed);
         for(int j=0;j<3;j++){
           float z=.314+j*.042;
           tube(fascia(-1,d*z,.278,.037),fascia(-1,d*z,.344,.043),.009,TRIM,graphite,6);
         }
         tube(fascia(-1,d*.689,h-.207,.015),fascia(-1,d*.451,h-.255,.015),.007,STEEL,granite,7);
      }else if(reborn){
         rect(-1,-.834,.834,.44,.034,.032,STEEL,steel);
         panel(-1,.695*d,.874*d,.34,.371,.393,.415,.036,TRIM,rearRed);
      }else if(compact){
         panel(-1,.63*d,.911*d,.29,.304,.36,.447,.027,TRIM,graphite);
         panel(-1,.682*d,.887*d,.343,.376,.381,.417,.032,TRIM,rearRed);
      }
      if(!tall&&!compact){
         for(int j=0;j<8;j++){
           float z=s.rear()-.08+j*.032;
           float next=z+.032;
           V p=sideAt(d,z,shoulder(z)-.15)+east*d*.002;
           V q=sideAt(d,next,shoulder(next)-.15)+east*d*.002;
           if(d<0)cut(p,q,.0023);
         }
      }
      // Centre reversing lamp strip and flush hatch release.
      if(k==3)panel(-1,d*.01,d*.78,h-.033,h-.039,h-.005,h-.006,.022,STEEL,pewter);

      if((suv||reborn)&&d>0){
         V a=v(.623,.23,-L+.006);
         tube(a,a+north*.163,.052,CHROME,pewter,16);
         tube(a+north*.004,a+north*.009,.044,TRIM,rubber,16,-1,true);
      }
   }
   V p=fascia(-1,0,h-(tall?.131:k==0||k==3?.09:.124),.037);
   marque(p,-1);
   box(p+v(0,-.048,-.005),v(.074,.013,.024),TRIM,rubber);
   ball(p+v(.014,-.05,-.021),v(.009,.009,.005),TINT,navy,5,7);
 }
