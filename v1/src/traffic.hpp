#pragma once
#include "geometry.hpp"
// Longitudinal sections of the fastback. Front faces +Z.
int car(bool hero,bool suv=false){
    int id=beginMesh();
    float H=suv?.31:0;
    struct Section {float z,w,belt,roof,top;};
    Section curve[]={
        {-2.32,.77,.78,.82,.66},{-2.25,.91,.84,.874,.70},{-2.06,.975,.89,.918f+H*.45f,.74},
        {-1.79,.99,.918,.945f+H,.75},{-1.6,.99,.936,1.00f+H,.76},{-1.18,.963,.928,1.206f+H,.72},
        {-.82,.948,.916,1.34f+H,.70},{-.50,.942,.90,1.392f+H,.686},{-.12,.94,.885,1.39f+H,.68},
        {.24,.942,.866,1.346f+H,.67},{.74,.955,.852,1.02f+H*.53f,.75},{1.05,.976,.835,.87f+H*.3f,.795},
        {1.38,.98,.811,.833f+H*.24f,.79},{1.70,.962,.786,.788f+H*.15f,.775},{2.02,.914,.714,.71,.73},
        {2.24,.79,.635,.631,.65},{2.28,.67,.56,.589,.54}};
    if(suv){
        curve[0].roof=1.03;curve[1].roof=1.27;curve[2].roof=1.52;curve[3].roof=1.64;
        curve[4].roof=1.68;curve[5].roof=1.70;
        for(int j=0;j<8;j++){curve[j].belt+=.102f;curve[j].top=.74f;}
    }
    constexpr int N=sizeof(curve)/sizeof(*curve);
    V carbon=rgb(0x151b22),lamp=rgb(0x300818);
    for(float s:{-1.f,1.f}){
        V pts[N][9],norms[N][9];
        for(int i=0;i<N;i++){
            auto [z,w,b,r,k]=curve[i];
            auto point=[&](float x,float y){return v(s*x,y,z);};
            pts[i][0]=point(w*.91f,.152);pts[i][1]=point(w*.973f,.24);
            pts[i][2]=point(w*.998f,b*.689f);pts[i][3]=point(w,b-.078);
            pts[i][4]=point(w*.966f,b-.005f); pts[i][5]=point(min(w*.898f,k+.11f),b+.012);
            pts[i][6]=point(k,r-.04);pts[i][7]=point(k*.91f,r-.016);pts[i][8]=point(0,r+.008);
        }
        for(int i=0;i<N;i++)for(int j=0;j<9;j++){
            V L=pts[min(i+1,N-1)][j]-pts[max(i-1,0)][j];
            V W=j==8?v(-s,0,0):pts[i][j+1]-pts[i][max(0,j-1)];
            norms[i][j]=unit(simd::cross(W,L))*s;
        }
        for(int i=0;i<N-1;i++)for(int j=0;j<8;j++){
            bool glass=(j==5&&i>=4&&i<=10)||(j>=7&&((i>=4&&i<=6)||(i>=9&&i<=10)));
            if(suv&&j>=7&&i<7)glass=(i<3);
            int m=glass?TINT:(j==0?TRIM:PAINT);
            V a=pts[i][j],b=pts[i+1][j],c=pts[i+1][j+1],d=pts[i][j+1];
            auto n=[&](int x,int y){if(glass&&j==7)return unit(v(s*(y==7?.095:0),1.,i<8?-.54:.677));
                if(glass&&j==5)return unit(v(s,.41,.048*(x-7)));
                return norms[x][y];};
            // Cut a curved wheel opening into each side panel.
            int sub=j<4?(hero?16:3):1;
            for(int l=0;l<sub;l++){
                auto edge=[&](V A,V B,float t){
                    V p=mix(A,B,t);
                    float dz=fabsf(p.z)-1.428f;
                    if(j<4&&fabsf(dz)<.406f)p.y=max(p.y,.354f+sqrtf(.406f*.406f-dz*dz));
                    return p;
                };
                float u=float(l)/sub,t=float(l+1)/sub;
                patch(edge(a,b,u),edge(a,b,t),edge(d,c,t),edge(d,c,u),
                    mix(n(i,j),n(i+1,j),u),mix(n(i,j),n(i+1,j),t),mix(n(i,j+1),n(i+1,j+1),t),mix(n(i,j+1),n(i+1,j+1),u),m,glass?black:one);
            }
            if(j==5&&glass){
                beam(a+east*.004f*s,b+east*.004f*s,.018,.018,CHROME,silver);
                beam(c,d,.035,.033,TRIM,carbon);
                if(i==7||i==10||i==4)beam(a,d,.067,.04,TRIM,carbon);
            }
        }
        for(int i:{0,N-1}){
            for(int j=0;j<8;j++){
                V a=pts[i][j],b=pts[i][j+1];V n=unit(v(.12*s,(j-3)*.051,i?1:-1));
                V na=unit(v(0,n.y,n.z));
                patch(a,b,b*v(0,1,1),a*v(0,1,1),n,n,na,na,PAINT,one);
            }
        }
        for(float z:{-1.428f,1.428f}){
            V center=v(s*.86,.352,z);
            V prev={};
            tube(center-east*.16f*s,center+east*.08f*s,.416,TRIM,black,28,-1,true);
            for(int k=0;k<=26;k++){
                float angle=pi*k/26;
                V p=center+v(s*.113,.402*sinf(angle),.402*cosf(angle));
                if(k)beam(prev,p,.042,.038,TRIM,carbon);
                prev=p;
            }
            tube(center-east*s*.16f,center+east*s*.103f,.351,TYRE,rgb(0x17191e),hero?44:14,-1,true);
            tube(center+east*s*.103f,center+east*s*.115f,.258,CHROME,silver,hero?38:14,-1,true);
            tube(center+east*s*.115f,center+east*s*.118f,.237,TRIM,carbon,hero?38:14,-1,true);
            if(hero){
                tube(center+east*s*.118f,center+east*s*.12f,.192,STEEL,rgb(0x555253),32,-1,true);
                box(center+v(.123*s,.019,-.159),v(.012,.186,.057),STONE,rgb(0xbb2316));
            }
            if(!hero)for(int j=0;j<5;j++){float a=j*pi*.4f;beam(center+east*.12f*s,center+v(.12f*s,.23f*sinf(a),.23f*cosf(a)),.05,.04,STEEL,silver);}
        }
        if(hero){
            // Continuous door shut lines, side blades and a recessed sill.
            for(int j:{6,10})for(int k=1;k<5;k++){
                V a=pts[j][k]+east*s*.003f,b=pts[j][k+1]+east*s*.003f;
                beam(a,b,.008,.008,TRIM,black);
            }
            for(int j=6;j<10;j++)beam(pts[j][1]+east*s*.003f,pts[j+1][1]+east*s*.003f,.008,.008,TRIM,black);
            beam(v(.932*s,.244,-.968),v(.945*s,.245,.968),.016,.011,CHROME,silver);
            beam(v(.956*s,.265,.86),v(.967*s,.635,.96),.048,.022,TRIM,black);
            beam(v(.962*s,.288,.81),v(.968*s,.614,.898),.012,.012,CHROME,silver);
            for(int j=0;j<5;j++){
                float z=2.026+j*.047;
                beam(v(.981*s-.038*s*j,.652-.013*j,z),v(.974*s-.038*s*j,.695-.013*j,z),.009,.012,GLOW,ice*.73f);
            }
            for(int j=0;j<4;j++)
                box(v(.726*s,.201+j*.036,2.293),v(.224,.012,.013),STEEL,rgb(0x3b4851));
            beam(v(.03*s,.17,2.314),v(.803*s,.17,2.308),.048,.04,TRIM,carbon);
            beam(v(.803*s,.17,2.308),v(.911*s,.173,2.06),.055,.04,TRIM,carbon);
            for(int j=0;j<11;j++)box(v((.57+.024*j)*s,.658,-2.347),v(.009,.025,.012),GLOW,red*.34f);
            box(v(.686*s,.329,-2.343),v(.173,.026,.017),TRIM,lamp);
            box(v(.686*s,.329,-2.355),v(.143,.011,.012),GLOW,red*.45f);
            beam(v(.24*s,.32,-2.333),v(.759*s,.29,-2.326),.011,.015,TRIM,carbon);
        }
        beam(v(.933*s,.155,-1),v(.93*s,.155,1),.09,.067,TRIM,carbon);
        beam(v(.94*s,.732,-.64),v(.957*s,.732,-.412),.026,.025,CHROME,silver);
        beam(v(.86*s,.902,.74),v(1.02*s,.96,.685),.062,.055,TRIM,carbon);
        ball(v(1.069*s,.985,.664),v(.154,.073,.096),PAINT,one,4,8);
        ball(v(1.072*s,.978,.603),v(.126,.053,.038),TINT,black,4,8);
        beam(v(.69*s,.598,2.275),v(.925*s,.681,1.99),.126,.105,TRIM,carbon);
        beam(v(.43*s,.582,2.306),v(.716*s,.598,2.289),.046,.036,GLOW,ice*1.65f);
        beam(v(.723*s,.627,2.329),v(.977*s,.704,2.021),.016,.014,GLOW,ice*1.04f);
        beam(v(.736*s,.594,2.267),v(.76*s,.425,2.261),.035,.03,GLOW,ice*1.24f);
        beam(v(.835*s,.693,-2.333),v(.955*s,.732,-2.11),.055,.048,GLOW,red);
        box(v(.686*s,.616,-2.345),v(.289,.026,.024),GLOW,red);
        box(v(.726*s,.257,2.262),v(.257,.173,.045),TRIM,carbon);
        tube(v(.666*s,.227,-2.368),v(.666*s,.227,-2.263),.073,CHROME,silver,12);
        tube(v(.666*s,.227,-2.371),v(.666*s,.227,-2.366),.057,TRIM,black,12,-1,true);
    }
    box(v(0,.34,0),v(1.55,.36,4.47),TRIM,black);
    box(v(0,.67,-2.32),v(1.69,.164,.044),TRIM,lamp);
    if(hero){
        box(v(0,.704,-2.346),v(1.68,.023,.018),GLOW,red*.82f);
        label(v(0,.632,-2.347),east*.393f,.049,15,one*.98f);
        for(int i=-5;i<=5;i++)box(v(i*.093,.196,-2.33),v(.022,.116,.08),TRIM,carbon);
        box(v(0,.442,-2.33),v(.61,.178,.022),TRIM,black);
        box(v(0,.532,-2.349),v(.473,.009,.01),GLOW,ice*.087f);
        for(float sx:{-1.f,1.f})box(v(.249*sx,.43,-2.351),v(.009,.009,.008),STEEL,silver);
    }else for(float sx:{-1.f,1.f}){
        box(v(.607*sx,.704,-2.346),v(.46,.042,.018),GLOW,red*.86f);
        if(suv)box(v(.789*sx,.783,-2.342),v(.035,.16,.014),GLOW,red*.77f);
    }
    box(v(0,.205,-2.29),v(1.536,.127,.081),TRIM,black);
    box(v(0,.822,-2.251),v(1.66,.037,.19),TRIM,black);
    box(v(0,.32,2.282),v(1.145,.281,.021),TRIM,black);
    for(int i=0;i<5;i++)box(v(0,.207+i*.048,2.301),v(1.117,.012,.017),STEEL,rgb(0x353940));
    for(float s:{-1.f,1.f}){
        box(v(0,.43,s*2.329),v(.513,.144,.026),TRIM,rgb(0x07090e));
        label(v(0,.43,s*2.344),east*(-s*.542f),.088,hero?0:1,one);
    }
    endMesh();return id;
}
int wheel(){
    int id=beginMesh();
    for(int i=0;i<7;i++){
        float a=i*pi*2.f/7;
        V t=v(0,sinf(a),cosf(a)),b=simd::cross(t,east);
        beam(t*.04f,t*.241f+.035f*b,.033,.022,CHROME,silver);
        beam(t*.06f,t*.236f-.016f*b,.017,.016,STEEL,silver*.66f);
    }
    for(float s:{-1.f,1.f})for(int j=0;j<6;j++){
        float a=j*pi/3;
        V p=v(.025*s,.041*cosf(a),.041*sinf(a));
        tube(p,p+east*s*.004f,.008,TRIM,black,6,-1,true);
    }
    tube(-east*.021f,east*.022f,.061,CHROME,silver,16,-1,true);endMesh();return id;
}
int bus(){
    int id=beginMesh();V white=rgb(0xccdeea),blue=rgb(0x1389ce);
    box(v(0,1.75,0),v(2.46,2.98,11.7),STONE,white);
    box(v(0,2.15,0),v(2.49,1.59,11.75),TINT,rgb(0x455764));
    box(v(0,.65,0),v(2.49,.73,11.76),STONE,blue);
    for(int j=-3;j<=3;j++){
        V p=v(0,3.494,j*.94);
        tube(p,p+up*.038f,.398,TRIM,black,16,-1,true);
        for(int k=-4;k<=4;k++)box(p+v(k*.08,.04,0),v(.017,.025,.73),STEEL,silver);
    }
    for(int j=0;j<7;j++)box(v(0,.495+.069*j,-5.909),v(1.42,.038,.044),TRIM,black);
    box(v(0,3.36,0),v(2.1,.26,7.2),STEEL,silver);
    for(float s:{-1.f,1.f}){
        for(float end:{-1.f,1.f})box(v(1.24*s,2.166,5.78*end),v(.104,1.67,.167),STEEL,rgb(0x304158));
        box(v(1.258*s,2.757,0),v(.027,.033,11.32),GLOW,ice*.13f);
        for(int j:{-2,2}){
            V p=v(s*1.263,1.533,j*1.215);
            box(p,v(.023,2.413,1.144),TRIM,black);
            for(float b:{-.28f,.28f})box(p+v(s*.018,.182,b),v(.022,1.991,.484),TINT,black);
        }
        box(v(s*1.265,.497,0),v(.026,.116,11.6),STONE,rgb(0x0b388e));
        for(int i=-4;i<=4;i++)box(v(1.25*s,2.17,i*1.215),v(.039,1.6,.082),TRIM,black);
        for(float z:{-3.9f,3.9f}){
            tube(v(1.07*s,.485,z),v(1.28*s,.485,z),.48,TYRE,black,16,-1,true);
            tube(v(1.28*s,.485,z),v(1.293*s,.485,z),.274,STEEL,silver,20,-1,true);
            for(int k=0;k<8;k++){
                V p=v(s*1.298,.485+.182*sin(k*pi*.25),z+.182*cos(k*pi*.25));
                tube(p,p+east*s*.01f,.047,TRIM,black,7,-1,true);
            }
        }
        box(v(.94*s,.84,-5.91),v(.186,.393,.034),GLOW,red);
        box(v(.94*s,.84,5.91),v(.379,.157,.034),GLOW,ice*1.24f);
        box(v(1.253*s,1.26,0),v(.02,.051,11.2),GLOW,ice*.34f);
        label(v(s*1.259,1.112,0),north*s*3.37f,.42,2,one);
        box(v(0,2.737,s*5.894),v(2.154,.356,.036),TRIM,black);
        label(v(0,2.73,s*5.926),east*(-s*1.977f),.246,3,warm);
    }
    endMesh();return id;
}
int motorcycle(){
    int id=beginMesh();
    V jeans=rgb(0x232e46),jacket=rgb(0x188454);
    for(float side:{-1.f,1.f}){
        V wheel=v(0,.278,.684*side);
        tube(wheel-east*.073f,wheel+east*.073f,.277,TYRE,black,16,-1,true);
        tube(wheel-east*.08f,wheel+east*.08f,.184,STEEL,rgb(0x596169),12,-1,true);
        for(float x:{-.09f,.09f})tube(wheel+east*x,v(x,.61,.344*side),.039,STEEL,silver,6);
    }
    ball(v(0,.595,-.266),v(.247,.199,.612),PAINT,one,5,10);
    ball(v(0,.764,-.223),v(.266,.086,.533),TRIM,black,5,8);
    ball(v(0,.633,.494),v(.233,.39,.146),PAINT,one,6,8);
    box(v(0,.295,.11),v(.455,.109,.828),TRIM,black);
    box(v(0,.706,-.82),v(.28,.072,.082),GLOW,red);
    ball(v(0,.878,.649),v(.171,.087,.055),GLOW,ice,4,7);
    beam(v(-.382,1.012,.424),v(.382,1.012,.424),.05,.052,STEEL,black);
    for(float s:{-1.f,1.f}){
        V hip=v(.136*s,.84,-.14),knee=v(.215*s,.633,.226),foot=v(.188*s,.37,.088);
        tube(hip,knee,.119,STONE,jeans,8,.09);tube(knee,foot,.089,STONE,jeans,8,.063);
        ball(foot,v(.078,.069,.152),TRIM,black,4,7);
        V shoulder=v(.188*s,1.311,-.021),elbow=v(.28*s,1.066,.12),hand=v(.313*s,1.021,.44);
        tube(shoulder,elbow,.091,STONE,jacket,7,.074);tube(elbow,hand,.072,STONE,jacket,7,.056);
        ball(hand,one*.063f,TRIM,black,4,7);
        tube(hand,hand+v(.109*s,.146,.043),.013,STEEL,silver,5);
        ball(hand+v(.109*s,.146,.043),v(.073,.046,.044),TRIM,black,4,7);
    }
    tube(v(0,.79,-.153),v(0,1.39,-.021),.199,STONE,jacket,10,.251,true);
    ball(v(0,1.148,-.31),v(.185,.262,.094),TRIM,black);
    box(v(0,1.164,-.397),v(.267,.036,.017),STEEL,silver);
    ball(v(0,1.564,.043),v(.176,.205,.213),PAINT,one,7,10);
    ball(v(0,1.579,.168),v(.169,.113,.112),TINT,black,5,10);
    endMesh();return id;
}
int hero,sedan,suv,coach,rims,scooter;
void roads(float t,V eye){
    V h=v(-lane,0,heroZ(t));
    place(hero,h,0,rgb(0xf98320));
    for(float s:{-1.f,1.f})for(float z:{-1.428f,1.428f})place(rims,h+v(s*.992,.352,z),0,one,one,t*speed/.352f);
    for(int side:{-1,1})for(int i=-17;i<31;i++){
        float z=i*45.f+(side==1?24:12)+side*11.8f*t;
        if(fabsf(z-eye.z)>482)continue;
        float x=i%3==0?12.4f:8.7f;
        if(side==1&&i==1)x=12.4f;
        place(scooter,v(-side*x,0,z),side==1?0:pi,rgb(i%2?0x147460:0x232c3c));
    }
    int palette[]={0x909eab,0xebedf1,0x192833,0xaeb9bd,0xba2632,0x187eb1,0x42556e,0xdedbd6,0x303039};
    for(int d:{-1,1})for(int l=0;l<4;l++){
        float x=-d*(3.15f+l*3.7f);
        float vel=d>0?(l==0?12:l==1?14:l==2?12.7:10.1):(10.3f+1.6f*l);
        float spacing=l==0?86:(d>0?32:24);
        for(int i=-36;i<=66;i++){
            unsigned hash=unsigned(i*631+l*767+d*983)*2654435761u;hash^=hash>>16;
            float z=spacing*i+d*vel*t+((hash%141)*.064f)+l*3;
            if(d==1){
                if(l==1&&i==0) continue;
                if(l==2)z=spacing*i+vel*t+5;
                if(l==0)z+=30;
            }
            if(fabsf(z-eye.z)>930) continue;
            place(l==0?coach:(hash%3==0?suv:sedan),v(x,0,z),d>0?0:pi,rgb(palette[(hash/5)%9]));
        }
    }
}
