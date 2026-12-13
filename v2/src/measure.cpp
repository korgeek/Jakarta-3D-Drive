#include "metal.hpp"
#include "city.hpp"
#include <iostream>
using std::cout;
// Audit the mesh independently of trim attached above the belt.
int main(){
 std::puts("model,nominal_width_mm,painted_shell_width_mm,length_error_pct,width_error_pct,overall_height_error_pct,wheelbase_mm,axle_min_y_mm,axle_max_y_mm,front_screen_deg_from_horizontal,rear_screen_deg_from_horizontal");
 for(int k:{0,1,2,3,4,5,8,9}){
    Body b(k);Spec s=models[k];
    int mesh=beginMesh();b.shell();endMesh();
    auto bounds=[](int id){
      V lo=one*50,hi=-lo;
      for(unsigned i=meshes[id].start;i<meshes[id].start+meshes[id].len;i++){
        lo=simd::min(lo,vert[i].p.xyz);hi=simd::max(hi,vert[i].p.xyz);
      }
      return std::pair{lo,hi};
    };
    auto [lo,hi]=bounds(mesh);float w=hi.x-lo.x;
    coach[k]=beginMesh();b.build();endMesh();
    auto [L,H]=bounds(coach[k]);
    wheel[k]=beginMesh();alloy(k);endMesh();
    trimCabin[k]=beginMesh();b.upholstery();endMesh();
    float minY=100,maxY=-100,wb=0;
    for(int i=0;i<100;i++){
      meshes[wheel[k]].poses.clear();
      driveCar(k,{},.13,one,i*.013,.32,.008);
      auto& ps=meshes[wheel[k]].poses;
      wb=simd::distance(ps[0].P.xyz,ps[1].P.xyz);
      const Pose &q=ps[1];
      auto m=meshes[wheel[k]];float y=100;
      for(unsigned j=m.start;j<m.start+m.len;j++){
        V z=vert[j].p.xyz;
        y=min(y,q.P.y+q.X.y*z.x+q.Y.y*z.y+q.Z.y*z.z);
      }
      minY=min(minY,y);maxY=max(maxY,y);
    }
    auto angle=[&](float side){V z=b.cabin(0,side,1)-b.cabin(0,side,0);return atan2f(z.y+.061,abs(z.z))*180/pi;};
    cout<<s.name<<","<<s.width*1000<<","<<w*1000<<","<<100*((H.z-L.z)/s.length-1)<<","<<100*(w/s.width-1)<<","<<100*(H.y/s.height-1)<<","<<wb*1000<<","<<minY*1000<<","<<maxY*1000<<","<<angle(1)<<","<<angle(0)<<"\n";
 }
}
