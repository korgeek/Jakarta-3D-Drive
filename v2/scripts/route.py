from osm import *
import numpy as np
from scipy.ndimage import gaussian_filter1d
from scipy.interpolate import UnivariateSpline,CubicSpline
from datetime import datetime
from pathlib import Path
ids=[[453253825,453253826,696144790,453253827,453253828,1263586498,449551295,1378151562,1263586499,1075646691,453439709,453439715,453439708,453439712,453439707,453439713,453439710],
 [485764788,485764793,1249856043,449670332,1252888131,721544619],
 [453631218,1249856041,453631217,1252846327,1214084110,1214084112],
 [449551309,759477372,449551312,449551330,1135359162,449551298,1263586497,449551306,1288769140,1105764508,689908508,11591853]]
lines=[]
for ix,group in enumerate(ids):
 line=LineString([p for k in group for p in pts(ways[k])])
 s=np.arange(0,line.length,1.)
 g=gaussian_filter1d(np.array([line.interpolate(i).coords[0] for i in s]),[12,3,3,7][ix],axis=0,mode='nearest')
 lines.append(LineString(g))
def tangent(line,s):
 a=np.array(line.interpolate(max(0,s-2)).coords[0]);b=np.array(line.interpolate(s+2).coords[0]);d=b-a
 return d/np.linalg.norm(d)
def sample(line,s,offset=0):
 d=tangent(line,s)
 return np.array(line.interpolate(s).coords[0])+np.array([d[1],-d[0]])*offset,np.degrees(np.arctan2(*d))
if __name__=='__main__':
 for i,line in enumerate(lines):
  with open(f'data/road{i}.txt','w') as f:
   for s in range(int(line.length)):print(*line.interpolate(s).coords[0],file=f)
 line=lines[0]
 refs=[r for r in json.load(open('data/cameras.json')) if r['name'].startswith('north')]
 start=datetime.fromisoformat(refs[0]['time'])
 times=[];dist=[]
 for r in refs:
  t=(datetime.fromisoformat(r['time'])-start).total_seconds()
  s=line.project(Point(r['gps']));v=line.project(Point(r['xyz'][::2]))
  times.append(t);dist.append(v if int(r['name'][6:10]) in [221,244] else .48*s+.52*v)
 rel=UnivariateSpline(times,dist,s=2.5**2*len(times))
 samples=[];check=[];cam=[]
 for t in np.arange(0.,57.001,1/30):
  s=rel(t);p,yaw=sample(line,s,.37);lon,lat=ll(*p)
  samples.append([t,s,*p,lon,lat,yaw,rel.derivative()(t)])
 for r,t in zip(refs,times):
  if t>57:continue
  i=int(r['name'][6:10])
  s=rel(t);p,yaw=sample(line,s,0)
  # Use local road coordinates to suppress orientation drift. Retain incremental SfM heading.
  angle=r['yaw']
  pitch=np.clip(r['pitch']+1.1,.9,3.2)
  cam.append([t,*p,angle,pitch,r['hfov']])
  check.append(dict(r,frame=round(t*30),index=i,road_yaw=yaw,longitude_latitude=ll(*p),view=cam[-1],height=1.48,gps_to_lane=float(np.linalg.norm(p-r['gps'])),sfm_to_lane=float(np.linalg.norm(p-r['xyz'][::2]))))
 np.savetxt('data/checks.txt',cam)
 json.dump(check,open('data/checks.json','w'),indent=1)
 np.savetxt('data/track.csv',samples,delimiter=',',header='time_s,station_m,east_m,north_m,lon,lat,yaw_deg,mps',comments='')
 np.savetxt('data/timing.txt',np.array(samples)[:,1])
 a=np.array(samples);print(a[0],a[-1],a[:,7].min(),a[:,7].max())
 b=LineString(a[:,2:4]).buffer(1.5)
 print('building conflicts',[(k,name(w)) for k,w in ways.items() if ('building'in info(w) or 'building:part'in info(w)) and len(pts(w))>2 and b.intersects(Polygon(pts(w)).buffer(0))])
 print('min bus, pool clearance (m)',b.distance(lines[1]),b.distance(Polygon(pts(ways[48128485]))))
 print('max acceleration',abs(np.gradient(a[:,7])*30).max(),'lat',abs(np.gradient(np.radians(a[:,6]))*30*a[:,7]).max())
