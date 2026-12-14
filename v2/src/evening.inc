// Shared night lighting. Positions, light falloff and reflection lobes stay in world space.
struct Emitter {float4 pos, tint;};
struct NightRig{float4 aim,origin;Emitter poles[12],tails[12];};
float3 nightSky(float3 r,bool detail,float t){
   float e=saturate(r.y);
   float glow=.76+.26*sin(6.1*r.x-3.42*r.z);
   float3 c=mix(float3(.015,.031,.067),float3(.0009,.0032,.012),smoothstep(-.08,.445,e));
#ifdef SNOW
   c=mix(float3(.080,.088,.171),float3(.012,.021,.068),smoothstep(-.08,.51,e));
#endif
   if(detail){
       float2 p=r.xz/(e+.147);
       float f=fbm(p*.82+float2(t*.0053,0));
       c*=.55+.72*f;
       c+=float3(.023,.013,.015)*smoothstep(.36,.71,f)*glow*exp(-e*6.);
   }
   return c;
}
float3 rooms(Hit h,float3 r,float d,thread float& refl,thread float3& N,float3 diffuse){
   float2 uv=fract(h.uv),cell=min(uv,1-uv),id=floor(h.uv);
   bool retail=h.m==SHOPS,hotel=h.m==GRID||h.m==PIERS,ribbon=h.m==RIBBON;
   float seed=floor(h.col.r*235)+h.m;
   float row=hash(float2(seed,id.y)),unit=hash(id+seed),group=hash(float2(floor(id.x*.286)+seed,id.y));
   float aa=clamp(.0002*d,.002,.18);
   float sx=h.m==GRID?.107:(hotel?.082:.022);
   float sy=h.m==GRID?.136:(ribbon?.164:hotel?.069:.047);
   float pane=smoothstep(sx-aa,sx+aa,cell.x)*smoothstep(sy-aa,sy+aa,cell.y);
   float3 frame=(hotel||ribbon?h.col*h.col:float3(.091,.113,.158))*diffuse*(.75+.25*row);
   float warm=retail?.69+.31*unit:hotel?.81+.19*group:smoothstep(.295,.79,group*.35+row*.65);
#ifdef SNOW
   warm=.65+.35*warm;
#endif
   float3 lamp=mix(float3(.59,.834,1),float3(1,.546,.204),warm);
   float power=.29*unit+.45*group+.26*row;
   float on=retail?.19+.8*power:smoothstep(hotel?.595:.55,hotel?.693:.633,power);
#ifdef SNOW
   lamp=mix(float3(1.,.396,.097),float3(1.,.814,.603),1.-warm*.83);
   on=retail?.64+.44*power:smoothstep(hotel?.514:.492,hotel?.635:.615,power);
#endif
   float3 dark=float3(.0015,.0047,.012)*(.42+row*1.34+unit*.52);
   float2 parallax=uv+.37*float2(dot(r.xz,float2(-N.z,N.x)),r.y);
   float blind=smoothstep(.29,.33,abs(parallax.x-.5))*step(.55,unit);
   float view=1.-.66*blind;
   if(!hotel){
      view*=.47+.53*smoothstep(.154,.244,uv.y);
      float led=abs(fract(parallax.x*.86+.42*group)-.5);
      float lightbar=(1.-smoothstep(.252,.282,led))*(1.-smoothstep(.014,.057,abs(parallax.y-.794)));
      view*=.48+.34*uv.y+lightbar*2.17;
      view*=1.-.61*step(.8,row)*step(.19,fract(uv.y*22.));
   }else{
      view*=.226+.91*smoothstep(.8,.98,power)+.53*smoothstep(.18,.56,uv.y);
      view*=.84+.16*sin(uv.x*22.);
   }
   float occ=smoothstep(.159,.251,uv.y+(unit-.5)*.17)*.6+.4;
   float mullion=.61+.39*smoothstep(.006,.024,abs(uv.x-.5));
   float3 room=on*view*occ*lamp*(retail?.57:hotel?.29:.438)*(.374+.83*unit)*mullion;
   refl=pane*mix(.21,.046,on)*(hotel?.271:.793);
   N=normalize(N+float3(.002*unit,.002*row,.004*group));
   return mix(frame,dark+room,pane);
}
float streakNoise(float2 P,float d){
   return .36+.82*noise(P*float2(32.8,9.17))+.24*noise(P*92.33)+.08*noise(P*4.264);
}
#ifdef SNOW
float groove(Hit h){
    float2 p=h.p.xz;
    float s=h.uv.x*3.4;
    float lateral=.122*sin(.156*p.y+3.2)+.053*sin(p.y*.077+p.x*.182);
    float drift=noise(float2(s*.37,p.y*.082))-.5;
    float clump=noise(p*4.64)*.54+noise(p*17.23)*.31+noise(p*72.44)*.15;
    float lane=s-lateral*.68-.178*drift-.077*(noise(p*.5)-.5);
    float x=lane-3.4*round(lane/3.4);
    float track=abs(abs(x)-.792)+(clump-.5)*.357;
    float wet=1.-smoothstep(.108,.409,track);
    float ridge=1.-smoothstep(.016,.036,abs(track-.158));
    float old=1.-smoothstep(.106,.58,abs(abs(x-.185+.44*drift)-.765));
    float between=smoothstep(1.1,1.61,abs(x));
    float wear=.193*(1.-between)+old*.222+wet*(.517+.152*drift)+.174*clump-.133*ridge;
    return saturate(wear);
}
// Use the local panel coordinates and height for grime so that salt on the
// lower doors is stable as the vehicle moves.
float capSalt(Hit h){
    float height=1.-smoothstep(.21,.624,h.p.y);
    float top=smoothstep(.69,.94,h.n.y)*smoothstep(.81,1.23,h.p.y);
    float mottling=noise(float2(h.col.x*31.,h.p.y*42.)+h.uv*24.);
    return saturate((height*(.045+.19*mottling)+top*.35));
}
#endif
float3 localLights(constant NightRig& rig,Hit h,float3 r,float d,float3 N,float3 base,float3 rayMirror){
   float3 p=h.p;
   bool road=h.m==ROAD||h.m==ASPHALT,paint=h.m==PAINT,glass=h.m==WINDSCREEN||h.m==TINT;
   bool ground=road||h.m==PLAZA||h.m==CURB;
#ifdef SNOW
   if(h.m==DECOR)return base;
#endif
   if(d>129||p.y>26||h.m==GLOW||h.m==INTERIOR||h.m==SPRAY||h.m==POOL||d<1.29)return base;
   float3 pos=p-rig.origin.xyz;
   float fwd=dot(pos,rig.aim.xyz),lat=dot(pos.xz,float2(rig.aim.z,-rig.aim.x));
   float3 power=0,highlight=0;
   if(fwd>1.26 && fwd<65){
     float spread=1.-smoothstep(.91,.96,p.y+.006*fwd);
     float z=abs(lat)/(1+.195*fwd);
     float cutoff=(1.-smoothstep(.54,1.93,z))*(1.-smoothstep(13.,62.,fwd));
     float lowBeam=spread*(.66+.36*exp(-abs(z-.35)*3.7));
     float upBeam=.17*(1.-smoothstep(.6,1.89,p.y));
     power+=cutoff*(lowBeam+upBeam)*float3(.167,.194,.245)*smoothstep(2.5,7.6,fwd);
   }
   for(int j=0;j<12;j++){
      float4 w=rig.poles[j].pos;
      if(w.w==0)break;
      float3 delta=w.xyz-p;
      float l2=dot(delta,delta);
      if(l2>1750)continue;
      float3 L=delta*rsqrt(max(.001,l2)),col=rig.poles[j].tint.rgb;
      float n=saturate(dot(L,N)),dist=saturate(1.-l2/1750);
      power+=col*dist*dist*(.091+.909*n)*(.29+.71*saturate(L.y+.1))*3.1/(l2+12.);
      if(road||glass||paint){
          float focus=saturate(dot(rayMirror,L));
          float t=exp2((focus-1.)*(road?180.:632.));
          highlight+=col*t*(road?.127:glass?.51:.38)/(1.+l2*.004);
          if(road){
            float2 m=normalize(delta.xz+1.e-6);
            float a=abs(dot(m,float2(-r.z,r.x)));
            float lobe=exp2(-a*a*1204.)*smoothstep(0.,.53,dot(m,r.xz));
            float slope=abs(L.y+r.y);
            highlight+=col*lobe*exp2(-slope*6.5)*(.111+.091*dist)*dist;
          }
      }
   }
   if(road){
     for(int i=0;i<12;i++){
       float4 a=rig.tails[i].pos;
       if(a.w==0)break;
       float2 dir=a.xz-p.xz;
       float l=dot(dir,r.xz);
       if(l<-.75||l>28)continue;
       float w=abs(dir.x*r.z-dir.y*r.x);
       float width=.102+.019*abs(l);
       float x=w/width;
       float reach=(-r.y*l-a.y);
       float highlightMask=exp2(-x*x*.85-abs(reach)*2.23-abs(l)*.102);
       float3 tint=rig.tails[i].tint.xyz;
       highlight+=tint*(highlightMask*.48+.045*exp2(-.5*dot(dir,dir)));
     }
   }
   if(ground)highlight*=streakNoise(p.xz,d)*(.69+.51*noise(p.xz*float2(7.8,.39)));
   float3 albedo=h.col*h.col;
   if(h.m==ASPHALT)albedo*=.92;
   if(road)albedo*=.56+.32*noise(p.xz*5.64);
#ifdef SNOW
   if(road){
      float wet=h.m==ROAD?groove(h):.357;
      albedo=mix(float3(.71,.768,.84),float3(.064,.071,.093),wet);
      highlight*=.059+.488*wet*wet;
      power*=.91;
   }
   if(h.m==POWDER||h.m==PLAZA||h.m==STONETILE)albedo=float3(.816,.874,.926);
   if(h.m==LEAF)albedo=mix(albedo,float3(.71,.76,.89),.59);
   if(h.m==NEEDLES)albedo*=.71;
   if(h.m>=SIGN&&h.m<WINDSCREEN)return base;
#endif
   if(glass)albedo=float3(.015);
   float weight=1.-smoothstep(75.,129.,d);
   return base+(highlight+albedo*power*(paint?.87:1.))*weight;
}
