"""Offline map indices and linework. No network requests or external tiles."""
from pathlib import Path
import json,csv,html
import numpy as np
from pyproj import Transformer
from layout import *
b=json.load(open('data/buildings.json'))
toLL=Transformer.from_crs(b['epsg'],4326,always_xy=True)
def ll(x,z):return list(toLL.transform(x+b['base'][0],z+b['base'][1]))
cam=json.load(open('data/checks.json'));track=np.loadtxt('data/track.csv',delimiter=',',skiprows=1)
fc=[]
def feature(kind,coords,**attr):
 fc.append(dict(type='Feature',properties=attr,geometry=dict(type=kind,coordinates=coords)))
feature('LineString',track[:,4:6].tolist(),name='Driver eye',frames=1710,fps=30,duration_s=57)
for j,c in enumerate(cam):
 feature('Point',c['longitude_latitude'],name='CP%02d'%(j+1),seconds=c['view'][0],source=c['id'],grid_yaw=c['view'][3],hfov=c['hfov'])
for j in range(4):
 feature('LineString',[ll(*pt) for pt in np.loadtxt(f'data/road{j}.txt')],name=['Outbound carriageway','BRT north','BRT south','Return carriageway'][j])
feature('Point',ll(11.26,775.9),name='Monumen Selamat Datang',source='OpenStreetMap node 318076752',verification='estimated base and crown height')
for x,z in [(-10.1,168),(-37,16),(-38,174),(-53,97),(-74,12)]:
 feature('Point',ll(x,z),name='Dukuh Atas BNI entrance study',verification='approximate shelter centre')
for r in b['records']:
 if 'podium' not in r:continue
 f=r['footprint'];feature('Polygon',[[ll(*pt)for pt in f+[f[0]]]],**{k:v for k,v in r.items()if k not in ('footprint','neighbor')})
Path('data/route.geojson').write_text(json.dumps(dict(type='FeatureCollection',features=fc),indent=1))
im=Image.new('RGB',(1770,2060),light)
title(im,'JAKARTA     /     SURVEY     01','Dukuh Atas   —   Bundaran HI','854 m    /    57 s    /    30 fps')
d=ImageDraw.Draw(im);box(im,36,174,948,1745,'#e4eae8')
def xy(x,z):return int(528+x*1.49),int(1741-z*1.49)
for i in range(-200,260,100):
 d.line([xy(i,-102),xy(i,1027)],fill='#d5dddb',width=1)
for i in range(-100,1030,100):d.line([xy(-321,i),xy(299,i)],fill='#d5dddb',width=1)
for r in b['records']:
 ps=[xy(*p)for p in r['footprint']]
 if any(x<39 or x>980 or y<177 or y>1915 for x,y in ps):continue
 d.polygon(ps,fill='#859ca3' if 'podium' in r else '#c2cfce',outline=white,width=1)
center=xy(11.26,775.9);d.ellipse((center[0]-74,center[1]-74,center[0]+74,center[1]+74),fill=white)
d.ellipse((center[0]-61,center[1]-61,center[0]+61,center[1]+61),fill='#67b5c1')
for j in [0,1,2,3]:
 p=[xy(*coord) for coord in np.loadtxt(f'data/road{j}.txt')];d.line([q for q in p if 175<q[1]<1912],fill=white,width=16 if j in (0,3)else 6)
d.line([xy(*r[2:4])for r in track],fill=teal,width=8)
for j,c in enumerate(cam):
 u=xy(*c['view'][1:3]);d.ellipse([u[0]-6,u[1]-6,u[0]+6,u[1]+6],fill=teal,outline=white,width=2)
 if j in [0,4,6,9,12,14,17,20,22,25,28]:
  dd=1 if j in [0,4,9,12,14,17,20] else -1
  v=(u[0]+dd*41,u[1])
  d.line([u,v],fill=teal,width=3)
  box(im,v[0]-23,v[1]-17,46,34,teal);write(im,v[0]-13,v[1]-9,f'{j+1:02}',20,white,mono=True)
for x,z,name in [(-294,909,'Grand Hyatt'),(127,913,'Wisma Nusantara'),(-304,734,'Hotel Indonesia'),(165,678,'Deutsche Bank'),(126,609,'Mandarin Oriental'),(-298,543,'Grand Indonesia'),(58,538,'Tosari'),(-303,378,'Thamrin Nine'),(-136,325,'UOB Plaza'),(117,325,'The City Tower'),(76,-21,'Sudirman KRL'),(-284,87,'Dukuh Atas BNI')]:
 x,y=xy(x,z);w=font(21,True).getlength(name);box(im,x-5,y-5,int(w)+10,30,white);write(im,x,y,name,21,ink,True)
write(im,79,220,'N',24,ink,True);d.polygon([(89,263),(77,305),(89,299),(101,305)],fill=ink)
d.line([(752,1860),(901,1860)],fill=ink,width=5);write(im,779,1823,'100 m',23)
write(im,1036,192,'위치 대조 지점',36,ink,True)
write(im,1037,259,'촬영 시각 간격을 유지한 북향 주행',24,teal,True)
names=[s.split('|')[0]for s in Path('data/notes.tsv').read_text().splitlines()]
for j,c in enumerate(cam):
 y=323+j*49
 if j%2==0:box(im,1021,y-11,704,45,white)
 write(im,1033,y,f'{j+1:02}',23,teal,True,True)
 write(im,1102,y,'%02ds'%int(c['view'][0]),21,steel,mono=True)
 write(im,1189,y,names[j],23,ink)
write(im,1030,1785,'실선은 본편 궤적, 점은 대조 카메라의 위치입니다.',23,steel)
write(im,1030,1832,'UTM 48S   /   EPSG 32748    ·    격자 북 기준',22,steel)
write(im,1030,1874,'도로 주변의 일부 건물과 통행 축만 표시했습니다.',21,steel)
write(im,42,1953,'Map data © OpenStreetMap contributors  ·  Overture Maps Foundation    /    openstreetmap.org/copyright    /    ODbL 1.0',22,steel)
write(im,42,1998,'Photo positions © Grab and KartaView Contributors    /    creativecommons.org/licenses/by-sa/4.0/    /    2352686',22,steel)
im.save('reports/route.png')
