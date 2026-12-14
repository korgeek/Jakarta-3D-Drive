// Lens scatter computed once per accumulated HDR frame.
float3 diffusion(texture2d<float> im,float2 uv,float2 size){
   constexpr sampler mip(coord::normalized,address::clamp_to_edge,filter::linear,mip_filter::linear);
   float3 spill=0;
   float level0=log2(size.y/1080.);
   for(int i=0;i<4;i++){
      float m=float(i);
      float scale=m+2.25+level0;
      float2 radius=exp2(scale)*.584/size;
      float3 a=im.sample(mip,uv+radius,level(scale)).rgb+im.sample(mip,uv-radius,level(scale)).rgb;
      radius.x=-radius.x;
      a+=im.sample(mip,uv+radius,level(scale)).rgb+im.sample(mip,uv-radius,level(scale)).rgb;
      spill+=max(float3(0.),a*.25-.042)*(.028+.025*m);
   }
   return spill;
}
// A camera-following 96 m square of *world* cells. Each drop follows its own
// velocity. The previous view provides camera motion during the 0.52 shutter.
struct Streak {float4 position [[position]]; float2 pt; float4 rgba;float z;};
vertex Streak shower(uint vert[[vertex_id]],uint index[[instance_id]],constant Globals& g[[buffer(0)]]){
   uint cell=index>>8,lane=index&255;
   Camera c=g.cam;
   float2 square=floor(c.eye.xz*.25)+float2(cell%24,cell/24)-12;
   float2 key=square+float2(lane*1.313,lane*2.387);
   float a=hash(key),b=hash(key+34.1),e=hash(key-16.87),f=hash(key+.379);
   float t=c.eye.w;
#ifdef SNOW
   float fall=1.21+1.14*f;
   float y=fract(e-t*fall/18.)*18.;
   float phi=6.28318*b+t*(.717+.44*a);
   float phase=t*1.58+6.28318*e;
   float2 xz=(square+float2(a,b))*4.+float2(-.35,.124)*(y-6.);
   xz+=float2(.52*sin(phi),.29*cos(phase));
   float3 s=float3(xz.x,y,xz.y),v=float3(.35*fall+.52*(.717+.44*a)*cos(phi),-fall,-.124*fall-.4582*sin(phase));
#else
   float fall=7.65+3.72*f;
   float y=fract(e-t*fall/18.)*18.;
   float2 xz=(square+float2(a,b))*4.+float2(-.225,.108)*(y-6.);
   float3 s=float3(xz.x,y,xz.y),v=float3(.225,-1,-.108)*fall;
#endif
   float3 delta=s-c.eye.xyz;
   float z=length(delta);
   float3 q=projectPoint(c,delta);
   if(q.z<1.15||z>41.8||any(abs(q.xy)>q.z*1.31))return {float4(2,2,0,1),0,0,0};
   float3 q0=projectPoint(g.prev,s-v/30.-g.prev.eye.xyz);
   float2 center=q.xy/q.z;
   float2 size=c.extra.yz;
   float2 stretch=(center-q0.xy/max(.07f,q0.z))*size*.26;
#ifdef SNOW
   float len=max(.0001f,length(stretch));
   float2 axis=len>.001?stretch/len:float2(0,1);
   float2 side=float2(-axis.y,axis.x);
   float r=clamp((.764+(3.61+11.47*f*f)/z)*size.y/1080.,.77,11.);
   float2 coord=float2(vert==0||vert==3||vert==5?-1.:1.,vert==0||vert==1||vert==3?-1.:1.);
   float elong=min(.38*len,r*3.);
   float2 pp=center+2.*(side*r*coord.x+axis*(elong+r)*coord.y)/size;
   float depth=(1.-smoothstep(16.,39.,z))*smoothstep(1.49,3.2,z);
   float weight=(.069+.891*f*f*f)*depth*smoothstep(.07,.38,y)*(1.-smoothstep(16.,17.97,y));
   weight*=r/(r+elong*.536);
   return {float4(pp,0,1),coord,float4(float3(.72,.873,1.19)*weight,weight*.796),z};
#else
   float len=max(.172f,length(stretch));
   float2 axis=stretch/len;
   float2 side=float2(-axis.y,axis.x);
   float w=clamp((.669+2.43/z)*size.y/1080.,.48,2.2);
   float strength=(.004+.097*powr(f,5.))*(1.-smoothstep(15.,41.,z))*smoothstep(1.65,4.,z)*smoothstep(.09,.4,y);
   float2 coord=float2(vert==0||vert==3||vert==5?-1.:1.,vert==0||vert==1||vert==3?-1.:1.);
   float2 pp=center+2.*(side*w*coord.x+axis*(len*.5+.55)*coord.y)/size;
   return {float4(pp,0,1),coord,float4(float3(.71,.85,1.)*strength,strength*.69),z};
#endif
}
fragment float4 scatter(Streak p[[stage_in]],texture2d<float,access::read> zbuf[[texture(0)]]){
   float behind=zbuf.read(uint2(p.position.xy)).r-p.z;
#ifdef SNOW
   float rr=dot(p.pt,p.pt);
   float k=smoothstep(.001,.21,behind)*(1.-smoothstep(.047,.984,rr));
#else
   float k=smoothstep(.01,.31,behind)*(1.-smoothstep(.12,1.,abs(p.pt.x)))*(1.-smoothstep(.48,1.,abs(p.pt.y)));
#endif
   return p.rgba*k;
}
float3 sampleGlass(texture2d<float> im,float2 uv){
    constexpr sampler lin(coord::normalized,address::clamp_to_edge,filter::linear);
    return im.sample(lin,uv,level(0.)).rgb;
}
struct Wipe {float age,blade,ridge;};
Wipe wiper(float2 p,float t,float2 pivot,float reach){
    float2 u=p-pivot;
    float rad=length(u),angle=atan2(u.y,-u.x);
    float phase=fract((t+.18)/2.31)*2.31;
    float stroke=1.41;
    float blade=.061+1.58*powr(max(.0f,sin(3.141593*saturate(phase/stroke))),2.f);
    float a=(angle-.061)/1.58;
    float zone=smoothstep(.116,.191,rad)*(1.-smoothstep(reach-.009,reach+.008,rad))*step(0.,a)*step(a,1.);
    float time=asin(sqrt(saturate(a)))*stroke/3.141593;
    float since=phase>stroke-time?phase-(stroke-time):phase>=time?phase-time:phase+2.31-(stroke-time);
    float blur=.018*1.58*3.14159/stroke*abs(sin(6.283185*phase/stroke));
    float dist=abs(blade-angle)*rad;
    float opacity=(1.-smoothstep(.006,.016+rad*blur,dist))*.019/(.019+.72*rad*blur);
    opacity*=smoothstep(.13,.18,rad)*(1.-smoothstep(reach-.008,reach+.003,rad));
    float arm=(1.-smoothstep(.004,.011+rad*blur,abs((blade-angle)*rad-.021)))*(1.-smoothstep(.462,.501,rad));
    float smear=zone*(.61+.37*noise(float2(rad*819.,18.)))*exp(-since*9.)*smoothstep(.003,.038,since);
    return {mix(7.f,since,zone),saturate(opacity+arm*.59),smear};
}
// Persistent bead populations in driver-relative glass coordinates. The sweep
// clears a circular sector, leaving a short-lived, streaked film.
float4 bead(float2 p,float density,float t,float age,float drip,float wind){
   float2 q=p*density;
   float2 id=floor(q);
   float k=hash(id+density),seed=hash(id+3.54);
   float speed=.223+.186*seed;
   float birth=fract(t*speed+k);
   float life=smoothstep(.01,.084,birth)*(1.-smoothstep(.84,1.,birth));
   float wet=smoothstep(.025+1.38*k*k,.164+1.38*k*k,age);
   float size=.047+.187*powr(hash(id+96.4),1.32f);
   float slide=drip*powr(birth,2.7f)*smoothstep(.09,.234,size);
   float2 center=float2(.268+.432*seed+.029*sin(slide*23.)+wind*slide,.68-.43*hash(id+.813)-.19*slide);
   float2 b=(fract(q)-center)/size;
   b.y*=.93-.28*slide;
   float d=length(b)+.045*sin(b.x*5.3)*sin(3.7*b.y);
   float mask=(1.-smoothstep(.43,1.19,d))*life*wet*(.52+.46*step(.44,hash(id+1.)));
   float glow=(1.-smoothstep(.17,.76,length(b-float2(-.14,-.52))))*mask;
   return float4(b*mask,mask,glow);
}
float3 glazing(texture2d<float> im,float2 uv,float2 size,Camera c,constant NightRig& rig,float d,float4 drops){
    float3 scene=im.read(uint2(uv*size)).rgb;
    float3 halo=diffusion(im,uv,size);
    if(d<1.32)return scene+halo*.21;
    float t=c.eye.w;
    float2 q=(uv*2.-1.)*float2(c.right.w,-c.top.w);
    float3 ray=normalize(c.look.xyz+c.right.xyz*q.x+c.top.xyz*q.y);
    float2 glass=float2(atan2(dot(ray.xz,float2(rig.aim.z,-rig.aim.x)),dot(ray,rig.aim.xyz)),ray.y/max(.62f,length(ray.xz)));
#ifdef SNOW
    // The warm, cleared windshield retains a little frost at its perimeter.
    float sideEdge=abs(glass.x-.021);
    float frost=noise(glass*119.)*.33+noise(glass*241.)*.15+noise(glass*29.)*.52;
    float rim=1.-smoothstep(.003,.073,abs(sideEdge-.609)+.024*(frost-.5));
    float lower=(1.-smoothstep(-.307,-.231,glass.y+.021*frost));
    float ice=saturate(.26*rim+.64*lower)*smoothstep(.284,.793,frost);
    float3 snowScene=mix(scene,float3(.34,.392,.499),ice*.53)+halo*1.18;
    // Rear lamp pairs locate the wheels. Keep the wake below the bumper
    // and reject occluded wheels and headlights of approaching traffic.
    if(ray.y<.015){
       for(int j=0;j<12;j++){
          float4 lamp=rig.tails[j].pos;
          if(lamp.w==0.)break;
          float3 tint=rig.tails[j].tint.rgb;
          if(tint.b>.1)continue;
          float3 vec=lamp.xyz-c.eye.xyz;
          vec.y=.14-c.eye.y;
          float reach=dot(vec,ray);
          if(reach<3.2||reach>41.||reach>d+1.1)continue;
          float side=dot(ray.xz,float2(-vec.z,vec.x));
          if(abs(side)>.95)continue;
          float3 point=c.eye.xyz+ray*(reach-.74);
          float grain=noise(point.xz*3.43+float2(1.1*t,7.36*t));
          float height=point.y-.132-.09*grain;
          float a=exp(-side*side*8.4-18.*height*height)*(.045+.178*grain);
          a*=smoothstep(-.07,.109,point.y)*(1.-smoothstep(27.,41.,reach));
          snowScene=mix(snowScene,float3(.264,.297,.401)+tint*.024,a);
       }
    }
    float3 illumination=float3(1.)+min(float3(2.7),halo*11.);
    float soft=smoothstep(.02,.21,length(scene));
    return snowScene*(1.-saturate(drops.a))+drops.rgb*(.86+.267*soft)*illumination;
#else
    Wipe a=wiper(glass,t,float2(.523,-.437),.884);
    Wipe b=wiper(glass,t,float2(-.181,-.438),.798);
    float age=min(a.age,b.age),blade=max(a.blade,b.blade);
    float rain=smoothstep(.58,1.14,abs(glass.x))+.425;
    glass+=.004*float2(noise(glass*18.),noise(glass*18.+.58));
    float4 water=bead(glass,48.,t,age,1.,.049);
    water+=.29*bead(glass+1.,107.,t,age,0.,.04);
    water+=.17*bead(glass+3.41,186.,t,age,0.,.03);
    // Thin tracks where beads outside the wipers' reach combine and run.
    float2 lane=float2(19.*glass.x+glass.y*1.14+.11*sin(glass.y*27.+t*.51+glass.x*39.),glass.y*2.4);
    float k=hash(float2(floor(lane.x),15.37));
    float head=fract(lane.y+t*(.19+.63*k)+k);
    float track=(1.-smoothstep(.0,.049,abs(fract(lane.x)-k*.8-.1)))*(1.-smoothstep(.02,.51,head))*smoothstep(.64,2.45,age)*step(.37,k);
    water.xy+=track*float2(.46*sin(head*40.+t),.24);
    water.z+=track;
    float2 normal=water.xy*.034;
    float3 refractColor=sampleGlass(im,uv+normal)+sampleGlass(im,uv+normal*.62);
    float fresnel=saturate(water.z*.94);
    float3 through=mix(scene,refractColor*.419,fresnel);
    float sparkle=water.w*(.008+min(.35,length(halo)*2.4+length(scene)*.077))*(.57+rain);
    sparkle+=.003*track;
    through+=float3(.85,.942,1.)*sparkle;
    float3 wet=through+halo*(1.09+water.z*.64);
    wet=mix(wet,wet*.928+float3(.006,.009,.014),max(a.ridge,b.ridge));
    wet=wet*(1.-saturate(drops.a))+drops.rgb*(1.16+min(3.85,length(halo)*19.));
    // The rear pair of running lights also anchor small clouds of spray.
    if(ray.y<.025){
       for(int j=0;j<12;j++){
          float4 lamp=rig.tails[j].pos;if(lamp.w==0.)break;
          float3 vec=lamp.xyz-c.eye.xyz;
          vec.y=.22-c.eye.y;
          float reach=dot(vec,ray);
          if(reach<3.1||reach>45.||reach>d+2.6)continue;
          float3 point=c.eye.xyz+ray*max(1.f,reach-.89);
          float side=dot(ray.xz,float2(-vec.z,vec.x));
          float level=point.y-.231;
          float alpha=exp(-side*side*4.9-9.81*level*level);
          alpha*=smoothstep(-.08,.14,point.y)*(1.-smoothstep(31.,45.,reach));
          float texture=noise(point.xz*2.23+float2(t*1.4,t*6.81));
          wet+=alpha*(.011+.037*texture)*float3(.7,.796,.91);
       }
    }
    return mix(wet,float3(.001,.002,.003),blade*.97);
#endif
}
