// Cabin ambience. All signals are synthesized, no recordings.
#include <cmath>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <array>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <random>
static constexpr int hz=48000,steps=1710;
using namespace std;
constexpr double tau=6.283185307179586;
mt19937 rng(275);
double rand1(){return double(rng())/2147483648.-1.;}
struct Low{
 double a=0,k;
 explicit Low(double f):k(1-exp(-tau*f/hz)){}
 double step(double x){return a+=k*(x-a);}
};
struct Band{
 Low lo,hi;
 Band(double low,double high):lo(low),hi(high){}
 double operator()(double x){return hi.step(x)-lo.step(x);}
};
struct Pass{double gain,pan,vel;};
using Frame=array<Pass,3>;
#include "chimes.inc"
int main(){
 vector<Frame> layers(steps);vector<double> speed(steps+1);
 ifstream track("data/track.csv");string row;
 getline(track,row);
 for(double &s:speed){
   if(!getline(track,row))return 1;
   s=stod(row.substr(row.find_last_of(',')+1));
 }
 ifstream traffic("build/vehicles.csv");
 if(!traffic)return 2;
 double cx=0,cz=0,dr=0;
 while(getline(traffic,row)){
   double t,x,z,yaw;int id,lane,model;
   if(sscanf(row.c_str(),"%lf,%d,%d,%d,%lf,%lf,%lf",&t,&id,&lane,&model,&x,&z,&yaw)!=7)return 3;
   if(!id){cx=x;cz=z;dr=yaw;continue;}
   double dx=x-cx,dz=z-cz,d2=dx*dx+dz*dz;
   if(d2>65*65)continue;
   int j=clamp(int(t*30),0,steps-1);
   double r=dx*cos(dr)-dz*sin(dr),l=dx*sin(dr)+dz*cos(dr);
   int cat=model==7?2:model==6?1:0;
   double a=(cat==2?75:cat==1?56:9)/(32+d2);
   auto& p=layers[j][cat];p.gain+=a;p.pan+=a*r/sqrt(d2+1);p.vel+=a*l/sqrt(d2+2)*(lane<2?4.:23.);
 }
 for(auto&f:layers)for(auto&p:f){p.pan/=p.gain+1e-7;p.vel/=p.gain+1e-7;}
 vector<float> out(hz*57*2);
 const string variant=getenv("VARIANT")?getenv("VARIANT"):"day";
 const bool rainy=variant=="rain";
 vector<float> weather(out.size(),0);
 const bool snowfall=variant=="snow";
 if(snowfall)solstice(weather);
 if(rainy){
   // Quiet impulses on the glass and roof. A fixed seed keeps segment seams silent.
   std::mt19937 taps(55402);
   auto uniform=[&](){return double(taps())/4294967296.;};
   for(int j=0;j<23840;j++){
     int start=int(uniform()*hz*57);
     double f=480+1870*uniform(),amp=.014+.086*pow(uniform(),4.),pan=uniform()-.5;
     int sustain=int(hz*(.003+.012*uniform()));
     for(int k=0;k<sustain&&start+k<57*hz;k++){
       double t=k/double(hz),tone=(.51*sin(tau*t*f*(1.-t*13.))+.29*sin(tau*1.57*t*f)+.85*(uniform()-.5));
       double drop=amp*exp(-6.*k/sustain)*tone;
       weather[2*(start+k)]+=drop*(1.-pan);
       weather[2*(start+k)+1]+=drop*(1.+pan);
     }
   }
 }
 Band spray[2]={{750,3790},{750,3790}},wiper[2]={{120,542},{120,542}},storm[2]={{140,2180},{140,2180}};
 Band pavement(34,189),tire[2]={{185,938},{185,938}},air[2]={{800,4890},{800,4890}},street[2]={{106,615},{106,615}},rumble(21,81);
 Low mod(.62),eng(.73);
 double rot=0,rev=0,diesel=0,dist=0;
 for(int i=0;i<57*hz;i++){
   double t=double(i)/hz;int j=i/1600;
   double u=(i%1600)/1600.;
   auto lerp=[&](double a,double b){return a+(b-a)*u;};
   double v=lerp(speed[j],speed[j+1]);dist+=v/hz;
   double drift=mod.step(rand1())*6;
   double rpm=eng.step(1250+47*(v-10)+37*sin(t*1.163)+11*sin(3.54*t)+85*drift);
   rot+=tau*rpm/(60*hz);
   double idle=(sin(rot*2)+.46*sin(rot*4+.18)+.23*sin(rot*6+.3)+.082*sin(rot*10))*.0061;
   double env=.74+drift+.095*sin(.37*t);
   double base=(pavement(rand1())*.446+rumble(rand1())*.574)*env*(v/16)+idle;
   for(double p:{49.,73.,250.,253.,472.,594.,761.}){
     for(double axle:{0.,2.85}){
       double x=(dist-p-axle)/v;
       if(x>0&&x<.33)base+=.033*sin(x*304.)*exp(-x*23.);
     }
   }
   double tilt[2]={};
   for(int k=0;k<3;k++){
     auto a=layers[j][k],b=layers[min(steps-1,j+1)][k];
     double amp=lerp(a.gain,b.gain),pan=lerp(a.pan,b.pan),approach=lerp(a.vel,b.vel);
     double vol=0;
     if(k==1){rev+=tau*(94+6.6*sin(.88*t))*(1+approach/343.)/hz;vol=.031*(sin(rev)+.55*sin(2*rev)+.21*sin(rev*3.));}
     if(k==2){diesel+=tau*(48+5*sin(.3*t))*(1+approach/343.)/hz;vol=.019*(sin(diesel)+.39*sin(2*diesel+.3)+.2*sin(4*diesel));}
     for(int ch=0;ch<2;ch++){
       double wind=k==0?.136*street[ch](rand1()):0;
       tilt[ch]+=amp*(1+(ch?1:-1)*pan*.59)*(vol+wind);
     }
   }
   double fade=clamp(min(t/.36,(57-t)/.77),0.,1.);
   for(int k=0;k<2;k++){
     double hiss=tire[k](rand1())*.044+air[k](rand1())*.0089;
     double cabin=base+tilt[k]+hiss*(.36+.66*v/16);
     if(rainy){
       double phase=fmod(t+.18,2.31);
       double moving=phase<1.41?abs(sin(phase*tau/1.41)):0.;
       double turn=0;
       for(double end:{.705,1.41}){
          double dt=phase-end;
          if(dt>=0&&dt<.112)turn+=.028*exp(-dt*62.)*sin(tau*99*dt);
       }
       double motor=(.092*wiper[k](rand1())+.0043*sin(2*tau*79*t))*moving+turn;
       double tireWash=.048*spray[k](rand1())*(v/17.)*(.746+.232*sin(.72*t+.48*k));
       cabin=.84*cabin+weather[2*i+k]+motor+tireWash+.052*storm[k](rand1());
     }
     if(snowfall){
       // Low, soft packed snow with irregular crystals rubbing at the tire.
       double snowCrush=storm[k](rand1())*(.015+.009*sin(3.81*t+k*.58))*(v/16.);
       cabin=.493*base+.421*tilt[k]+.33*hiss+snowCrush+weather[2*i+k];
     }
     out[2*i+k]=float(cabin*fade);
   }
 }
 double pk=0,rms=0;
 for(double x:out){pk=max(pk,abs(x));rms+=x*x;}
 double gain=min(.57/pk,.048/sqrt(rms/out.size()));
 for(auto&x:out)x*=gain;
 fprintf(stderr,"stereo 48000 Hz n=%zu pk=%.4f rms=%.5f\n",out.size()/2,pk*gain,sqrt(rms/out.size())*gain);
 return fwrite(out.data(),sizeof(float),out.size(),stdout)==out.size()?0:4;
}
