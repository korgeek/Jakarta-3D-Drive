import json
from pathlib import Path
records=json.load(open('data/buildings.json'))['records']
ranges={
 'The City Tower':(1,9),'UOB Plaza':(1,11),'Autograph Tower':(1,10),'Luminary Tower':(1,11),
 'Thamrin Plaza':(6,13),'Halte Tosari':(11,20),'Halte Bundaran HI':(22,29),
 'Menara BCA':(5,17),'Grand Indonesia East':(8,18),'Hotel Indonesia Kempinski':(16,25),
 'Mandarin Oriental':(4,21),'Mandarin podium':(14,21),'Deutsche Bank':(20,29),
 'Deutsche Bank podium':(20,29),'Grand Hyatt Jakarta':(8,27),'Plaza Indonesia':(16,29),
 'Wisma Nusantara':(5,29),'Pullman Jakarta Indonesia':(21,29),'The Plaza':(9,29)}
res=[]
for a in records:
 if 'podium' not in a:continue
 n=a['label']; a['review_range']=ranges.get(n)
 a['review_range_note']='Suggested checks. Some objects sit beyond the crop or behind other buildings.'
 a['vertical_evidence']='OSM tag matches input' if a['height_tag']==a['height_m'] else 'approximate or alternate height'
 a['model_note']='envelope interpretation from map + photo context, facade details estimated'
 if n in ['Transport Hub','Sudirman KRL']: a['model_note']='behind or lateral to departing driver. Approximate station massing only'
 if n in ['Autograph Tower','Luminary Tower']:a['architecture_source']='https://www.thamrinnine.com/building'
 if n=='Halte Tosari':a['architecture_source']='https://www.antaranews.com/berita/3325854/pt-transjakarta-kembali-operasikan-halte-tosari-usai-direvitalisasi'
 res.append(a)
Path('data/landmarks.json').write_text(json.dumps(res,indent=1,ensure_ascii=False))
print(len(res),'records')
