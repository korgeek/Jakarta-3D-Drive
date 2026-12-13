"""Independent stream/timestamp and decoded frame checks for the two masters."""
from pathlib import Path
import json
import hashlib
import subprocess
import statistics
import sys

def probe(path, *flags):
    return json.loads(subprocess.check_output(['ffprobe','-v','error',*flags,'-of','json',str(path)]))

def check(condition, message):
    if not condition:
        raise RuntimeError(message)

def examine(path, codec, width, height, pix, count=900):
    info = probe(path,'-show_format','-show_streams')
    v, a = info['streams']
    check((v['codec_name'],v['width'],v['height'],v['pix_fmt']) == (codec,width,height,pix), 'video format mismatch')
    check(all(v[k]=='bt709' for k in ['color_primaries','color_transfer','color_space']), 'BT.709 signaling')
    check(v['r_frame_rate']==v['avg_frame_rate']=='30/1' and int(v['nb_frames'])==count,'fps or count mismatch')
    check(a['codec_name']=='aac' and a['channels']==2 and int(a['sample_rate'])==48000,'audio format')
    for s in (v,a,info['format']):
        check(abs(float(s['duration'])-count/30)<.001 and abs(float(s['start_time']))<.001, 'duration or start time mismatch')
    pts = sorted(float(x['pts_time']) for x in probe(path,'-select_streams','v:0','-show_entries','packet=pts_time')['packets'])
    check(len(pts)==count and max(abs(t-i/30) for i,t in enumerate(pts))<.00001,'video presentation timestamps')
    # Decode all frames, measuring luma on a common grid independent of delivery resolution.
    ff=['ffmpeg','-v','error','-nostdin','-xerror','-i',str(path)]
    p=subprocess.Popen(ff+['-map','0:v','-vf','scale=160:90:flags=area,format=gray','-fps_mode','passthrough','-f','rawvideo','-'],stdout=subprocess.PIPE)
    history=[]
    for i in range(count):
        data=p.stdout.read(160*90)
        check(len(data)==14400, f'decode failed at {i}')
        history.append(data)
    check(not p.stdout.read(1) and p.wait()==0,'frame overflow or decoder error')
    means=[sum(buf)/14400 for buf in history]
    check(min(means[:count-33])>15,'unexpected blackout')
    check(max(means)<243, 'unexpected white frame')
    duplicates=[i for i in range(1,count-4) if history[i]==history[i-1]]
    check(not duplicates,f'duplicate frames {duplicates}')
    mad=[(sum(abs(x-y) for x,y in zip(prev,now))/14400, i) for i,(prev,now) in enumerate(zip(history,history[1:]),1)]
    cuts={180,360,510,660}
    largest=sorted([(round(val,3),i) for val,i in mad if i not in cuts],reverse=True)[:6]
    subprocess.run(ff+['-map','0:a','-f','null','-'],check=True)
    with path.open('rb') as source:
        digest=hashlib.sha256()
        for block in iter(lambda:source.read(1024*1024),b''):
            digest.update(block)
    result=dict(file=str(path),bytes=path.stat().st_size,sha256=digest.hexdigest(),
        video={k:v[k] for k in ('codec_name','profile','width','height','pix_fmt','avg_frame_rate','nb_frames','duration','bit_rate','color_space','color_transfer','color_primaries')},
        audio={k:a[k] for k in ('codec_name','channels','sample_rate','duration','bit_rate')},
        decoded_frames=count,unique_pts=len(set(pts)),adjacent_duplicates_before_fade=duplicates,
        mean_luma=round(statistics.mean(means),3),last_frame_luma=round(means[-1],3),
        largest_noncut_frame_differences=largest,full_audio_decode='pass')
    print(json.dumps(result,indent=2),flush=True)
    return result

if __name__=='__main__':
    if len(sys.argv)>1:
        examine(Path(sys.argv[1]),'hevc',3840,2160,'yuv420p10le',180)
    else:
        outputs=[examine(Path('output/Sudirman-4K.mp4'),'hevc',3840,2160,'yuv420p10le'),
                 examine(Path('output/Sudirman-1080p.mp4'),'h264',1920,1080,'yuv420p')]
        Path('reports/validation.json').write_text(json.dumps(outputs,indent=2)+'\n')
        Path('reports/SHA256SUMS').write_text(''.join(x['sha256']+'  '+x['file']+'\n' for x in outputs))
