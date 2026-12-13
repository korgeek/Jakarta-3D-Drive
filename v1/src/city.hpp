#pragma once
#include "traffic.hpp"
struct Zone{int mesh;float center;};
vector<Zone> zones;
int palms[3],shrub,trees[2],lamp,bridge,signs,avenue;
V concrete=rgb(0x727987),iron=rgb(0x293749),brass=rgb(0x987455);
int palm(){
    int id=beginMesh();
    V root=v(ran(-.55,.55),ran(7,11),ran(-.45,.45));
    tube({},root,.232,BRUSH,rgb(0x514342),9,.122);
    tube(root,root+up*.71f,.167,PLANT,rgb(0x52602a));
    for(int i=0;i<24;i++){
        float a=i*2.39996f,L=ran(2.38,4.2),slope=i/23.f;
        V x=v(cosf(a),0,sinf(a)),y=simd::cross(up,x),p=root+up*(slope*.51f);
        V green=mix(rgb(0x153327),rgb(0x627936),rnd());
        auto mid=[&](float u){return p+x*(L*u*(1-.5f*slope))+up*(L*u*(.28f+1.17f*slope-.87f*u));};
        for(int j=0;j<12;j++){
            float u=j/12.f,t=u+.08334f;
            V m=mid(u),n=mid(t);
            quad(m-y*.036f,m+y*.036f,n+y*.03f,n-y*.03f,LEAF,green);
            for(float s:{-1.f,1.f}){
                float w=ran(.34,.54)*sinf(.6f+2.5f*t);
                V end=mid(t+.072f)+(y*s-up*ran(.36,.94))*w;
                quad(m,n,end,end-x*.057f,LEAF,green*ran(.8,1.22),unit(up+y*s*.76f));
            }
        }
    }
    endMesh();return id;
}
int tree(bool bush){
    int id=beginMesh();
    V trunk=rgb(0x332f2b);if(!bush)tube({},v(0,4.6,0),.31,BRUSH,trunk,9,.128);
    for(int i=0;i<(bush?5:20);i++){
        float a=ran(0,2*pi),l=ran(.24,3.67);
        V p=v(cosf(a)*l,ran(6.4,8.6)-l*.44f,sinf(a)*l);
        if(!bush)tube(v(0,ran(2.92,4.3),0),p,.099,BRUSH,trunk,5,.025);
        else p=v(ran(-.6,.6),.59,ran(-1,1));
        V col=mix(rgb(0x0b352d),rgb(0x648539),rnd());
        for(int j=0;j<13;j++){
            float s=bush?ran(.19,.49):ran(.55,1.35);
            V q=p+v(ran(-1,1),ran(-.72,.72),ran(-1,1))*(bush?.41f:1.2f);
            ball(q,v(s,s*.78f,s),LEAF,col*ran(.61,1.23),3,5);
            for(int k=0;k<9;k++){
                float a=k*2.39996f+j,b=(k-4)*.186f;
                V normal=v(cosf(a),b,sinf(a)),A=q+s*unit(normal);
                V tangent=unit(simd::cross(up,normal))*s;
                V tip=A+normal*s*.39f-up*(s*.29f);
                quad(A-.25f*s*normal,A+tangent*.222f,tip,A-tangent*.22f,LEAF,col*1.27f,unit(normal+up));
            }
        }
    }
    endMesh();return id;
}
int streetlight(){
    int id=beginMesh();
    tube({},up*10.7f,.129,STEEL,iron,9,.061);
    for(float s:{-1.f,1.f}){
        V last=up*8.2f;
        for(int i=1;i<=8;i++){
            float u=pi*.5f*i/8; V p=v(s*3.97*(1-cosf(u)),8.2+3.61*sinf(u),0);
            tube(last,p,.065,STEEL,iron,6);last=p;
        }
        box(last,v(1.37,.126,.438),STEEL,iron);
        box(last-up*.085f,v(1.22,.071,.367),GLOW,warm*2.8f);
    }
    endMesh();return id;
}
int bridgeMesh(){
    int id=beginMesh();V cream=rgb(0xcac4b4);
    for(float s:{-1.f,1.f}){
        for(float x:{18.6f,24.8f}){
            box(v(x*s,3.34,0),v(1.27,6.68,4.5),STONE,concrete);
            for(int i=0;i<9;i++)box(v(x*s-.669*s,3.34,i*.482-1.95),v(.081,6.68,.166),STEEL,iron);
        }
        for(int i=0;i<=42;i++){
            float x=(i-21)*1.2f;
            tube(v(x,7.19,s*2.69),v(x,8.61,s*2.77),.042,STEEL,silver,6);
        }
        for(float h:{7.5f,7.86f,8.21f,8.62f})beam(v(-26,h,s*2.75),v(26,h,s*2.75),.061,.068,STEEL,cream);
        box(v(0,6.72,2.61*s),v(54,.34,.22),STEEL,iron);
        box(v(0,6.91,2.76*s),v(54,.076,.08),GLOW,warm);
        box(v(0,6.28,2.53*s),v(54,.06,.12),GLOW,warm*.75f);
        box(v(s*23.72,3.53,6.43),v(4.43,7.06,6.4),SHOPS,silver);
        box(v(23.72*s,7.27,6.43),v(5,.33,7.9),STEEL,iron);
    }
    box(v(0,6.82,0),v(55,.76,5.32),STEEL,concrete);
    for(int i=-25;i<=25;i++){
        float x=i*1.04f,theta=.47f*sinf(i*.22f);
        V center=v(x,9.06+.46*cosf(i*.24),0);
        auto point=[&](int k){
            float a=2*pi*(k+.5f)/8+theta;
            return center+v(0,3.295*cosf(a),3.73*sinf(a));
        };
        for(int k=0;k<8;k++){
            V a=point(k),b=point(k+1);
            beam(a,b,.234,.234,STEEL,brass);
            beam(a-north*.125f,b-north*.125f,.072,.076,GLOW,i%5==0?ice: warm*1.07f);
            beam(a+north*.125f,b+north*.125f,.072,.076,GLOW,warm*.76f);
        }
    }
    for(int j=-1;j<=1;j++)box(v(0,6.36,j*1.64),v(52,.071,.08),GLOW,ice);
    endMesh();return id;
}
int gantry(){
    int id=beginMesh();
    for(float x:{-16.4f,-.36f})tube(v(x,0,0),v(x,8.21,0),.128,STEEL,iron);
    for(float y:{6.23f,7.7f})beam(v(-16.6,y,0),v(0,y,0),.19,.176,STEEL,iron);
    for(int j=0;j<2;j++){
        V p=v(-11.9+7*j,7.07,-.27);
        box(p,v(6.61,2.08,.172),STEEL,silver);
        box(p-north*.098f,v(6.51,1.99,.055),STONE,rgb(0x087565));
        label(p+v(.43,.374,-.14),east*4.95f,.62,4+j*2,one*1.32f);
        label(p+v(.43,-.394,-.14),east*4.95f,.62,5+j*2,one*1.32f);
        V a=p+v(-2.57,.47,-.141),b=a-up*.965f;
        beam(b,a,.047,.103,GLOW,one);
        for(float s:{-1.f,1.f})beam(a,a+v(.31*s,-.32,0),.063,.083,GLOW,one);
    }
    endMesh();return id;
}
void tower(V base,float w,float d,float h,int style,int id){
    float a=ran(-.22,.22);V x=v(cosf(a),0,sinf(a)),z=simd::cross(x,up);
    V glass=mix(rgb(0x224261),rgb(0x76939e),rnd());
    V cladding=mix(rgb(0x364353),rgb(0xb5b6b4),rnd());
    int steps=style==0?4:(style==4?3:1);
    float y=0;
    for(int it=0;it<steps;it++){
        float dh=steps==1?h:(it==0?h*.70f:h*.30f/(steps-1));
        V o=base+up*(y+dh/2);
        if(style==2||style==5){
            int n=style==2?20:8;
            auto pt=[&](int k){float b=k*pi*2/n;return base+x*(w*.5f*cosf(b))+z*(d*.5f*sinf(b))+up*y;};
            for(int j=0;j<n;j++){
                V A=pt(j),B=pt(j+1);
                quad(A,B,B+up*dh,A+up*dh,GLASS,glass,{},simd::length(B-A),dh);
                tube(A,A+up*dh,.2,STEEL,cladding,5);
                tube(A+up*dh,B+up*dh,.146,GLOW,id%2?warm*.7f:ice*.7f,5);
                at(A+up*dh,up,STONE,concrete);at(B+up*dh,up,STONE,concrete);at(base+up*(y+dh),up,STONE,concrete);
            }
        }else{
            box3(o,x*w,up*dh,z*d,GLASS,glass);
            box3(o+up*(dh*.5f),x*(w+.8f),up*1.02f,z*(d+.8f),STEEL,cladding);
            for(float s:{-1.f,1.f}){
                for(float t:{-1.f,1.f}){
                    V c=o+x*(s*w*.5f)+z*(t*d*.5f);
                    box3(c,x*1.12f,up*(dh+1),z*1.11f,STEEL,cladding);
                    if(id%3==0)box3(c+x*s*.585f,x*.11f,up*dh,z*.225f,GLOW,ice*.69f);
                }
                if(style==1||style==4)for(int k=-4;k<=4;k++)
                    box3(o+x*(s*w*.5f)+z*(k*d*.1f),x*.97f,up*dh,z*.432f,STONE,cladding);
            }
            if(style==3)for(int r=1;r<dh/7.6;r++)box3(base+up*(y+r*7.6f),x*(w+.65f),up*.59f,z*(d+.65f),STEEL,cladding);
            if(id%2==0)box3(base+up*(y+dh-.69f),x*(w+.4f),up*.3f,z*(d+.4f),GLOW,id%4?warm*.72f:ice*.87f);
        }
        w*=.85f;d*=.85f;y+=dh;
    }
    V top=base+up*h;
    box3(top+up*1.64f,x*w*.62f,up*3.25f,z*d*.63f,WALL,iron);
    for(int k=0;k<4;k++){
        V p=top+x*ran(-.19,.19)*w+z*ran(-.19,.19)*d;
        float a=ran(4.2,11.7);
        tube(p,p+up*a,.16,STEEL,iron,6);
        if(k==0)ball(p+up*a,one*.46f,GLOW,red,4,6);
    }
    if(style==4){
        V a=top+x*w*.45f,b=top-x*w*.45f+up*32;
        for(float s:{-1.f,1.f}){V y=z*s*d*.27f;quad(a+y,b+y,b+y-up*32,a+y-up*.1f,STEEL,concrete);tube(a+y,b+y,.49,GLOW,ice);}
        tube(b-up*32,b+up*12,.6,STEEL,concrete);
    }
}
void makeCity(){
    hero=car(true);sedan=car(false);suv=car(false,true);coach=bus();rims=wheel();scooter=motorcycle();
    for(auto &p:palms)p=palm();
    for(auto &p:trees)p=tree(false);
    shrub=tree(true);lamp=streetlight();bridge=bridgeMesh();signs=gantry();
    avenue=beginMesh();
    quad(v(-17,0,-1300),v(17,0,-1300),v(17,0,2000),v(-17,0,2000),ROAD,one,up);
    for(float s:{-1.f,1.f}){
        box(v(s*1.04,.12,300),v(.31,.28,2580),CURB,concrete);
        box(v(16.26*s,.12,300),v(.42,.28,2580),CURB,concrete);
        box(v(23.25*s,.101,300),v(13.66,.234,2580),PLAZA,concrete);
        box(v(632*s,-.02,300),v(1205,.034,2580),STONE,black);
    }
    box(v(0,.083,300),v(2,.185,2580),PLANT,rgb(0x334437));
    endMesh();
    for(int n=-12;n<21;n++){
        zones.push_back({beginMesh(),n*76.f});
        for(int s:{-1,1}){
            float z=n*76.f+7*s;
            int seed=(n+17)*7+s;
            float h=ran(46,151);int kind=gen()%6;
            if(n==7&&s==-1){kind=4;h=212;}
            if(n==4&&s==1){kind=0;h=188;}
            tower(v(ran(54,73)*s,0,z),ran(33,43),ran(34,55),h,kind,seed);
            for(int j=0;j<3;j++)tower(v(s*ran(123,177),0,z+j*26-26),ran(25,58),ran(23,45),ran(39,197),gen()%6,seed+j);
            for(int j=0;j<3;j++)tower(v(s*ran(222,385),0,z+j*25-25),ran(26,59),ran(24,52),ran(46,236),gen()%6,seed+j);
            float width=ran(15,22),height=ran(7,13);
            V p=v(s*(29+width/2),0,z);
            box(p+up*height*.5f,v(width,height,65),SHOPS,rgb(0x4a6478));
            box(p+up*height,v(width+1,.88,67),WALL,iron);
            // Parapets, mechanical housings and planting on the low podiums.
            V r=p+up*(height+.52f);
            for(float side:{-1.f,1.f}){
                box(r+north*side*33.25f,v(width+1.1,.56,.34),STEEL,concrete);
                box(r+east*side*width*.5f,v(.27,.49,66.5),STEEL,concrete);
            }
            for(int k=0;k<4;k++){
                V base=r+v(-s*width*.24,.52,k*4.3-13+seed%17);
                box(base,v(3.02,1.22,3.59),STEEL,concrete*.79f);
                tube(base+up*.61f,base+up*.74f,1.16,TRIM,black,16,-1,true);
                for(int j=-3;j<=3;j++)box(base+v(j*.307,.76,0),v(.076,.062,2.17),STEEL,concrete);
            }
            for(float shift:{-25.f,21.f}){
                V a=r+v(-s*(width*.5-2.77),.19,shift);
                box(a,v(2.53,.76,11.1),STONE,concrete);
                box(a+up*.64f,v(2.11,.89,10.42),LEAF,rgb(0x254338));
                box(a-east*s*1.266f,v(.079,.076,11.1),GLOW,warm*.56f);
            }
            box(p+up*5.4f,v(width+5,.53,67),STEEL,iron);
            box(v(26.47*s,5.36,z),v(.16,.095,66),GLOW,seed%2?warm:ice);
            for(int i=-7;i<=7;i++){
                V a=v(28.1*s,2.69,z+i*4.39);
                box(a,v(.81,5.4,.54),STEEL,brass);
                box(a-east*.43f*s,v(.083,4.1,.131),GLOW,warm*.63f);
            }
            label(v(28.96*s,7.06,z-7),north*(-s*15.f),1.875,8+seed%4,one*2.1f);
            if(n%3==0){
                V p=v(23.12*s,.25,z);
                box(p+up*1.71f,v(5.17,3.36,21),TINT,black);
                box(p+up*3.47f,v(5.85,.29,22),STEEL,silver);
                box(p+up*3.24f,v(5.76,.12,21.94),GLOW,ice);
                label(p+v(0,2.41,-10.52),east*4.66f,.582,12,one*2.f);
            }
        }
        endMesh();
    }
    for(float z:{-933.f,1390.f}){
        zones.push_back({beginMesh(),z*.5f});
        for(int k=-3;k<=3;k++)tower(v(k*52,0,z),44,52,73+(k*k*63+121)%137,(k+5)%5,14+k);
        endMesh();
    }
}
void sceneAt(float t,V eye){
    for(auto& m:meshes)m.poses.clear();
    place(avenue);
    for(auto& z:zones)if(fabsf(eye.z-z.center)<1050)place(z.mesh);
    for(int k=-3;k<=4;k++){
        float z=134+k*329;
        if(fabsf(eye.z-z)<790){place(bridge,v(0,0,z));place(signs,v(0,0,z-47));}
    }
    for(int i=-50;i<70;i++){
        float z=i*24;
        if(fabsf(z-eye.z)>724) continue;
        if(fabsf(remainderf(z-134,329))>5)place(lamp,v(0,0,z));
        for(float s:{-1.f,1.f}){
            if(fabsf(remainderf(z+11-134,329))>5)place(lamp,v(16.86*s,0,z+11));
            for(int k=0;k<2;k++){
                float u=z+k*12;
                if(fabsf(remainderf(u+3-134,329))>5)place(palms[(i+50+k)%3],v(17.86*s,.18,u+3),i*.64f+k,one,one*(.91f+.15f*cosf(i)));
                if(fabsf(z-eye.z)<409)place(trees[(i+50+k)%2],v(21*s,.17,u+8),i,one,one*(.9f+.13f*sinf(i+k)));
            }
        }
        if(fabsf(z-eye.z)<260)for(int k=0;k<8;k++)
            place(shrub,v(0,.12,z+k*3),0,one,v(.83,.82,1.26));
    }
    roads(t,eye);
}
