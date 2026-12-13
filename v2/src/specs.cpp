#include "metal.hpp"
#include "city.hpp"
#include <iomanip>
#include <iostream>
int main(){
  studio=0;cars();publicFleet();
  std::cout<<"index,model,length_mm,width_mm,height_mm,wb_mm,clear_mm,rearOH_est_mm,frontOH_est_mm,track_est_mm,tyre_mm,aspect_pct,rim_in,diameter_mm,body_z_mm,span_including_mirrors_mm,roof_mm,triangles_with_wheels\n";
  for(int k=0;k<types;k++){
   Spec s=models[k];
   auto& m=meshes[coach[k]];
   V low=one*50,high=-low;
   for(size_t i=m.start;i<m.start+m.len;i++){
      V pt=vert[i].p.xyz;
      low=simd::min(pt,low);high=simd::max(pt,high);
   }
   V dim=high-low;
   std::cout<<k<<","<<s.name;
   for(float x:{s.length,s.width,s.height,s.wheelbase,s.clearance,s.rearOverhang,s.length-s.wheelbase-s.rearOverhang,s.tread})std::cout<<","<<roundf(x*1000);
   std::cout<<","<<s.tire<<","<<s.sidewall<<","<<s.rim<<","<<roundf(2000*s.radius())<<","<<roundf(1000*dim.z)<<","<<roundf(1000*dim.x)<<","<<roundf(high.y*1000)<<","<<(m.len+meshes[wheel[k]].len*(k==6?2:4))/3<<"\n";
  }
}
