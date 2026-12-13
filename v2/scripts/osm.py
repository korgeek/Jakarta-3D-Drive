import json,glob,sys,os,math,re
from shapely.geometry import Polygon,LineString,Point
from pyproj import Transformer
files=sorted(glob.glob('cache/osm*.json'))
elements={(e['type'],e['id']):e for p in files for e in json.load(open(p))['elements']}
nodes={k[1]:v for k,v in elements.items() if k[0]=='node'}
ways={k[1]:v for k,v in elements.items() if k[0]=='way'}
geo=Transformer.from_crs(4326,32748,always_xy=True)
x0,z0=geo.transform(106.823,-6.202)
def local(x,y):
    a,b=geo.transform(x,y)
    return [a-x0,b-z0]
def ll(x,z):return geo.transform(x+x0,z+z0,direction='INVERSE')
def xy(n):
    obj=nodes[n];return local(obj['lon'],obj['lat'])
def pts(w):return [xy(n) for n in w['nodes']]
def info(e):return e.get('tags',{})
def name(e):return info(e).get('name','')
def mid(e):
    if 'nodes' not in e:return xy(e['id'])
    return list(LineString(pts(e)).centroid.coords[0])
if __name__=='__main__':
    print(len(nodes),len(ways))
    for i,w in sorted(ways.items(),key=lambda it:mid(it[1])[1]):
        t=info(w);n=name(w);x,z=mid(w)
        if len(sys.argv)>1:
            if ('building' in t or 'building:part' in t or 'amenity' in t or 'public_transport' in t) and n and abs(x)<300 and -130<z<1380:
                print(i,round(x),round(z),n,t.get('building'),t.get('height'),t.get('building:levels'))
        elif t.get('highway') in ['primary','trunk','primary_link','trunk_link','busway'] and abs(x)<110:
            a,b=pts(w)[0],pts(w)[-1]
            print(i,n,t['highway'],t.get('lanes'),t.get('oneway'),t.get('busway'),[round(v) for v in a],[round(v) for v in b])
