// Original short celesta melody. All bells and damped strings are synthesized.
// The delay taps pan the longer resonances away from the center of the cabin.
void solstice(vector<float>& audio) {
   const double beat=.75;
   struct Ring {double ratio,weight,fading;};
   const Ring bell[]={{1.,1.,2.31},{2.013,.312,3.11},{2.76,.131,5.27},{4.09,.157,5.64},{5.386,.078,8.1},{7.923,.053,13.51}};
   const Ring string[]={{1.,1.,1.2},{1.0032,.42,1.37},{2.001,.218,2.1},{3.002,.126,3.21},{4.009,.066,3.2},{6.011,.029,4.73}};
   auto note=[&](double sec,int midi,double amp,double pan,bool felt){
       double f=440.*exp2((midi-69.)/12.);
       int start=int(sec*hz),span=min(57*hz-start,int(hz*(felt?2.91:2.36)));
       vector<float> samples(span);
       const Ring *set=felt?string:bell;
       for(int j=0;j<6;j++){
          auto p=set[j];
          double wave=tau*f*p.ratio/hz,atten=exp(-p.fading/hz),c=cos(wave)*atten,s=sin(wave)*atten;
          double x=p.weight*amp,y=0;
          for(auto &value:samples){
             value+=y;
             double prev=x;
             x=x*c-y*s;y=y*c+prev*s;
          }
       }
       for(int k=0;k<span;k++){
          double age=double(k)/hz;
          double gain=min(1.,(span-k)/3100.)*(1-exp(-age*(felt?48.:438.)));
          double signal=samples[k]*gain;
          for(int ch=0;ch<2;ch++){
             int j=start+k;
             double v=signal*(1+(ch?pan:-pan));
             audio[j*2+ch]+=v;
             for(int tap=1;tap<5;tap++){
                int at=j+int(hz*(tap*.1283+(ch?.037:.014)));
                if(at<hz*57)audio[2*at+1-ch]+=v*(.203/(tap*.93));
             }
          }
       }
   };
   // D major, 18 bars. Leave space around the road changes and the final turn.
   int chord[][4]={{50,57,62,66},{47,54,62,66},{43,50,59,62},{45,52,61,64},
     {50,57,62,66},{42,49,57,62},{43,50,59,62},{45,52,57,61},
     {47,54,62,66},{42,49,57,61},{43,50,59,62},{45,52,61,64},
     {43,50,59,62},{50,57,62,66},{40,47,55,62},{45,52,59,61},
     {43,50,59,62},{50,57,62,66}};
   int tune[][8]={
     {78,0,81,0,76,78,74,0},{0,0,73,74,78,0,0,0},{83,0,81,78,79,0,74,0},{76,0,0,73,0,0,0,0},
     {74,0,78,0,81,83,85,0},{81,0,0,0,78,0,0,0},{79,0,83,0,81,78,74,0},{76,0,73,0,0,0,0,0},
     {83,0,86,0,85,0,81,0},{78,0,0,0,73,0,0,0},{74,0,79,83,81,0,79,0},{76,0,0,0,0,0,0,0},
     {79,0,78,74,71,0,74,0},{78,0,81,0,86,0,0,0},{83,0,79,0,76,0,74,0},{73,0,76,0,81,0,0,0},
     {79,0,83,0,81,78,76,0},{74,0,0,0,86,0,0,0}};
   for(int bar=0;bar<18;bar++){
       double start=1.08+bar*4*beat;
       auto h=chord[bar];
       note(start,h[0],.014,-.076,true);
       for(int i=0;i<3;i++)note(start+.08+i*.064,h[i+1],.0062,(i-1)*.26,true);
       if(bar!=17){
         note(start+beat*1.5,h[1]+12,.0056,-.37,true);
         note(start+beat*2.54,h[2]+12,.0041,.36,false);
       }
       for(int i=0;i<8;i++){
          if(!tune[bar][i])continue;
          double t=start+i*beat*.5+(i%2?.021:.0);
          double vol=(i%2?.0095:i?.013:.0175)*(bar<2?.82:1.);
          note(t,tune[bar][i],vol,.19*sin(.51*t),false);
          if(i==0&&bar%4==0)note(t+.046,tune[bar][i]+12,.0028,-.33,false);
       }
   }
}
