from osm import *
import numpy as np
from shapely import STRtree,constrained_delaunay_triangles
from pathlib import Path
# Height, floors, and visual interpretation. Nulls inherit the OSM tag where available.
studies={
605550229:('Sudirman KRL',6,2,'linear rail shelter|low concourse|open steel|column bays|pitched canopy|west concourse|off camera'),
303431059:('Transport Hub',49,12,'long bar|glazed lobby|blue screen|close vertical|flat|south|unresolved'),
120691263:('The City Tower',150,33,'bowed west wedge|recessed colonnade|blue curtain wall|narrow mullions|wing blades|west|ICBC'),
120827509:('UOB Plaza',194,42,'east fin stepped bar|setback lobby|steel blue|horizontal silver ribbons|offset parapet|east|UOB'),
851599141:('Autograph Tower',383,75,'offset stacked shafts|Thamrin Nine deck|low iron blue|vertical fins|south projecting sky box|east complex|unresolved'),
851599140:('Luminary Tower',304,62,'notched offset volumes|connected deck|light glass|fine vertical|north projecting sky box|east complex|unresolved'),
120827489:('Thamrin Plaza',62,15,'slab|retail levels|glass and grey|wide ribbons|flat|east|life centre'),
1225962464:('Halte Tosari',10,2,'pinisi taper|raised platform|silver and glass|structural ribs|open sky deck|south|Tosari'),
1226072557:('Halte Bundaran HI',10,2,'taper|raised platform|white and glass|ribs|deck|south|Bundaran HI'),
492250605:('Menara BCA',230,56,'swept wedge|mall|green low-e|close vertical|blade|mall lobby|BCA'),
120691243:('Grand Indonesia East',32,5,'folded facade|porte cochere|warm stone|diagonal chevrons|flat|east|Grand Indonesia'),
120691276:('Hotel Indonesia Kempinski',55,14,'L wings|private garden|ivory concrete|recessed blue balcony grid|cornice|east|Hotel Indonesia'),
1340527906:('Kempinski Private Apartment',215,57,'stepped residential tower|mall|stone|balcony rows|flat|mall|unresolved'),
374263985:('Mandarin podium',8,2,'corner plot|canopy|sandstone|shopfront|terrace|west|Mandarin Oriental'),
374263986:('Mandarin Oriental',114,25,'triangular with clipped tips|separate podium|ivory|deep punched windows|thick coping|podium|fan'),
120691223:('Deutsche Bank podium',19.5,5,'angled bar|terrace|cream|ribbons|flat|NW|unresolved'),
860284928:('Deutsche Bank',117.5,22,'angled slab|separate podium|light grey|narrow horizontal|setback|NW|Deutsche Bank'),
538319724:('Grand Hyatt Jakarta',122,26,'stepped wings|Plaza Indonesia|beige stone|vertical piers punched|setback|south|Grand Hyatt'),
538319726:('Plaza Indonesia',29,6,'mall|retail|rose stone|large panels|flat|south|Plaza Indonesia'),
483368939:('The Plaza',208,42,'slab|mall|graphite|tall grid|mechanical|mall|unresolved'),
120691360:('Wisma Nusantara',117.5,30,'rectilinear office|pilotis|silver|white banding dark glazing|aerials|west|Wisma Nusantara'),
120691230:('Pullman Jakarta Indonesia',44.7,11,'hotel wing|lobby|cream|long balcony slit|flat|west|Pullman'),
851599144:('Indonesia 1 South',306,60,'rotated shaft|deck|blue glass|ribbon|offset|east|unresolved'),
851599145:('Indonesia 1 North',303,65,'rotated shaft|deck|blue glass|ribbon|offset|east|unresolved')}
ov=[];out=[]
for feat in json.load(open('cache/overture.geojson'))['features']:
 geom=feat['geometry']
 if geom['type']!='Polygon':continue
 p=Polygon([local(*v) for v in geom['coordinates'][0]]).buffer(0)
 if p.geom_type!='Polygon' or p.area<55:continue
 ov.append((p,feat))
tree=STRtree([p for p,_ in ov])
def export(i,p,t,src,match=None):
 x,z=p.centroid.coords[0]
 if p.geom_type!='Polygon' or (i not in studies and (abs(x)>480 or z< -120 or z>1430 or p.area<68)):return
 def number(v):
  a=re.search('[0-9.]+',str(v));return float(a[0]) if a else None
 h=number(t.get('height'));nf=number(t.get('building:levels'))
 label=t.get('name') or ''
 if i in studies:
  label,H,N,vis=studies[i]; a=dict(zip('silhouette podium material window_rhythm crown entry sign'.split(),vis.split('|')))
 else:H=h or (nf*3.88 if nf else 8.2);N=nf or max(1,round(H/3.9));a={}
 q=p.simplify(.32 if i in studies else 1)
 A,B,C=map(np.array,list(p.minimum_rotated_rectangle.exterior.coords)[:3]);dx,dz=max([B-A,C-B],key=np.linalg.norm)
 a.update(id=i,label=label,source=src,center_ll=ll(x,z),long_axis_degrees_from_grid_north=math.degrees(math.atan2(dx,dz))%180,footprint=list(q.exterior.coords)[:-1],height_m=H,floors=int(N),height_tag=h,levels_tag=nf,neighbor=match,confidence='mapped footprint / massing estimate' if i in studies else 'context only')
 out.append(a)
mapped=[]
for i,w in ways.items():
 t=info(w)
 if not ('building'in t or 'building:part'in t) or len(w['nodes'])<4 or t.get('building')=='no':continue
 p=Polygon(pts(w)).buffer(0)
 if p.is_empty or p.geom_type!='Polygon':continue
 mapped.append(p)
 overlaps=[(p.intersection(ov[j][0]).area/p.union(ov[j][0]).area,int(j)) for j in tree.query(p) if p.intersects(ov[j][0])]
 match=None
 if overlaps:
  iou,j=max(overlaps);feat=ov[j][1]
  match=dict(overture=feat['id'],iou=round(iou,4),sources=feat['properties']['sources'])
 export(i,p,t,'https://www.openstreetmap.org/way/'+str(i),match)
mt=STRtree(mapped)
for j,(p,ft) in enumerate(ov):
 if any(p.intersection(mapped[k]).area>.12*p.area for k in mt.query(p)):continue
 t=ft['properties']
 if not all(s.get('dataset')=='OpenStreetMap' for s in t['sources']):continue
 export(-j-1,p,{'height':t.get('height'),'building:levels':t.get('num_floors')},'Overture '+ft['id'])
json.dump(dict(origin=[106.823,-6.202],epsg=32748,base=[x0,z0],records=out),open('data/buildings.json','w'),ensure_ascii=False,indent=1)
with open('data/footprints.txt','w') as f:
 for a in out:
  pts2=a['footprint'];q=Polygon(pts2);tri=constrained_delaunay_triangles(q)
  print(a['id'],a['height_m'],a['floors'],len(pts2),len(tri.geoms),file=f)
  for x,z in pts2:print('%.3f %.3f'%(x,z),file=f)
  for piece in tri.geoms:
   for x,z in list(piece.exterior.coords)[:3]:print('%.3f %.3f'%(x,z),file=f)
print(len(out),'samples',sum(a['id']<0 for a in out),'infill',sum(a['id'] in studies for a in out),'major',sum(a['neighbor'] is not None and a['neighbor']['iou']>.8 for a in out),'IoU>0.8')
