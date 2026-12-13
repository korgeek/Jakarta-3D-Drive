// Original stereo score and environmental sound. Output interleaved 48 kHz float.
#include <vector>
#include <cmath>
#include <cstdio>
#include <algorithm>
#include <random>
using std::min;using std::max;using std::exp;using std::sin;
constexpr int sr=48000,N=sr*30;
constexpr double tau=6.283185307179586;
using Track=std::vector<double>;
struct Stereo{ Track L=Track(N),R=Track(N);
    void add(int i,double v,double pan){
        L[i]+=v*sqrt(.5-.5*pan);R[i]+=v*sqrt(.5+.5*pan);
    }
};
Stereo music,drums,space,street;
std::mt19937 randomNumber(63091);
double randomBipolar(){return randomNumber()/2147483648.-1.;}
double hz(double note){return 440*exp2((note-69)/12.);}
double ramp(double u){u=std::clamp(u,0.,1.);return u*u*(3-2*u);}
double gate(double t,double a,double b,double attack,double release){return ramp((t-a)/attack)*ramp((b-t)/release);}
template<class Sound> void instrument(double start,double duration,Sound play){
    for(int i=max(0,int(sr*start));i<min(N,int(sr*(start+duration)));i++)play(i,double(i)/sr-start);
}
void key(double time,int note,double level,double pan,bool bell=false){
    double w=tau*hz(note);
    instrument(time,4.6,[&](int i,double t){
        double p=w*t;
        double mod=(bell?.81:.48)*exp(-t*6)*sin(p*(bell?2.025:1.001));
        double tone=sin(p+mod)+.41*sin(p*1.0018+.23)+.23*sin(p*2.002)*exp(-t*2.2);
        tone+=bell?.29*sin(3.992*p)*exp(-2.4*t)+.19*sin(5.41*p)*exp(-3.4*t):.056*sin(p*3.978)*exp(-t*5);
        double sample=level*tone*ramp(t/(bell?.003:.011))*exp(-t*(bell?2.25:1.54))*ramp(4.6-t);
        music.add(i,sample,pan);space.add(i,sample*.73,pan);
        if(i+18000<N)music.add(i+18000,sample*.226,-pan*.92);
        if(i+36000<N)music.add(i+36000,sample*.104,pan*.81);
    });
}
void stringBed(double start,double duration,int note,double volume,double pan){
    for(int k=-1;k<=1;k++){
        double phase=randomBipolar()*3,rate=.19+.063*randomBipolar(),w=tau*hz(note+k*.068);
        instrument(start,duration,[&](int i,double t){
            double swell=gate(t,0,duration,.86,1.14);
            double p=w*t+phase+.28*sin(t*tau*rate+phase);
            double amp=volume*swell*(.67+.23*sin(t*2.54+phase));
            double a=amp*(sin(p)+.294*sin(2*p+.17)+.171*sin(3*p)+.062*sin(4*p)+.046*sin(5*p));
            music.add(i,a,pan+k*.51);space.add(i,a*.47,pan+k*.51);
        });
    }
}
void bass(double t0,int n,double dur,double amp){
    double w=hz(n)*tau;
    instrument(t0,dur,[&](int i,double t){
        double p=w*t+.093*(1-exp(-32*t));
        double a=amp*gate(t,0,dur,.024,.085)*(.64+.36*exp(-2.3*t));
        double b=sin(p)+.35*sin(p*2+.19)+.165*sin(p*3+.087)*exp(-3*t);
        music.add(i,a*b,0);
    });
}
void kick(double time,double strength){
    instrument(time,.75,[&](int i,double t){
        double p=tau*(48*t+1.18*(1-exp(-58*t))+.61*(1-exp(-14*t)));
        double thump=sin(p)+.27*sin(2*p)*exp(-19*t)+randomBipolar()*.086*exp(-180*t);
        drums.add(i,strength*thump*exp(-8.8*t)*ramp(t/.001)*ramp((.75-t)*8),0);
    });
}
void percussion(double time,double vol,bool rim,double pan){
    double low=0,high=0;
    instrument(time,rim?.39:.134,[&](int i,double t){
        double white=randomBipolar();
        low+=.387*(white-low);high+=.846*(white-high);
        double x;
        if(rim){
            double snap=exp(-t*31)+(t>.009?.48*exp(-(t-.009)*33):0)+(t>.021?.66*exp(-(t-.021)*24):0);
            x=(high-low*.55)*snap*.48+.34*sin(1313*t+1.11*sin(2458*t))*exp(-t*25);
        }else x=(white-low)*exp(-t*53)*.84;
        drums.add(i,x*vol,pan);space.add(i,x*vol*.31,pan);
    });
}
void arrange(){
    // Two-second bars. The second theme opens up when the camera rises.
    int chords[][6]={{31,50,54,57,59,66},{35,47,54,57,62,66},{33,52,57,59,61,64},
                     {31,50,54,57,59,66},{38,50,54,57,61,64},{35,47,54,57,62,66},
                     {33,52,57,59,61,64},{31,50,54,57,59,66},{35,47,54,57,62,66},
                     {28,47,52,54,55,62},{33,52,57,59,62,64},{31,50,54,57,59,66},
                     {35,47,54,57,62,66},{33,52,57,59,61,64},{38,50,54,57,61,64}};
    for(int b=0;b<15;b++){
        auto c=chords[b];double t=b*2;
        for(int k=1;k<6;k++)stringBed(t-.48+k*.023,3.67,c[k],(k==5?.010:.015)*(b<3?.74:1.),.37*sin(k*2.2));
        bool drive=(b>=3&&b<8)||(b>=11&&b<14);
        if(drive){
            kick(t,.295);kick(t+.757,.113);
            kick(t+1.5,.166);
            bass(t+.076,c[0],.611,.169);bass(t+.757,c[0],.461,.136);bass(t+1.49,c[0]+12,.378,.095);
            percussion(t+1.009,.16,true,.075);
            for(int j=0;j<8;j++){
                percussion(t+j*.25+(j%2?.009:0),j%2?.049:.021,false,j%3?.39:-.39);
                int seq[]={2,3,5,4,2,3,4,5};
                if(j!=3&&j!=4)key(t+j*.25+.01,c[seq[j]]+(j%4==2?12:0),j%2?.026:.034,.46*sin(j+2.8*b),true);
            }
        }else{
            bass(t,c[0],1.969,b<3?.069:.108);
            if(b==8||b==14)kick(t,.237);
        }
    }
    struct Note{double time;int n;double vel;};
    Note melody[]={{.49,66,.071},{1.24,69,.058},{1.75,73,.032},{2,74,.073},{3.5,69,.043},
       {4.0,64,.055},{4.75,66,.041},{5.49,69,.048},{6,71,.092},{6.76,69,.049},{7.24,66,.06},
       {8.01,64,.071},{8.756,62,.048},{9.52,66,.06},{10,69,.08},{11.26,66,.061},{11.764,69,.044},
       {12,76,.076},{12.75,73,.059},{13.5,69,.05},{14,71,.091},{15.5,69,.046},{16,66,.071},
       {16.75,62,.048},{17,74,.049},{18.52,71,.066},{19.27,66,.051},{20,64,.059},
       {21.24,69,.063},{21.76,73,.045},{22,74,.083},{22.74,69,.052},{23.51,66,.054},
       {24,71,.073},{24.75,74,.059},{25.51,78,.044},{26,76,.067},{26.755,73,.056},
       {27.5,69,.05},{28,62,.071},{28.017,66,.048},{28.056,74,.049}};
    for(auto n:melody)key(n.time,n.n,n.vel,.14*sin(n.time*2.1));
}
void ambience(){
    // Pink road noise, doppler passes, reflected rush under the illuminated bridge.
    for(int channel:{-1,1}){
        double air=0,body=0,hiss=0,phase=0;
        for(int i=0;i<N;i++){
            double t=double(i)/sr,white=randomBipolar();
            double drive=gate(t,5.64,17.39,.65,.82)+gate(t,21.65,27.61,.63,3.96);
            body+=.012*(white-body);air+=.059*(white-air);hiss+=.39*(white-hiss);
            double breeze=body*.249+(air-body)*.074+(hiss-air)*.019;
            double rush=0;
            for(double pass:{5.94,7.15,10.03,12.02,14.72,16.84,21.99,24.37}){
                double x=(t-pass-.069*channel)*3.34;
                rush+=1./(1+x*x);
            }
            double sound=breeze*(.299+.63*drive+.89*rush)+.009*(hiss-air)*rush;
            phase+=tau*(79+4*sin(t*.71)+4.7*drive+channel*.21)/sr;
            sound+=drive*(.009*sin(phase)+.004*sin(phase*2.04)+.003*sin(phase*3.1));
            street.add(i,sound,.81*channel);space.add(i,sound*.24,.81*channel);
        }
    }
}
void reverb(){
    // Damped feedback-delay network with orthogonal feedback.
    int lens[]={1787,1877,2137,2341,2587,2851,3163,3433};
    Track line[8]; double filt[8]={},value[8]={};
    for(int j=0;j<8;j++)line[j].resize(lens[j]);
    for(int i=0;i<N;i++){
        double sum=0;
        for(int j=0;j<8;j++){value[j]=line[j][i%lens[j]];sum+=value[j];}
        for(int j=0;j<8;j++){
            double x=value[j]-sum*.25;
            filt[j]+=.367*(x-filt[j]);
            line[j][i%lens[j]]=(j%2?space.L[i]:space.R[i])*(j<4?.37:-.37)+.842*filt[j];
        }
        music.L[i]+=.36*(value[0]-value[2]+value[3]-value[6]);
        music.R[i]+=.36*(value[1]-value[4]+value[5]-value[7]);
    }
}
int main(){
    arrange();ambience();reverb();
    std::vector<float> master(2*N);double peak=0,energy=0,duck=0;
    for(int i=0;i<N;i++){
        double t=double(i)/sr;
        duck=max(std::abs(drums.L[i]),duck*.99972);
        double gain=1.-min(.27,duck*1.29);
        for(int j=0;j<2;j++){
            double x=j?music.R[i]*gain+drums.R[i]+street.R[i]:music.L[i]*gain+drums.L[i]+street.L[i];
            double y=tanh(x*2.49)*gate(t,0,30,.62,1.78);
            master[2*i+j]=y;peak=max(peak,std::abs(y));energy+=y*y;
        }
    }
    for(auto&x:master)x*=.838/peak;
    fprintf(stderr,"48 kHz stereo original score, 30s, peak %.2f dBFS RMS %.2f dBFS\n",20*log10(.838),20*log10(sqrt(energy/(2*N))*.838/peak));
    return fwrite(master.data(),sizeof(float),master.size(),stdout)==master.size()?0:1;
}
