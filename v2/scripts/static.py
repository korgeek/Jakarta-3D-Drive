from osm import *
import numpy as np
from shapely import STRtree,polygons
data=json.load(open('data/buildings.json'))['records']
blocks=[Polygon(r['footprint']) for r in data]+[Polygon(pts(ways[48128485]))]
ids=[r['id'] for r in data]+[48128485]
a=np.loadtxt('build/vehicles.csv',delimiter=',')
h=a[:,6];d=np.array([np.sin(h),np.cos(h)]).T*a[:,7,None]*.5
x=np.array([np.cos(h),-np.sin(h)]).T*a[:,8,None]*.5
c=a[:,4:6]
p=polygons(np.stack([c-d-x,c+d-x,c+d+x,c-d+x],axis=1))
tree=STRtree(blocks)
pairs=tree.query(p,predicate='intersects')
import collections
print('Buildings and pool',collections.Counter(ids[j] for j in pairs[1]))
for j in np.unique(pairs[1]):
 i=pairs[0][pairs[1]==j][0]
 print(ids[j],a[i,:])
maps=[np.loadtxt('data/road%d.txt'%i) for i in range(4)]
def pole(ix,s,off):
 q=maps[ix];t=q[s+1]-q[s-1];return Point(q[s]+off*np.array([t[1],-t[0]])/np.linalg.norm(t)).buffer(.17)
fixed=[pole(1,145+i*337//10,3.08) for i in range(20) if not 469<maps[1][145+i*337//10,1]<669]
fixed+=[Point(p).buffer(.16) for p in [(-3.7,469),(10.78,469),(-11.6,697),(5.1,697),(6.7,639),(6.11,660),(5.52,681)]]
fixed+=[pole(0,128,-8.35),pole(0,128,8.35)]
q=STRtree(fixed).query(p,predicate='intersects')
print('Lamps & signs',collections.Counter(q[1]))
for j in np.unique(q[1]):
 i=q[0][q[1]==j][0]
 print(j,fixed[j].centroid,a[i,:])
