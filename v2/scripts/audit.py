import numpy as np,collections
from shapely.geometry import Polygon
from shapely import STRtree
from pathlib import Path
a=np.loadtxt('build/vehicles.csv',delimiter=',')
errors=collections.Counter(); examples={}
print(len(a),'poses')
for b in np.split(a,np.where(np.diff(a[:,0]))[0]+1):
 h=b[:,6];d=np.array([np.sin(h),np.cos(h)]).T*b[:,7,None]*.5
 x=np.array([np.cos(h),-np.sin(h)]).T*b[:,8,None]*.5
 c=b[:,4:6]
 p=[Polygon(coords) for coords in np.stack([c-d-x,c+d-x,c+d+x,c-d+x],axis=1)]
 tree=STRtree(p)
 for i,j in tree.query(p,predicate='intersects').T:
  if j<=i:continue
  k=tuple(map(int,[b[i,2],b[i,3],b[j,2],b[j,3]]))
  errors[k]+=1;examples.setdefault(k,b[[i,j],:7].round(2))
print(len(np.unique(a[:,0])),'shutter times',sum(errors.values()),'overlap pairs',errors)
for k in list(examples)[:8]:print(k,examples[k])
