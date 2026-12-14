"""No third-party Python library is needed for the movie and sheet integrity checks."""
import json,subprocess,hashlib,sys,statistics
from pathlib import Path
def run(*cmd):return subprocess.check_output([str(x) for x in cmd])
def inspect(f):
 doc=json.loads(run('ffprobe','-v','error','-show_streams','-show_format','-of','json',f))
 v=next(s for s in doc['streams'] if s['codec_type']=='video')
 a=next((s for s in doc['streams'] if s['codec_type']=='audio'),None)
 fleet=f.parent.name=='fleet'

 w,h=(1280,720) if fleet else (1920,1080)
 assert (v['width'],v['height'])==(w,h),f
 assert v['r_frame_rate']=='30/1' and v['avg_frame_rate']=='30/1',(f,v['avg_frame_rate'])
 assert v['codec_name']=="h264",f

 n=180 if fleet else 1710
 assert int(v['nb_frames'])==n and abs(float(v['duration'])-n/30)<.0001
 if not fleet:
  assert v['pix_fmt']=='yuv420p'
  assert a['codec_name']=='aac' and int(a['sample_rate'])==48000 and int(a['channels'])==2
  assert abs(float(a['duration'])-n/30)<.045,(f,a['duration'])
  assert 'KartaView' in doc['format']['tags'].get('comment',''),f
  run('ffmpeg','-v','error','-xerror','-i',f,'-map','0:a:0','-f','null','-')
 times=[float(p['pts_time']) for p in json.loads(run('ffprobe','-v','error','-select_streams','v:0','-show_entries','packet=pts_time','-of','json',f))['packets']]
 assert len(times)==n and max(abs(i/30-t) for i,t in enumerate(sorted(times)))<.00001,(f,'PTS')
 raw=run('ffmpeg','-v','error','-xerror','-i',f,'-map','0:v:0','-vf','scale=64:36,format=gray','-fps_mode','passthrough','-f','rawvideo','-')
 sz=64*36
 assert len(raw)==sz*n,(f,len(raw))
 imgs=[raw[k:k+sz] for k in range(0,len(raw),sz)]
 levels=[sum(i)/sz for i in imgs];errors=[sum(abs(x-y) for x,y in zip(i,j))/sz for i,j in zip(imgs,imgs[1:])]
 assert min(levels)>4 and max(levels)<251
 d=dict(file=str(f),bytes=f.stat().st_size,duration_s=float(v['duration']),codec=v['codec_name'],pix_fmt=v['pix_fmt'],dimensions=[w,h],fps=30,decoded_frames=n,presentation_timestamps='continuous',sound_s=float(a['duration']) if a else None,luma_range=[min(levels),max(levels)],frozen_pairs=errors.count(0.),largest_step_frame=errors.index(max(errors))+1,median_step=statistics.median(errors),max_step=max(errors),sha256=hashlib.sha256(f.read_bytes()).hexdigest())
 print(d['file'],d['codec'],d['decoded_frames'],d['duration_s'],'duplicate neighbors',d['frozen_pairs'],'maximum at',d['largest_step_frame'],flush=True)
 return d
def registration():
 fleet=json.load(open('data/vehicles.json'))
 assert len(fleet)==10 and {r['registration'] for r in fleet}=={'KORGEEK'}
 atlas=Path('src/atlas.hpp').read_text().split('line[]={')[1].split('};')[0]
 labels=json.loads('['+atlas+']')
 assert len(labels)==48 and all(labels[i]=='KORGEEK' for i in [0,1,*range(22,30),42,*range(44,48)])
 print('registration entries verified')
registration()
if '--single' in sys.argv:
 f=Path(sys.argv[2]);r=inspect(f)
 r['file']=sys.argv[4]
 Path(sys.argv[3]).write_text(json.dumps(r,indent=1))
 sys.exit(0)
out=Path('output')
movies_only='--with-studies' not in sys.argv
videos=[out/(s+'.mp4') for s in ['Jakarta-1080p','Jakarta-Rain-1080p','Jakarta-Christmas-1080p']]
if not movies_only:
 videos.extend(out/'fleet'/f'{k}.mp4' for k in range(10))
if '--review' in sys.argv:
 movies_only=True;videos=[out/'Jakarta-review-1080p.mp4']
results=[inspect(f) for f in videos]
checksums = [(v['sha256'], v['file']) for v in results]
for folder,suffix,n in [('fleet','jpg',10),('stills','jpg',10),('stills','png',10)]:
 if movies_only:continue
 a=list((out/folder).glob('*.'+suffix));assert len(a)==n,(folder,len(a))
 for f in sorted(a):
  checksums.append((hashlib.sha256(f.read_bytes()).hexdigest(),str(f)))
  run('ffmpeg','-v','error','-xerror','-i',f,'-frames:v','1','-f','null','-')
  if suffix=='png':
   v=run('ffprobe','-v','error','-show_entries','stream=width,height,pix_fmt','-of','csv=p=0',f).decode()
   assert v.strip()=='3840,2160,rgb48be',(f,v)
 print(folder,suffix,len(a),'decoded')
Path('reports/validation.json').write_text(json.dumps(results,indent=1))
if '--review' not in sys.argv:
 Path('reports/SHA256SUMS').write_text(''.join(f'{sha}  {name}\n' for sha,name in checksums))
