#include <metal_stdlib>
#include <metal_raytracing>
using namespace metal;
using namespace raytracing;
struct Vertex {float4 p,n,c;};
struct Pose {float4 X,Y,Z,P,paint;};
struct Camera{float4 eye,right,top,look,params,extra;};
struct Globals{Camera cam,prev;};
struct Vary {float4 p [[position]];uint2 packed [[flat]];float2 uv;};
float3 world(Pose t,float3 p){return t.X.xyz*p.x+t.Y.xyz*p.y+t.Z.xyz*p.z;}
float3 projectPoint(Camera c,float3 v){
    return float3(dot(c.right.xyz,v)/c.right.w,dot(c.top.xyz,v)/c.top.w,dot(c.look.xyz,v));
}
vertex Vary project(uint vid[[vertex_id]],uint iid[[instance_id]],constant Camera& c[[buffer(0)]],device const Vertex* V[[buffer(1)]],device const Pose*T[[buffer(2)]]){
    Pose o=T[iid]; float3 d=world(o,V[vid].p.xyz)+o.P.xyz-c.eye.xyz;
    float3 q=projectPoint(c,d);
    q.xy+=float2(2,-2)*c.params.xy*q.z/c.extra.yz;
    return {float4(q.xy,q.z-.065,q.z),uint2(iid+1,vid/3),float2(vid%3==1?1:0,vid%3==2?1:0)};
}
fragment uint4 recordHit(Vary v[[stage_in]]){return uint4(v.packed,as_type<uint2>(v.uv));}
enum {STONE=1,GLASS,ROAD,GLOW,STEEL,PAINT,TINT,RUBBER,LEAF,PLAZA,CURB,WALL,SHOPS,BRUSH,CHROME,PLANT,ASPHALT,TYRE,TRIM,RIBBON,GRID,PIERS,POOL,SPRAY,STONETILE,SCREEN,INTERIOR,RIDGE,BLUE,SIGN=30,WINDSCREEN=78};
#if defined(SNOW)
constant int POWDER=79,NEEDLES=80,DECOR=81;
constant float3 sun=float3(-.361,.843,-.401);
constant float3 lightTint=float3(.079,.084,.104);
constant float3 amb=float3(.088,.123,.196);
#elif defined(NIGHT)
constant float3 sun=float3(-.361,.843,-.401);
constant float3 lightTint=float3(.021,.031,.056);
constant float3 amb=float3(.053,.077,.133);
#elif defined(AFTERNOON)
constant float3 sun=float3(-.8391,.5274,-.1338);
constant float3 lightTint=float3(1.22,1.034,.821);
constant float3 amb=float3(.424,.459,.505);
#else
constant float3 sun=float3(-.627,.736,-.255);
constant float3 lightTint=float3(1,.92,.81);
constant float3 amb=float3(.465,.484,.522);
#endif
constexpr sampler linearSampler(coord::normalized,address::clamp_to_edge,filter::linear,mip_filter::linear);
float hash(float2 p){
    float3 a=fract(p.xyx*float3(.1031,.103,.0973));
    a+=dot(a,a.yzx+33.33);return fract((a.x+a.y)*a.z);
}
float noise(float2 p){
    float2 i=floor(p),u=fract(p);u=u*u*(3.-2.*u);
    return mix(mix(hash(i),hash(i+float2(1,0)),u.x),mix(hash(i+float2(0,1)),hash(i+1),u.x),u.y);
}
float fbm(float2 p){
    float res=0,w=.52;
    for(int j=0;j<5;j++){res+=noise(p)*w; p=float2(p.x*1.77-p.y*.97,p.x*.97+p.y*1.77)+12.9;w*=.5;}
    return res;
}
#ifdef NIGHT
float3 nightSky(float3,bool,float);
#endif
float3 horizon(float3 dir){return float3(1.55,1.65,1.74);}
float3 sky(float3 r,bool detail,float time){
#ifdef NIGHT
    return nightSky(r,detail,time);
#endif
    float e=max(0.f,r.y),s=saturate(dot(r,sun));
#if defined(AFTERNOON)
    float3 c=mix(horizon(r),float3(.282,.502,.793),smoothstep(-.036,.475,e));
#else
    float3 c=mix(horizon(r),float3(.303,.525,.873),smoothstep(-.04,.58,e));
#endif
    if(detail){
        float2 p=r.xz/(e+.08)*float2(1.48,1.97)+time*.0025;
        float a=fbm(p+fbm(p*.34)*1.8);
        float v=smoothstep(.37,.73,a)*smoothstep(.02,.16,e);
        c=mix(c,mix(float3(2.4,2.23,2.06),float3(.81,.915,1.05),smoothstep(.42,.69,a+.28*e-.17*s)),v);
    }
    return c+lightTint*(.31*powr(s,9.f)+1.2*powr(s,105.f)+23.*(1.-smoothstep(.007,.011,length(r-sun))));
}
float3 air(float3 c,float3 dir,float dist,float h){
#ifdef NIGHT
    float haze=1.-exp(-max(0.f,dist-8.)*(.00145+.00122*exp(-max(0.f,h)*.033)));
#ifdef SNOW
    return mix(c,float3(.069,.087,.155),saturate(haze*1.14));
#else
    return mix(c,float3(.019,.034,.062),haze);
#endif
#endif
    float a=1.-exp(-max(0.f,dist-12.)*(.00041+.00017*exp(-max(h,0.f)*.012)));
#if defined(AFTERNOON)
    return mix(c,float3(.561,.612,.682),a);
#else
    return mix(c,float3(.603,.663,.718),a);
#endif
}
struct Hit{float3 p,n,col;float2 uv;int m;float vel;};
Hit fetch(device const Vertex*V,device const Pose*T,uint face,uint iid,float2 uv,float3 dir){
    Vertex a=V[3*face],b=V[3*face+1],c=V[3*face+2]; Pose t=T[iid];float w=1.-uv.x-uv.y;
    float3 pos=a.p.xyz*w+b.p.xyz*uv.x+c.p.xyz*uv.y;
    float4 n=a.n*w+b.n*uv.x+c.n*uv.y;float3 normal=normalize(world(t,n.xyz));
    if(dot(normal,dir)>0)normal=-normal;
    int m=int(a.p.w);
    return {world(t,pos)+t.P.xyz,normal,a.c.xyz*(m==PAINT?t.paint.rgb:float3(1)),float2(n.w,a.c.w*w+b.c.w*uv.x+c.c.w*uv.y),m,0};
}
// NIGHT_MATERIALS
float3 windows(Hit h,float3 r,float d,thread float& refl,thread float3& N,float3 diffuse){
#ifdef NIGHT
    return rooms(h,r,d,refl,N,diffuse);
#endif
    bool shop=h.m==SHOPS,grid=h.m==GRID,pier=h.m==PIERS,ribbon=h.m==RIBBON,blue=h.m==BLUE;
    float2 p=h.uv,uv=fract(p),cell=min(uv,1-uv),id=floor(p);
    float seed=floor(h.col.r*235)+h.m;
    float row=hash(float2(id.y,seed)),group=hash(float2(floor(id.x*.29)+seed,id.y)),rand=hash(id+seed);
    float aa=clamp(.000219*d,.003,.13);
    float mx=grid?.118:(pier?.082:(ribbon?.014:.017)),my=grid?.143:(ribbon?.158:.017);
    float pane=smoothstep(mx-aa,mx+aa,cell.x)*smoothstep(my-aa,my+aa,cell.y);
    float spandrel=smoothstep(.111-aa,.111+aa,cell.y);
    float cover=step(.638,.32*row+.51*group+.17*rand)*step(1.-.67*group,uv.y);
    float3 glass=(grid||pier||ribbon?float3(.049,.068,.071):h.col*h.col)*(.38+.18*row+.23*group+.13*rand)*(.52+.48*spandrel);
    float3 interior=mix(float3(.013,.018,.016),float3(.057,.047,.031),group)*(.33+.62*row);
    if(shop)glass=interior+float3(.6,.35,.12)*step(.975,rand)*step(.73,uv.y);
    glass+=float3(.062,.056,.046)*cover;
    float mullion=smoothstep(.003,.012+aa,abs(uv.x-.5));
    float halfpane=hash(float2(id.x*2+step(.5,uv.x)+seed,id.y));
    float curtain=smoothstep(.135,.23,abs(uv.x-.5));
    glass*=.79+.23*halfpane+.085*curtain;
    if(grid||pier){
        float blinds=step(.55,rand)*step(.56+.4*group,uv.y);
        glass+=float3(.062,.059,.05)*blinds;
        glass*=.83+.17*mullion;
        glass+=float3(.061,.05,.038)*curtain*step(.71,halfpane);
    }
    if(ribbon)glass*=.84+.16*step(.019,cell.x);
    float3 frame=grid||ribbon||pier?h.col:float3(.178,.211,.229);
    frame=frame*frame*diffuse*(.79+.21*step(.5,uv.y));
    frame*=.931+.058*noise(h.p.xz*.45+h.p.y*.26)+.023*rand;
    if(grid||pier){
       float recess=smoothstep(mx-.046-aa,mx+.001+aa,cell.x)*smoothstep(my-.037-aa,my+aa,cell.y);
       frame*=1.-.52*recess;
    }
    refl=pane*mix(.115,.40,rand*.25+.75)*(1.-.69*cover)*(blue?.211:(grid||pier?.094:(ribbon?.07:.323)))*(.54+.46*spandrel);
    if(pier||grid)glass*=.63+.37*smoothstep(my,.29,cell.y);
    N=normalize(N+float3(.002*rand,.005*(uv.y-.5)+.002*row,.002*group));
    return mix(frame,glass,pane);
}
float3 road(Hit h,float d,float3 r,thread float& refl,thread float3& N){
    float2 p=h.p.xz;
    float grit=noise(p*75.)*.56+noise(p*196.)*.31+noise(p*16.)*.13;
    float patch=noise(p*float2(1.1,1.52))*.37+noise(p*.28)*.33+noise(p*3.6)*.30;
#if defined(AFTERNOON)
    float film=.74+.46*patch+(.73*grit-.36)*(1.-smoothstep(7.,50.,d));
#else
    float film=.77+.41*patch+(.73*grit-.36)*(1.-smoothstep(7.,50.,d));
#endif
    float lane=abs(fract(h.uv.x)-.5)*3.4;
    film*=1.-.16*(1.-smoothstep(.08,.37,abs(lane-.84)));
#if defined(AFTERNOON)
    film*=.923+.095*noise(float2(h.uv.x*4.5,p.y*.14+p.x*.112));
    if(d<60.){
        // Patched bitumen. World space variation follows the pavement, not the camera.
        float2 a=p*.67;
        float n=noise(a+float2(17.52,13.02))+.072*noise(8.*a)+.016*grit;
        float aggregate=smoothstep(.748,.796,n);
        film*=1.-aggregate*.123;
        float split=abs(fract(h.uv.x+.32+.0028*noise(p*.4)+.0009*grit)-.5);
        float seam=(1.-smoothstep(.0011,.0053,split))*smoothstep(.42,.59,noise(p*.21));
        film*=1.-seam*.235;
        float fine=abs(noise(p*.95)+noise(p*8.)*.031+grit*.014-.48);
        film*=1.-.22*(1.-smoothstep(.002,.009,fine))*smoothstep(.66,.72,noise(.26*p));
    }
#else
    film*=.91+.1*noise(float2(h.uv.x*5.,h.uv.y*.22));
#endif
#if defined(SNOW)
    float tile=powr(saturate(h.col.g-h.col.r),.25);
    float exposed=groove(h);
    float soil=smoothstep(.463,.786,patch*.67+grit*.33);
    float3 frost=float3(.84,.932,1.)*(.76+.36*patch+.262*(grit-.5))*(1.-.23*soil);
    float3 slush=float3(.058,.064,.079)*(.47+grit+.38*patch);
    float2 scatter=float2(noise(p*7.73),noise(p*15.82+9.17))-.5;
    N=normalize(float3(scatter.x*.122,1.,scatter.y*.089));
    refl=mix(.014,.067+.239*powr(1.-abs(r.y),4.f),exposed)*(.91+.18*grit);
    return mix(frost,slush,exposed*(1.-tile*.78));
#elif defined(NIGHT)
    float wet=smoothstep(.23,.71,patch+.17*noise(p*.92)-.081);
    float2 ripple=p*float2(12.5,36.2);
    float2 drops=float2(noise(ripple+h.vel*.12),noise(ripple.yx+h.vel*.37))-.5;
    float2 capillary=float2(noise(p*7.),noise(p*4.23+56.))-.5;
    float2 n=(drops*.053+capillary*.031)*(1.-.72*wet);
    N=normalize(float3(n.x,1.,n.y));
    refl=(.051+.41*powr(1.-abs(r.y),4.))*(.59+.69*wet);
    return h.col*h.col*film*.38;
#endif
    refl=.009+.010*powr(1.-abs(r.y),4.);
    return h.col*h.col*film;
}
float3 baseColor(Hit h,float3 r,float d,float shadow,thread float &refl,thread float3& N,texture2d<float> atlas){
    int m=h.m;float3 col=h.col;
    N=h.n;refl=0;
    float3 P=h.p;float ndv=saturate(-dot(N,r));float rim=powr(1.-ndv,4.f);
    float3 sunlit=lightTint*shadow*max(0.f,dot(N,sun))*1.29;
    float3 diffuse=amb*(.32+.42*(1+N.y))+sunlit;
#ifdef NIGHT
#ifdef SNOW
    if(m==DECOR)return col;
    if(m==POWDER){
        float2 st=P.xz+float2(.42,.71)*P.y;
        float grain=noise(st*83.);
        float large=noise(st*2.91);
        float3 albedo=float3(.91,.954,1.)*(.893+.14*large+.142*(grain-.5));
        return albedo*(diffuse*1.17+float3(.018,.021,.028));
    }
    if(m==NEEDLES)return (.21+.73*noise(P.xz*14.+P.y*8.))*col*col*(diffuse+float3(.37,.21,.069));
    if(m==PLAZA||m==STONETILE||m==ASPHALT||m==CURB){
        float2 p=P.xz+float2(P.y*.22,0);
        float n=.36*noise(p*32.)+.45*noise(p*1.8)+.19*noise(p*.47);
        float cover=smoothstep(.143,.47,n+.12);
        if(m==ASPHALT){
          cover=smoothstep(.21,.75,n);
          refl=.039;
          return mix(col*col*.48,float3(.81,.864,.948),cover)*diffuse;
        }
        if(N.y>.38||m==PLAZA)
          return diffuse*float3(.88,.94,1.)*(.801+.238*n);
        if(m==CURB)return mix(col*col,float3(.75,.83,.94),smoothstep(.24,.49,n*.49+P.y))*diffuse;
    }
    if((m==WALL||m==STONE||m==STEEL||m==BRUSH||m==RIDGE)&&N.y>.77&&P.y>2.4){
       float weight=smoothstep(.73,.97,N.y)*(.61+.37*noise(P.xz*4.1));
       return diffuse*mix(col*col,float3(.88,.929,1.),weight);
    }
    if(m==LEAF || m==PLANT){
       float n=noise(P.xz*2.3+P.y*1.47)*.55+noise(P.xz*6.73-P.y*4.1)*.45;
       float cap=smoothstep(.354,.64,n+.23*abs(N.y)+.071*N.y);
       if(m==PLANT)cap*=.83;
       float3 pine=col*col*float3(.28,.283,.213);
       float3 snow=float3(.159,.208,.302)*(.31+.69*n+.158*N.y);
       return mix(pine,snow,cap);
    }
#endif
    if(m==GLOW){
      if(col.r>2.65&&col.b<.1&&col.g<.12)return float3(7.4,.11,.034);
      return col*(col.g>1.5&&col.r<1.?1.4:1.65);
    }
    float radial=length(P.xz-float2(11.26,775.9));
    if(radial<8.1&&P.y>1.06&&(m==BRUSH||m==STEEL)){
      float beam=dot(N,normalize(float3(-.627,-.67,-.318)));
      return col*float3(1.77,.989,.39)*(.26+.69*abs(beam)+.27*max(0.,beam))*(.62+.63*saturate(P.y/30.));
    }
    if(m==TRIM&&col.r>.373&&col.r>col.g*3.1&&col.g<.16&&P.y>.39&&P.y<1.56){
       float brightness=smoothstep(.493,.76,col.r);
       return float3(.062+1.86*brightness,.006+.014*brightness,.004+.007*brightness);
    }
    if(m==TRIM&&col.r>.35&&col.g<.135&&P.y>1.56&&P.y<1.98)return float3(.069,.004,.002);
    if(m==WALL&&P.y>5.3&&col.r>col.b*1.82&&col.r>.55)return col*col*float3(.69,.56,.43);
    if(m==POOL){
      float2 q=P.xz*float2(3.4,13.1)+h.vel*float2(.9,1.32);
      float a=noise(q)-.5,b=noise(q.yx*.42-h.vel*.54)-.5;
      N=normalize(N+float3(a,0,b)*.258);
      refl=.49+.33*rim;
#ifdef SNOW
      return float3(.026,.177,.177)*
#else
      return float3(.008,.137,.231)*
#endif
       (.33+.32*a+exp(-abs(radial-27.)*.41));
    }
    if(m==SPRAY){
       float u=radial>15.?radial+h.vel*5.45:P.y-h.vel*8.;
       float n=noise(float2(u*3.41,P.x*1.91+P.z*1.39));
       float3 led=mix(float3(.079,.55,1.71),float3(.71,1.12,1.29),smoothstep(.32,.71,n));
#ifdef SNOW
       float polar=atan2(P.x-11.26,P.z-775.9);
       float lit=smoothstep(-.26,.23,cos(polar*8.));
       led=mix(float3(1.98,.874,.21),float3(.228,.91,1.23),lit);
       led=mix(led,float3(1.57,1.04,.59),smoothstep(.4,.84,n)*.7);
#endif
       return led*(.082+1.17*n*n+.24*noise(P.xy*32.5+h.vel*5.));
    }
    if(m==INTERIOR)return col*col*float3(.047,.074,.103)*(.53+.26*N.y)+float3(.00071,.0014,.0021);
    if(m==ASPHALT)refl=.158;
#endif
    if(m==GLOW)return col;
    if(m==WINDSCREEN){
        refl=.064+.53*rim;
        return float3(.0035,.0065,.008);
    }
    if(m>=SIGN){
        float2 uv=float2(h.uv.x,(m-SIGN+1-h.uv.y)/48.);
        int id=m-SIGN;
        bool plate=id==0||id==1||(id>=22&&id<=29)||id==42||id>=44;
        if(plate)uv.x=.5+.64*(uv.x-.5);
        float text=atlas.sample(linearSampler,uv,level(max(0.f,log2(d*.18)))).r;
        float3 bg=id>=4&&id<=7||id==12||id==34?float3(.005,.078,.26):
          (id>=36&&id<=39?float3(.006,.145,.064):float3(.005,.01,.016));
        if(id==14||id==15){bg=float3(.282,.226,.172)*(.33+.44*shadow);col=id==14?float3(.013,.009,.007):float3(.045,.035,.024);}
#if defined(AFTERNOON)
        if(id==30){bg=float3(.052,.265,.47)*diffuse;col=float3(.72,.86,.93);}
        if(id==31){bg=float3(.74,.84,.92)*diffuse;col=float3(.019,.071,.14);}
#endif
        if(id==32||id==33)bg=float3(.005,.182,.048);
#if defined(AFTERNOON)
        if(plate){bg=id==42?float3(.84,.62,.062):float3(.78);col=float3(.009);bg*=.71+.29*saturate(shadow);}
#else
        if(plate){bg=id==42?float3(.84,.62,.062):float3(.78);col=float3(.009);}
#endif
        if(plate){
            float2 local=abs(h.uv-.5);
            float2 screw=(local-float2(.456,.311))*float2(3.15,1.);
            float drill=length(screw);
            float rimDist=min((.5-local.x)*3.15,.5-local.y);
            bg*=.56+.44*smoothstep(.005,.043,rimDist);
            if(drill<.025)bg=float3(.052,.055,.057)*(1.+1.74*smoothstep(.01,.021,drill));
        }
#ifdef NIGHT
        if(plate)return mix(bg*.345,col*.39,text);
        if(id==14||id==15){bg=float3(.061,.043,.032);col=float3(1.12,.815,.53);}
        return mix(bg*.64,col*1.13,text);
#else
        return mix(bg,col,text);
#endif
    }
    if(m==ROAD)return road(h,d,r,refl,N)*diffuse;
    if(m==POOL){
        float2 q=P.xz-float2(11.26,775.9);
        float k=length(q);
        float foam=.68*exp(-.79*abs(k-24.))+.61*exp(-.95*abs(k-26.1))+.5*exp(-abs(k-8.2));
        float2 dp=P.xz*float2(4.1,14.2)+h.vel*float2(.74,1.36);
        float x=noise(dp)-.5;
        float z=noise(dp.yx*.56-.84*h.vel)-.5;
        N=normalize(N+float3(x,0,z)*(.128+.25*foam));
        refl=.26+.415*rim;
        float glint=powr(saturate(dot(reflect(r,N),sun)),290.f);
        return col*col*diffuse*.6+foam*float3(.19,.22,.22)*(1.+x)+glint*lightTint*3.2;
    }
    if(m==SPRAY){
        float radius=distance(P.xz,float2(11.26,775.9));
        float advect=radius>15.?radius+h.vel*5.45:P.y-h.vel*8.;
        float spark=noise(float2(advect*4.21,P.x*1.25+P.z*1.58));
        float atom=noise(P.xy*21.5+P.z*17.9+h.vel*9.);
        return col*float3(.81,.88,.945)*(.129+(.28+1.82*spark)*atom+1.24*smoothstep(.68,.93,spark));
    }
    if(m==INTERIOR)return col*col*(.33+N.y*.12+.043*noise(P.xz*473))+.004;
    if(m==STONETILE){float2 p=fract(h.uv); col*=((min(p.x,p.y)<.024)?.68:1.)*(.94+.09*noise(P.xz*1.92+P.y));}
    if(m==SCREEN){col*=.43+.57*smoothstep(.13,.23,fract(h.uv.x*3));}
    if(m==RIDGE){refl=.19;col*=.7+.29*sin(h.uv.y*8.);}
    if(m==CURB||m==ASPHALT){
       float stain=noise(P.xz*2.04+P.y)*.33+noise(P.xz*17.+P.y*14.)*.67;
       col*=.77+.29*stain;
       if(m==ASPHALT)col=mix(float3(.25),col,smoothstep(.18,.35,stain));
       if(m==CURB)col*=.71+.31*smoothstep(.1,.49,P.y);
    }
    if(m==WALL||m==STONE)col*=.94+.09*noise(P.xz*.52+P.y*.4)+.035*(noise(P.xz*132.+P.y*96.)-.5);

    if(m==GLASS||m==SHOPS||m==RIBBON||m==GRID||m==PIERS||m==BLUE){
        if(abs(N.y)<.5)return windows(h,r,d,refl,N,diffuse);
        col=float3(.26,.32,.38);
    }
    if(m==LEAF||m==PLANT){
        float var=noise(P.xy*4.73+P.z*1.71);
        return col*col*(.29+.94*var)*(diffuse+float3(.087,.11,.064)+.48*lightTint*powr(saturate(dot(r,sun)),6.f));
    }
    if(m==PLAZA){
        float2 u=fract(P.xz*float2(.83,1.27)); col*=.55+.27*step(.032,min(u.x,u.y));
        refl=.13+.19*rim;
    }

    if(m==PAINT){
#ifdef NIGHT
#ifdef SNOW
        float f=powr(1.-smoothstep(.17,.738,P.y),1.6);
        float s=capSalt(h);
        float3 snowPaint=col*col*(diffuse*.978+float3(.012,.018,.03))*(.47+.53*smoothstep(.071,1.24,P.y));
        refl=(.111+.57*rim)*(1.-.72*s);
        return mix(snowPaint,float3(.188,.204,.241),s*(.55+.45*f));
#endif
        refl=.123+.568*rim;
        return col*col*(diffuse*.911+float3(.009,.014,.027))*(.37+.63*smoothstep(.071,1.24,P.y));
#endif
        float spec=powr(saturate(dot(reflect(r,N),sun)),175.f)*shadow;
        refl=.061+.616*rim;
        float light=.17;
        float lift=mix(.26,.96,smoothstep(.07,1.24,P.y));
        float dust=.013*(1.-smoothstep(.25,.69,P.y))*(.66*noise(P.xy*7.4+P.z*4.2)+.34*noise(P.xy*87.-P.z*66.));
        float coat=.984+.027*noise(P.xy*189.+P.z);
        float3 halfRay=normalize(sun-r);
        float flake=powr(saturate(dot(halfRay,N)),48.)*.156*shadow;
        return col*col*(diffuse*.78+float3(.123,.116,.108)+lightTint*(.52+.39*N.y)*light)*(1.-.42*rim)*lift*coat+lightTint*(spec*4.+flake*(.17+.83*col))+dust*float3(.62,.515,.42);
    }
    if(m==TINT&&h.col.r>.20){refl=.14+.23*rim;return float3(.008,.014,.019);}
    if(m==TINT){refl=.087+.395*rim;return float3(.005,.01,.014);}
    if(m==STEEL)refl=.053+.12*rim;
    if(m==CHROME)refl=.75;
    if(m==TYRE)return float3(.011,.013,.019)*(.58+N.y*.36+noise(P.xy*63+P.z)*.38);
    if(m==TRIM)refl=.044+.085*rim;
    return col*col*diffuse;
}
float2 screen(Camera c,float3 P){
    float3 a=projectPoint(c,P-c.eye.xyz);return .5+float2(.5,-.5)*a.xy/max(.02f,a.z);
}
kernel void shade(texture2d<uint,access::read>visibility[[texture(0)]],texture2d<float,access::read_write> light[[texture(1)]],
    texture2d<float> atlas[[texture(2)]],texture2d<float,access::write> motion[[texture(3)]],
    constant Globals& g[[buffer(0)]],device const Vertex*V[[buffer(1)]],device const Pose*T[[buffer(2)]],
    instance_acceleration_structure scene[[buffer(3)]],
#ifdef NIGHT
    constant NightRig& rig[[buffer(4)]],
#endif
    uint2 pos[[thread_position_in_grid]]){
    Camera c=g.cam;
    float2 uv=(float2(pos)+.5-c.params.xy)/c.extra.yz;
    float2 q=(uv*2.-1.)*float2(c.right.w,-c.top.w);
    float3 r=normalize(c.look.xyz+c.right.xyz*q.x+c.top.xyz*q.y);
    float t=c.eye.w;int quality=int(c.extra.x);
    uint4 raw=visibility.read(pos);
#if defined(AFTERNOON)
    float3 out;bool cabinSurface=false;
#else
    float3 out;
#endif
    float3 prev=c.eye.xyz+r*1700;
    if(raw.x==0)out=sky(r,true,t);
    else{
        uint iid=raw.x-1;
        Hit h=fetch(V,T,raw.y,iid,as_type<float2>(raw.zw),r);
        float d=length(h.p-c.eye.xyz);
        prev=h.p-float3(0,0,h.vel/30.);
        if(h.m==SPRAY||h.m==POOL)h.vel=t;
#ifdef NIGHT
        if(h.m==ROAD)h.vel=t;
#endif
#if defined(AFTERNOON)
        cabinSurface=h.m==INTERIOR || d<1.32;
#endif
        float shadow=quality>0?1.:.38;
        intersector<triangle_data,instancing> tracer;
        tracer.assume_geometry_type(geometry_type::triangle);
        tracer.force_opacity(forced_opacity::opaque);
        float phase=(c.params.z+mix(.103,.897,hash(float2(pos)*.41+37.1)))/c.params.w;
        float angle=6.2831853*fract(c.params.z*.61803398875+hash(float2(pos)+.85));
        float2 disk=float2(cos(angle),sin(angle))*sqrt(phase);
#ifndef NIGHT
        if(quality>0&&h.m!=GLOW&&h.m!=GLASS&&dot(h.n,sun)>0&&d<325){
            tracer.accept_any_intersection(true);
            float3 toSun=quality>2?normalize(sun+float3(disk.x,0.,disk.y)*.008):sun;
            auto oc=tracer.intersect(ray(h.p+h.n*.014,toSun,.004,380.),scene,1u);
            if(oc.type!=intersection_type::none)shadow=.042;
            tracer.accept_any_intersection(false);
        }
#endif
        float3 N;float refl;
        float3 direct=baseColor(h,r,d,shadow,refl,N,atlas);
        if(h.m==WINDSCREEN&&d<94){
            auto through=tracer.intersect(ray(h.p+r*.009,r,.007,4.75),scene,2u);
            float3 cabin=float3(.016,.023,.026);
            if(through.type!=intersection_type::none){
                uint ix=through.instance_id;float rr;float3 nn;
                Hit seat=fetch(V,T,uint(T[ix].P.w)/3+through.primitive_id,ix,through.triangle_barycentric_coord,r);
                cabin=.23*baseColor(seat,r,d+through.distance,.075,rr,nn,atlas);
            }
            float incidence=saturate(-dot(h.n,r));
            direct+=cabin*(.23+.49*incidence);
        }
#ifdef NIGHT
        direct=localLights(rig,h,r,d,N,direct,reflect(r,N));
        bool matte=h.m<SIGN;
#ifdef SNOW
        matte=matte||h.m==POWDER||h.m==NEEDLES;
#endif
        if(quality>=3&&d<88.&&h.m!=GLOW&&matte&&h.m!=GLASS&&h.m!=SPRAY){
          float3 a=normalize(cross(N,abs(N.y)<.95?float3(0,1,0):float3(1,0,0)));
          float3 rayDir=normalize(N*sqrt(1.-phase)+a*disk.x+cross(N,a)*disk.y);
          auto ao=tracer.intersect(ray(h.p+h.n*.009,rayDir,.004,6.8),scene,1u);
          if(ao.type!=intersection_type::none){
             float weight=.79*(1.-smoothstep(.14,5.45,ao.distance))*(1.-smoothstep(49.,88.,d));
             direct*=1.-weight;
             refl*=1.-weight*.44;
          }
          float rough=h.m==ROAD?.018:h.m==POOL?.085:h.m==PAINT?.016:h.m==CHROME?.013:.049;
          N=normalize(N+rough*(a*disk.x+cross(N,a)*disk.y));
        }
#else
        if(quality>=3&&d<(quality>=4?320.f:84.f)&&h.m!=GLOW&&h.m<SIGN&&h.m!=TINT&&h.m!=GLASS){
            float3 a=normalize(cross(N,abs(N.y)<.95?float3(0,1,0):float3(1,0,0)));
            float3 aoDir=normalize(N*sqrt(1.-phase)+a*disk.x+cross(N,a)*disk.y);
            float reach=quality>=4?174.:3.1;
            auto ao=tracer.intersect(ray(h.p+h.n*.009,aoDir,.004,reach),scene,1u);
            if(ao.type!=intersection_type::none){
                float obscurity=.59*(1.-smoothstep(.05,3.1,ao.distance))*(1.-smoothstep(60.,84.,d));
                if(quality>=4){
                    // Single cosine-weighted diffuse bounce. Evaluate the secondary sun visibility.
                    uint obj=ao.instance_id;
                    Hit gather=fetch(V,T,uint(T[obj].P.w)/3+ao.primitive_id,obj,ao.triangle_barycentric_coord,aoDir);
                    float shadow2=.08;
                    if(dot(gather.n,sun)>.01){
                        tracer.accept_any_intersection(true);
                        auto block=tracer.intersect(ray(gather.p+gather.n*.014,sun,.007,346.),scene,1u);
                        shadow2=block.type==intersection_type::none?1.:.047;
                        tracer.accept_any_intersection(false);
                    }
                    float bounceR;float3 bN;
                    float3 radiance=baseColor(gather,aoDir,d+ao.distance,shadow2,bounceR,bN,atlas);
                    float3 indirect=clamp(radiance+min(bounceR,.32)*float3(.3,.34,.41),.002,1.3);
                    float occ=(1.-smoothstep(12.,reach,ao.distance))*(1.-smoothstep(220.,320.,d));
                    float weight=mix(.62,.93,1.-smoothstep(.15,5.,ao.distance));
                    float skyWeight=1.-.65*shadow*saturate(dot(N,sun));
                    float3 adjust=clamp(indirect/float3(.45,.51,.578),.095,1.42);
                    direct*=mix(float3(1),adjust,occ*weight*skyWeight);
                }else direct*=1.-obscurity;
                refl*=1.-obscurity*.46;
            }
            if(quality>=4){
               float rough=h.m==WINDSCREEN?.004:h.m==PAINT?.012:h.m==CHROME?.013:h.m==POOL?.058:.085;
               N=normalize(N+rough*(a*disk.x+cross(N,a)*disk.y));
            }
            if(h.m==ROAD)N=normalize(N+float3(disk.x,0.,disk.y)*.0046);
        }
#endif
        if(refl>.025||(quality>=4&&h.m==ROAD&&d<51.
#ifdef SNOW
            &&refl>.02
#endif
        )){
            float3 dir=reflect(r,N);
            float3 indirect=sky(dir,false,t);
            bool trace=(h.m==ROAD||h.m==PAINT||h.m==TINT||h.m==CHROME||quality>=2);
            if(quality>0&&trace&&d<540.){
                auto hit=tracer.intersect(ray(h.p+h.n*.012,dir,.005,720.),scene,1u);
                if(hit.type!=intersection_type::none){
                    uint obj=hit.instance_id;
                    Hit h2=fetch(V,T,uint(T[obj].P.w)/3+hit.primitive_id,obj,hit.triangle_barycentric_coord,dir);
                    if(h2.m==ROAD)h2.vel=t*14.;
                    float r2;float3 N2;
                    float3 reflected=baseColor(h2,dir,d+hit.distance,.4,r2,N2,atlas);
                    if(r2>.05){
                        float3 bounce=reflect(dir,N2);
                        float3 env=bounce.y>0?sky(bounce,false,t)*.42:float3(.034,.055,.087);
                        if(quality>=3&&d<64&&hit.distance<64&&(h.m==PAINT||h.m==TINT||h.m==ROAD)){
                            auto twice=tracer.intersect(ray(h2.p+N2*.019,bounce,.007,158.),scene,1u);
                            if(twice.type!=intersection_type::none){
                                uint b=twice.instance_id;
                                Hit third=fetch(V,T,uint(T[b].P.w)/3+twice.primitive_id,b,twice.triangle_barycentric_coord,bounce);
                                if(third.m==ROAD)third.vel=t*14.;
                                float rr;float3 n3;
                                env=baseColor(third,bounce,d+hit.distance+twice.distance,.27,rr,n3,atlas);
                            }
                        }
                        reflected+=r2*env;
                    }
                    indirect=air(reflected,dir,hit.distance,h2.p.y);
                }else if(dir.y<0)indirect=float3(.042,.062,.086);
            }else if(dir.y<0)indirect*=.074;
            if(h.m==ROAD)indirect=min(indirect,float3(7.5,6.,5.));
            direct+=refl*indirect;
        }
        if((h.m==ROAD||h.m==WALL)&&quality>0&&quality<4&&d<94){
            tracer.accept_any_intersection(true);
            auto occ=tracer.intersect(ray(h.p+float3(0,.01,0),float3(0,1,0),.02,7.),scene,1u);
            if(occ.type!=intersection_type::none)direct*=mix(.22,.81,saturate(occ.distance/5.));
        }
        out=air(direct,r,d,h.p.y);
    }
#if defined(AFTERNOON)
    // Weak laminated glass absorption and a reflected dash lip on the lower windshield.
    if(!cabinSurface){
        float forward=1.-smoothstep(43.5,48.5,t);
        float2 local=float2(q.x-.063,q.y+.045);
        float sweep=.34*powr(abs(local.x+.19),2.);
        float w=local.y+.203+sweep*.31;
        float lip=(1.-smoothstep(.002,.012,abs(w)))*.0035;
        float dash=(1.-smoothstep(-.083,.053,w))*.004;
        float glints=(1.-smoothstep(.004,.039,abs(w-.042)))*.0028;
        float vent=(1.-smoothstep(.025,.19,abs(fract(local.x*28.+local.y*9.)-.5)))*glints;
        float fresnel=.035+.073*powr(saturate(1.-.65*r.y),3.);
        out=out*mix(float3(.97,.986,.996),float3(.936,.985,.972),forward);
        out+=forward*(float3(.0028,.0032,.0035)+(lip+dash+vent)*float3(.92,.95,.96))*fresnel*9.1;
    }
#endif
#ifdef NIGHT
    if(c.params.z>=c.params.w-1.1)motion.write(float4(length(prev-c.eye.xyz),0,0,0),pos);
#endif
    if(c.extra.w==2.)motion.write(float4(screen(g.prev,prev)-uv,0,0),pos);
    float3 old=c.params.z>.1?light.read(pos).rgb:float3(0);
    light.write(float4(old+clamp(out,0.f,45.f)/c.params.w,1),pos);
}
float3 film(float3 v){
    v=max(float3(0),v);
    return saturate((v*(2.51*v+.03))/(v*(2.43*v+.59)+.14));
}
// NIGHT_OPTICS
kernel void grade(texture2d<float> image[[texture(0)]],texture2d<float,access::write> out[[texture(1)]],
#ifdef NIGHT
constant Camera& camera[[buffer(0)]],constant NightRig& rig[[buffer(1)]],
texture2d<float,access::read> weatherZ[[texture(2)]],texture2d<float,access::read> drops[[texture(3)]],
#endif
uint2 p[[thread_position_in_grid]]){
    float2 dim=float2(image.get_width(),image.get_height());
    float2 uv=(float2(p)+.5)/dim;
    float3 col=image.read(p).rgb;
    float vignette=1.-.17*dot(uv-.5,uv-.5);
#ifdef NIGHT
    col=glazing(image,uv,dim,camera,rig,weatherZ.read(p).r,drops.read(p));
    col=film(col*vignette*.849);
#else
    col=film(col*vignette*.635);
#endif
    col=powr(max(float3(0),col),float3(.46))+.004;
    out.write(float4(col,1),p);
}
kernel void finish(texture2d<float,access::read> image[[texture(0)]],texture2d<float> atlas[[texture(1)]],constant Camera& c[[buffer(0)]],device uchar4* result[[buffer(1)]],uint2 p[[thread_position_in_grid]]){
    float2 uv=(float2(p)+.5)/float2(image.get_width(),image.get_height());
    float t=c.eye.w;
    float3 col=image.read(p).rgb;
    col+=(hash(float2(p)+floor(t*30)*float2(2,7))-.5)*.006;
    uint idx=p.y*image.get_width()+p.x;
    if(c.extra.w==3.)((device ushort4*)result)[idx]=ushort4(ushort3(saturate(col)*65535.+.5),65535);
    else result[idx]=uchar4(uchar3(saturate(col)*255.+.5),255);
}
