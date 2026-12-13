#include <metal_stdlib>
#include <metal_raytracing>
using namespace metal;
using namespace raytracing;
struct Vertex {float4 p,n,c;};
struct Pose {float4 X,Y,Z,P,paint;};
struct Camera{float4 eye,right,top,look,params,extra;};
struct Globals{Camera cam,prev;};
struct Vary {float4 p [[position]];uint packed [[flat]];float2 uv;};
float3 world(Pose t,float3 p){return t.X.xyz*p.x+t.Y.xyz*p.y+t.Z.xyz*p.z;}
float3 projectPoint(Camera c,float3 v){
    return float3(dot(c.right.xyz,v)/c.right.w,dot(c.top.xyz,v)/c.top.w,dot(c.look.xyz,v));
}
vertex Vary project(uint vid[[vertex_id]],uint iid[[instance_id]],constant Camera& c[[buffer(0)]],device const Vertex* V[[buffer(1)]],device const Pose*T[[buffer(2)]]){
    Pose o=T[iid]; float3 d=world(o,V[vid].p.xyz)+o.P.xyz-c.eye.xyz;
    float3 q=projectPoint(c,d);
    q.xy+=float2(2,-2)*c.params.xy*q.z/c.extra.yz;
    return {float4(q.xy,q.z-.065,q.z),((iid+1)<<20)|(vid/3),float2(vid%3==1?1:0,vid%3==2?1:0)};
}
fragment uint4 recordHit(Vary v[[stage_in]]){return uint4(v.packed,as_type<uint2>(v.uv),0);}
enum {STONE=1,GLASS,ROAD,GLOW,STEEL,PAINT,TINT,RUBBER,LEAF,PLAZA,CURB,WALL,SHOPS,BRUSH,CHROME,PLANT,ASPHALT,TYRE,TRIM,SIGN=30};
constant float3 sun=float3(.0409,.108,.9933);
constant float3 lightTint=float3(1,.52,.26);
constant float3 amb=float3(.23,.34,.51);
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
float3 horizon(float3 dir){
    float a=saturate(.5+.5*dot(dir,sun));
    return mix(float3(.24,.41,.63),float3(1.72,.56,.28),a*a*a);
}
// Thin high clouds and a denser layer at the end of the avenue.
float3 sky(float3 r,bool detail,float time){
    float e=max(0.f,r.y),s=saturate(dot(r,sun));
    float3 c=mix(horizon(r),float3(.045,.145,.33),smoothstep(-.095,.45,e));
    float3 glow=lightTint*(.48*powr(s,9.f)+1.13*powr(s,105.f)+2.1*powr(s,670.f));
    if(detail){
        float2 p=r.xz/(e+.072)*float2(1.44,2.3)+time*.003;
        float a=fbm(p+fbm(p*.32)*1.38);
        float v=smoothstep(.38,.75,a)*smoothstep(.03,.2,e);
        c=mix(c,mix(float3(1.03,.464,.35),float3(.094,.148,.285),smoothstep(.365,.692,a+.6*e-.19*s)),v);
        float streak=fbm(p*float2(1.93,3.6)+7.6);
        float high=smoothstep(.455,.70,streak+.137*a)*smoothstep(.033,.189,e);
        c=mix(c,float3(.75,.362,.32)+.3*s,high*.28);
        glow*=1-.7*v-.13*high;
    }
    return c+glow+float3(32,19,8)*(1.-smoothstep(.016,.018,length(r-sun)));
}
float3 air(float3 c,float3 dir,float dist,float h){
    float fog=1-exp(-dist*(.00168+.00114*exp(-max(h,0.f)*.017)));
    float3 haze=mix(float3(.155,.234,.38),horizon(dir)*.62,powr(saturate(dot(dir,sun)),6.f));
    return mix(c,haze,fog);
}
struct Hit{float3 p,n,col;float2 uv;int m;float vel;};
Hit fetch(device const Vertex*V,device const Pose*T,uint face,uint iid,float2 uv,float3 dir){
    Vertex a=V[3*face],b=V[3*face+1],c=V[3*face+2]; Pose t=T[iid];float w=1.-uv.x-uv.y;
    float3 pos=a.p.xyz*w+b.p.xyz*uv.x+c.p.xyz*uv.y;
    float4 n=a.n*w+b.n*uv.x+c.n*uv.y;float3 normal=normalize(world(t,n.xyz));
    if(dot(normal,dir)>0)normal=-normal;
    int m=int(a.p.w);
    return {world(t,pos)+t.P.xyz,normal,a.c.xyz*(m==PAINT?t.paint.rgb:float3(1)),float2(n.w,a.c.w*w+b.c.w*uv.x+c.c.w*uv.y),m,t.paint.w};
}
float3 windows(Hit h,float3 r,float d,thread float& refl){
    bool shop=h.m==SHOPS;
    float2 p=h.uv/(shop?float2(2.6,4.4):float2(1.83,3.8));
    float2 uv=fract(p);float2 id=floor(p);
    float2 cell=min(uv,1-uv);float seed=floor(h.col.r*113);
    float row=hash(float2(id.y,seed)),group=hash(float2(floor(id.x*.245)+seed,id.y));
    float rand=hash(id+seed);
    float aa=clamp(.00024*d,.006,.23);
    float pane=smoothstep(.018-aa,.024+aa,cell.x)*smoothstep(.066-aa,.074+aa,cell.y);
    float wall=smoothstep(.16-aa,.18+aa,cell.y);
    float open=shop?.88:step(.592,group*.56+rand*.25+row*.34);
    float blind=step(uv.y,.56+rand*.64);
    float3 tint=mix(float3(1,.54,.245),float3(.54,.83,1),smoothstep(.37,.76,hash(float2(seed,id.y*.3))));
    float lamp=smoothstep(.78-aa,.8+aa,uv.y)*(1.-smoothstep(.845-aa,.86+aa,uv.y));
    float interior=smoothstep(.28,.57,uv.y+.12*rand)*(.19+.72*rand)+lamp*1.5;
    float3 lit=open*wall*blind*tint*interior*(shop?1.26:.77);
    float3 glass=h.col*h.col*(.051+.18*row)+lit;
    refl=pane*(.27+.24*rand)*(1-open*.48)*(.51+.49*wall);
    float3 c=mix(float3(.025,.043,.067),glass,pane);
    c+=float3(.038,.047,.065)*(1.-smoothstep(.01,.065+aa,cell.y))*.5;
    return c;
}
float3 road(Hit h,float d,float3 r,thread float& refl,thread float3& N){
    float2 p=h.p.xz,uv=p*float2(6.,19.);
    float x=abs(p.x),lane=(x-1.3)/3.7;
    float aa=min(.12,.00054*d);
    float grit=noise(uv)*.51+noise(uv*3.61)*.31+noise(p*.71)*.18;
    float patch=noise(p*float2(.95,1.76))*.55+noise(p*.28)*.27+grit*.18;
    float water=smoothstep(.433,.662,patch);
    float track=abs(abs(fract(lane)-.5)*3.7-.795);
    float dash=step(.578,fract(p.y/9));
    float stripe=(1-smoothstep(.055-aa,.078+aa,abs(fract(lane+.5)-.5)*3.7))*((x<5.08||x>15.2)?1.:dash);
    float seam=1-smoothstep(.012,.052+aa,abs(fract((p.y+.032*noise(p*6.))*.027)-.5)/.027);
    float3 col=mix(float3(.031,.040,.056),float3(.085,.028,.033),1.-step(4.98,x));
    col*=.38+grit*1.24+.32*noise(p*1.62);
    col*=1.-.34*exp(-track*track*12)-.51*seam;
    col=mix(col,float3(.494,.541,.62),stripe*(.39+.69*grit));
    float2 ld=float2(min(abs(x-3.98),abs(x-12.9)),fract((p.y-(x>8?11:0))/24+.5)*24-12);
    float pool=exp(-dot(ld,ld)*.027);
    col*=amb*.61+lightTint*pool*.71;
    float chip=noise(p*float2(56,64));
    col*=mix(.72+chip*.51,1.,smoothstep(5.,38.,d));
    col+=float3(.2,.18,.163)*step(.986,fract(p.y*.11111))*(1.-smoothstep(.04,.087+aa,abs(x-4.95)));

    float dz=p.y-h.vel;
    float2 a=float2(abs(abs(p.x+6.85)-.67),dz);
    float br=exp(-a.x*a.x*6.4-abs(dz+2.45)*1.61);
    col+=float3(.68,.009,.001)*br+float3(.11,.18,.24)*exp(-a.x*a.x*.52-abs(dz-4.3)*.46)*step(2.2,dz);
    float cover=(1-smoothstep(.85,1.38,abs(p.x+6.85)))*(1-smoothstep(2.05,2.87,abs(dz)));
    float rough=mix(.024,.0037,water)*(1-smoothstep(19.,116.,d));
    N=normalize(float3((noise(uv*1.6)-.5)*rough,1,(grit-.5)*rough*2.25));
    float fres=powr(saturate(1-abs(dot(r,N))),4.0);
    refl=(.056+.31*water+.51*fres)*(1-.73*stripe)*(1-.87*cover);
    return col*(1-.91*cover);
}
float3 baseColor(Hit h,float3 r,float d,float shadow,thread float &refl,thread float3& N,texture2d<float> atlas){
    int m=h.m;float3 col=h.col;
    N=h.n;refl=0;
    float3 P=h.p;float ndv=saturate(-dot(N,r));float rim=powr(1.-ndv,4.f);
    float3 sunlit=lightTint*shadow*max(0.f,dot(N,sun))*1.29;
    float3 diffuse=amb*(.32+.42*(1+N.y))+sunlit;
    if(m==GLOW)return col;
    if(m>=SIGN){
        float2 uv=float2(h.uv.x,(m-SIGN+1-h.uv.y)/16.);
        float text=atlas.sample(linearSampler,uv,level(max(0.f,log2(d*.26)))).r;
        float3 bg=m>=SIGN+4&&m<=SIGN+7?float3(.005,.133,.081):float3(.004,.01,.019);
        return mix(bg,h.col,text);
    }
    if(m==ROAD)return road(h,d,r,refl,N);
    if(m==GLASS||m==SHOPS){
        if(abs(N.y)<.5)return windows(h,r,d,refl);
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
    if(m==CURB)col=mix(float3(.084),float3(.71),step(.5,fract(P.z*.48)));
    if(m==PAINT){
        float spec=powr(saturate(dot(reflect(r,N),sun)),145.f);
        refl=.153+.58*rim;
        float light=exp(-pow(abs(fract(P.z/24.+.5)-.5)*3.4,2.f));
        float lift=mix(.44,1.,smoothstep(.09,.85,P.y));
        float coat=.975+.05*noise(P.xy*289.+P.z);
        return col*col*(diffuse*.78+float3(.168,.133,.108)+lightTint*(.52+.39*N.y)*light)*(1.-.42*rim)*lift*coat+lightTint*spec*4.;
    }
    if(m==TINT&&h.col.r>.20){refl=.112+.21*rim;return float3(.009,.025,.049);}
    if(m==TINT){refl=.39+.55*rim;return float3(.005,.015,.028);}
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
    instance_acceleration_structure scene[[buffer(3)]],uint2 pos[[thread_position_in_grid]]){
    Camera c=g.cam;
    float2 uv=(float2(pos)+.5-c.params.xy)/c.extra.yz;
    float2 q=(uv*2.-1.)*float2(c.right.w,-c.top.w);
    float3 r=normalize(c.look.xyz+c.right.xyz*q.x+c.top.xyz*q.y);
    float t=c.eye.w;int quality=int(c.extra.x);
    uint4 raw=visibility.read(pos);
    float3 out;
    float3 prev=c.eye.xyz+r*1700;
    if(raw.x==0)out=sky(r,true,t);
    else{
        uint iid=(raw.x>>20)-1;
        Hit h=fetch(V,T,raw.x&0xfffff,iid,as_type<float2>(raw.yz),r);
        float d=length(h.p-c.eye.xyz);
        prev=h.p-float3(0,0,h.vel/30.);
        if(h.m==ROAD)h.vel=t*14.;
        float shadow=quality>0?1.:.38;
        intersector<triangle_data,instancing> tracer;
        tracer.assume_geometry_type(geometry_type::triangle);
        tracer.force_opacity(forced_opacity::opaque);
        float phase=(c.params.z+.5)/c.params.w;
        float angle=6.2831853*fract(phase*7.+hash(floor(float2(pos)*.5))*.237);
        float2 disk=float2(cos(angle),sin(angle))*sqrt(phase);
        if(quality>0&&h.m!=GLOW&&h.m!=GLASS&&h.m!=ROAD&&dot(h.n,sun)>0&&d<325){
            tracer.accept_any_intersection(true);
            float3 toSun=quality>2?normalize(sun+float3(disk*.018,0)):sun;
            auto oc=tracer.intersect(ray(h.p+h.n*.014,toSun,.004,380.),scene);
            if(oc.type!=intersection_type::none)shadow=.042;
            tracer.accept_any_intersection(false);
        }
        float3 N;float refl;
        float3 direct=baseColor(h,r,d,shadow,refl,N,atlas);
        if(quality>=3&&d<84&&h.m!=GLOW&&h.m<SIGN&&h.m!=TINT&&h.m!=GLASS){
            float3 a=normalize(cross(N,abs(N.y)<.95?float3(0,1,0):float3(1,0,0)));
            float3 aoDir=normalize(N*sqrt(1.-phase)+a*disk.x+cross(N,a)*disk.y);
            auto ao=tracer.intersect(ray(h.p+h.n*.012,aoDir,.006,3.1),scene);
            if(ao.type!=intersection_type::none){
                float obscurity=.59*(1.-smoothstep(.05,3.1,ao.distance))*(1.-smoothstep(60.,84.,d));
                direct*=1.-obscurity;refl*=1.-obscurity*.42;
            }
            if(h.m==ROAD)N=normalize(N+float3(disk.x,0.,disk.y)*.0046);
        }
        if(refl>.025){
            float3 dir=reflect(r,N);
            float3 indirect=sky(dir,false,t);
            bool trace=(h.m==ROAD||h.m==PAINT||h.m==TINT||h.m==CHROME||quality>=2);
            if(quality>0&&trace&&d<540.){
                auto hit=tracer.intersect(ray(h.p+h.n*.012,dir,.005,720.),scene);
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
                            auto twice=tracer.intersect(ray(h2.p+N2*.019,bounce,.007,158.),scene);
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
        if(h.m==ROAD&&quality>0&&d<94){
            tracer.accept_any_intersection(true);
            auto occ=tracer.intersect(ray(h.p+float3(0,.01,0),float3(0,1,0),.02,7.),scene);
            if(occ.type!=intersection_type::none)direct*=mix(.22,.81,saturate(occ.distance/5.));
        }
        out=air(direct,r,d,h.p.y);
    }
    if(c.extra.w==2.)motion.write(float4(screen(g.prev,prev)-uv,0,0),pos);
    float3 old=c.params.z>.1?light.read(pos).rgb:float3(0);
    light.write(float4(old+clamp(out,0.f,45.f)/c.params.w,1),pos);
}
float3 film(float3 v){
    v=max(float3(0),v);
    return saturate((v*(2.51*v+.03))/(v*(2.43*v+.59)+.14));
}
kernel void grade(texture2d<float> image[[texture(0)]],texture2d<float,access::write> out[[texture(1)]],uint2 p[[thread_position_in_grid]]){
    float2 dim=float2(image.get_width(),image.get_height());
    float2 uv=(float2(p)+.5)/dim;
    float3 col=image.read(p).rgb;
    float3 bloom=0;float base=log2(dim.x/1920.);
    for(int i=0;i<5;i++){
        float l=float(i)+2.35+base;float2 delta=exp2(l)*.44/dim;
        float3 c=image.sample(linearSampler,uv+delta,level(l)).rgb+image.sample(linearSampler,uv-delta,level(l)).rgb;
        delta.x=-delta.x;
        c+=image.sample(linearSampler,uv+delta,level(l)).rgb+image.sample(linearSampler,uv-delta,level(l)).rgb;
        bloom+=max(float3(0),c*.25-.115)*.074;
    }
    float vignette=1.-.83*dot(uv-.5,uv-.5);
    col=film((col+bloom)*vignette*.715);
    col=mix(float3(dot(col,float3(.21,.72,.07))),col,1.04);
    col=powr(max(float3(0),col),float3(.46))+float3(.014,.023,.032);
    out.write(float4(col,1),p);
}
float caption(texture2d<float> atlas,float2 uv,float2 center,float w,float row){
    float2 a=(uv-center)/float2(w,w*16./72.)+.5;
    if(any(abs(a-.5)>.499))return 0.;
    return atlas.sample(linearSampler,float2(a.x,(row+a.y)/16.),level(0)).r;
}
kernel void finish(texture2d<float,access::read> image[[texture(0)]],texture2d<float> atlas[[texture(1)]],constant Camera& c[[buffer(0)]],device uchar4* result[[buffer(1)]],uint2 p[[thread_position_in_grid]]){
    float2 uv=(float2(p)+.5)/float2(image.get_width(),image.get_height());
    float t=c.eye.w;
    float3 col=image.read(p).rgb;
    if(t<5.2){
        float u=smoothstep(.44,1.55,t)*(1.-smoothstep(3.88,5.16,t));
        col*=1.-.34*u;
        float title=caption(atlas,uv,float2(.5,.469),.491+.005*t,13.);
        float sub=caption(atlas,uv,float2(.5,.585),.19,14.);
        col=mix(col,float3(1,.98,.93),u*max(title,sub));
    }
    float grain=(hash(float2(p)+floor(t*30)*float2(2,7))-.5)*.014;
    col=(col+grain)*(1.-smoothstep(28.88,30.,t));
    uint idx=p.y*image.get_width()+p.x;
    if(c.extra.w==3.)((device ushort4*)result)[idx]=ushort4(ushort3(saturate(col)*65535.+.5),65535);
    else result[idx]=uchar4(uchar3(saturate(col)*255.+.5),255);
}
