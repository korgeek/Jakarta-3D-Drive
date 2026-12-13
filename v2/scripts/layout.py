import json,csv,os
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
ink='#132735'; teal='#087461'; steel='#4b6272'; light='#eef2f1'; white='#ffffff'
def font(n,bold=False,mono=False):
 if mono:return ImageFont.truetype('/System/Library/Fonts/Menlo.ttc',n)
 return ImageFont.truetype('/System/Library/Fonts/AppleSDGothicNeo.ttc',n,index=2 if bold else 0)
def write(im,x,y,s,n=23,color=ink,bold=False,mono=False):
 ImageDraw.Draw(im).text((x,y),str(s),font=font(n,bold,mono),fill=color,anchor='lt')
def wrap(im,x,y,s,w,n=23,color=ink):
 lines=[];cur=''
 for word in s.split():
  if font(n).getlength(cur+' '+word)>w:
   lines.append(cur);cur=word
  else:cur=(cur+' '+word).strip()
 lines.append(cur)
 for i,line in enumerate(lines):write(im,x,y+i*(n+11),line,n,color)
 return y+len(lines)*(n+11)
def box(im,x,y,w,h,col):
 ImageDraw.Draw(im).rectangle([x,y,x+w-1,y+h-1],fill=col)
def title(im,tag,s,caption):
 box(im,0,0,im.width,141,ink)
 write(im,47,25,tag,19,'#8ee0c5',True)
 write(im,45,62,s,43,white,True)
 write(im,im.width-48-font(21,False,True).getlength(caption),77,caption,21,'#dfedec',mono=True)
def paste(im,p,x,y,w,h):
 if not isinstance(p,Image.Image):p=Image.open(p)
 im.paste(p.resize((w,h),Image.Resampling.LANCZOS),(x,y))
