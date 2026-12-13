 // This mesh is visited by transmitted rays only. It does not participate in
 // shadow, visibility or reflection tests. Seats follow the wheelbase and H-point.
 void upholstery(){
   V leather=rgb(tall?0x514a43:k==0?0x483c34:0x33363a);
   float ht=H-(tall?.38:.35);
   for(int row=0;row<(compact?2:3);row++){
     float z=s.front()-.97-(row==0?0:row==1?.888:1.69);
     for(float d:{-1.f,1.f}){
       V p=v(d*W*.474,ht-.53,z);
       ball(p,v(.233,.355,.121),WALL,leather,9,16);
       for(float x:{-.081f,.081f}){
         tube(p+v(x,.267,0),p+v(x,.49,-.048),.014,STEEL,silver,7);
       }
       V rest=p+v(0,.46,-.038);
       box(rest,v(.242,.15,.13),WALL,leather);
       for(float k:{-1.f,1.f})tube(rest+v(k*.109,-.064,0),rest+v(k*.109,.069,0),.061,WALL,leather,10,.047,true);
       ball(rest+up*.073,v(.137,.032,.065),WALL,leather,6,12);
       ball(p+v(0,-.33,.161),v(.231,.077,.292),WALL,leather,7,12);
       if(d>0&&row==0&&studio<0){
         V head=p+v(0,.451,.128);
         ball(head,v(.09,.124,.096),WALL,rgb(0x985c41),7,10);
         ball(head+v(0,.044,-.021),v(.101,.101,.104),TRIM,rubber,8,12);
         ball(p+v(0,.178,.145),v(.202,.229,.126),WALL,rgb(0x575d68),7,10);
       }
     }
   }
   box(v(0,H-.099,-.651),v(W*1.79,.043,s.frontGlassBase-s.backGlassBase-.5),WALL,granite);
   box(v(0,belt-.162,s.frontGlassBase-.214),v(s.width-.189,.235,.398),TRIM,rubber);
   for(int i=0;i<32;i++){
     auto p=[&](int j){return v(.37+.181*cosf(pi*j/16),belt-.041+.181*sinf(pi*j/16),s.frontGlassBase-.549+.051*sinf(pi*j/16));};
     tube(p(i),p(i+1),.018,TRIM,rubber,7);
   }
   for(float d:{-1.f,1.f}){
     box(v(d*(W-.146),.61,-.261),v(.071,.863,L*1.33),WALL,leather);
     for(float z:{.161f,-.998f})beam(v(d*(W-.112),belt,z),v(d*(W-.184),H-.086,z-.089),.11,.064,TRIM,gunmetal);
   }
   box(v(0,H-.211,s.roofStart+.033),v(.257,.087,.063),TRIM,rubber);
   tube(v(0,H-.213,s.roofStart+.035),v(0,H-.048,s.roofStart),.021,TRIM,graphite,8);
 }
 void variant(){
   float h=shoulder(baseZ(1))-.056;
   for(float d:{-1.f,1.f}){
      if(k==3){
        // Avanza. Recessed fog housings and the two lower bumper returns.
        panel(1,.605*d,.97*d,h-.37,h-.373,h-.114,h-.133,.026,PAINT,one);
        panel(1,.694*d,.916*d,h-.345,h-.385,h-.134,h-.156,.037,TRIM,rubber);
        panel(1,.704*d,.901*d,h-.349,h-.374,h-.174,h-.313,.041,PAINT,one);
        ball(fascia(1,.849*d,h-.225,.046),v(.04,.051,.018),CHROME,pewter,8,14);
        tube(fascia(1,.672*d,h-.108,.033),fascia(1,.925*d,h-.146,.034),.011,STEEL,silver,6);
        for(int j=0;j<5;j++)rect(1,.005*d,(.47+j*.043)*d,h-.157-j*.071,.037,.036,TRIM,gunmetal);
        float y=.84;
        panel(-1,.235*d,.632*d,y-.077,y-.157,y-.038,y-.148,.019,PAINT,one);
        trimLine({fascia(-1,.286*d,.948,.01),fascia(-1,.349*d,.912,.012),fascia(-1,.527*d,.709,.012)},.007,PAINT,one,6);
        panel(-1,.363*d,.864*d,.296,.293,.36,.471,.039,PAINT,one);
        panel(-1,.537*d,.873*d,.384,.409,.405,.459,.043,TRIM,rubber);
      }else if(tall){
        // Lower air inlets and a separate tier of projector clusters.
        panel(1,.507*d,.968*d,h-.181,h-.127,h-.081,h-.057,.038,TRIM,black);
        for(int j=0;j<4;j++){
           float x=.555+j*.082;
           panel(1,x*d,(x+.063)*d,h-.158+.012*j,h-.146+.012*j,h-.117+.012*j,h-.111+.012*j,.043,STEEL,k==1?pewter:gunmetal);
        }
        if(k==1)for(int j=0;j<5;j++){
          float y=h-.221-.079*j;
          panel(1,.033*d,.654*d,y-.014,y+.005,y+.023,y+.037,.041,STEEL,steelShade());
          panel(1,.04*d,.63*d,y+.013,y+.028,y+.019,y+.036,.044,CHROME,silver);
        }
        panel(1,.663*d,.934*d,.314,.256,h-.217,h-.14,.041,TRIM,black);
        for(int i=0;i<5;i++)rect(1,d*(.783+i*.026),d*(.792+i*.026),.585,.372,.044,STEEL,gunmetal);
        auto a=topAt(d,.412,.024)+east*d*.036;
        auto b=topAt(d,.299,.205)+east*d*.026;
        auto c=topAt(d,.084,.186)+east*d*.035;
        tri(a,b,c,TRIM,black);
        trimLine({a,b},.011,CHROME,silver);
      }else if(k==0){
        panel(1,.538*d,.941*d,h-.136,h-.094,h-.092,h-.036,.031,TRIM,rubber);
        panel(1,.647*d,.939*d,.306,.321,.392,.595,.034,PAINT,one);
        rect(1,.033*d,.506*d,.379,.013,.036,STEEL,silver);
        for(int j=0;j<4;j++)rect(1,.025*d,.548*d,.274+.028*j,.013,.033,TRIM,rubber);

      }
      // Flank pressed edges, fuel filler cap, and the transition to the anterior fender.
      for(int i=0;i<36;i++){
         auto pt=[&](int j){
           float z=-L+.28+(2*L-.61)*j/36.f;
           float u=shoulder(z)-.168+.021*sinf(z*2.6);
           return sideAt(d,z,u)+east*d*.003;
         };
         tube(pt(i),pt(i+1),tall?.0042:.006,PAINT,one,6);
      }
      if(d<0){
        for(int i=0;i<24;i++){
          auto f=[&](int j){
            float z=s.rear()-.132+.095*cosf(j*pi/12);
            return sideAt(d,z,shoulder(z)-.222+.084*sinf(j*pi/12))+east*d*.002;
          };
          tube(f(i),f(i+1),.0025,TRIM,rubber,4);
        }
      }
   }
 }
 V steelShade(){return rgb(0x696c71);}
