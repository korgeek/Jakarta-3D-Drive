import numpy as np,collections,csv
from shapely import polygons,STRtree
a=np.loadtxt("build/vehicles.csv",delimiter=',')
w=np.loadtxt('data/specs.csv',delimiter=',',skiprows=1,usecols=[15])*.001
h=a[:,6];d=np.array([np.sin(h),np.cos(h)]).T*a[:,7,None]*.5
x=np.array([np.cos(h),-np.sin(h)]).T*w[a[:,3].astype(int),None]*.5
c=a[:,4:6];p=polygons(np.stack([c-d-x,c+d-x,c+d+x,c-d+x],axis=1))
hits=collections.Counter();nearest,lead=[],[]
for ix in np.split(np.arange(len(a)),np.where(np.diff(a[:,0]))[0]+1):
 pp=p[ix]
 tree=STRtree(pp)
 for i,j in tree.query(pp,predicate='intersects').T:
  if j<=i:continue
  r=a[ix[i]];s=a[ix[j]]
  hits[(int(r[2]),int(r[3]),int(s[2]),int(s[3]))]+=1
 dist=np.linalg.norm(c[ix]-c[ix[0]],axis=1)
 nearest.append(np.min(dist[a[ix,3]==6]))
 lead.append(np.min(dist[(a[ix,2]==0)&(a[ix,1]>0)&(a[ix,3]!=6)]))
print('Expanded mirror rectangles',sum(hits.values()),hits)
print('Min bike and car centre distances to driver',min(nearest),min(lead))
