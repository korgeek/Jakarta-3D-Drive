from layout import *
import sys
studies=[
('2022 • AG10','짧은 앞 오버행, 육각 그릴, 꺾이는 벨트라인, 분할형 후미등','후면 비율에 G 트림 사진을 참고했다. V 트림의 펜더와 실내는 추정했다.','Zenix V brochure / Toyota-Astra Motor'),
('2024 • AH40','두 줄 램프, 수평 바 그릴, 슬라이딩 도어와 크롬 계단형 벨트라인','유리 뒤쪽 굴곡과 그릴 깊이가 단순하다. HEV 전용 휠과 라이팅 패턴을 재확인해야 한다.','Toyota-Astra Motor / Vellfire HEV'),
('2023 • AH40','큰 전면 그릴, 분절된 세로 램프, 높은 루프와 뒤 스포일러','벨파이어와 공유한 차체의 C필러와 후면 가니시를 별도로 대조해야 한다.','Toyota-Astra Motor / Alphard catalogue'),
('2021 • W100','짧은 차체와 높은 쿼터 윈도, 바깥으로 넓어지는 하단 그릴','실차에 비해 창 테두리와 범퍼가 단순하다. 택시는 Transmover의 대용으로 이 차체를 썼다.','Toyota-Astra Motor / Avanza G'),
('2020 facelift • AN140','긴 뒤 오버행, 위로 접힌 뒤쪽 옆유리, 세로로 넓은 후미등','측면 캐릭터 라인과 램프 안쪽의 모양은 해석이다.','Toyota-Astra Motor / Innova V'),
('2023 • Satya E','짧은 후면, 낮은 지붕선, 소형 해치백 실루엣','짧은 후면 유리, 헤드램프와 C필러 디테일은 근사치다. 배경용으로 사용했다.','Honda Indonesia / Brio Satya E'),
('2022 • 160 class','스텝스루 발판, 뒷바퀴 코일, 머플러, 두 손과 발의 접점','앞뒤에 같은 지름의 타이어를 썼다. 거울을 포함한 높이는 제원과 직접 비교하기 어렵다. 중거리용이다.','Astra Honda Motor / Vario 160'),
('12 m • rigid body','파란색과 하늘색 띠, 다중 출입문, 노선 표시기와 지붕 냉방 장치','촬영 차량의 차대와 차체 제작사는 확인되지 않았다. 크기는 12m급 버스를 가정했다.','KartaView / photo series 2352686'),
('2021 • Q','연결형 뒤 장식, 격자 그릴, 지붕 레일','Avanza 계열 차체를 바탕으로 구성했다. 후면과 휠은 별도 실측이 필요하다.','Toyota-Astra Motor / Veloz'),
('2024 • GR Sport','높은 지상고, 발판, 굵은 휠 아치와 짧은 램프','SUV의 보닛 형상과 테일게이트 단차가 단순하다.','Toyota-Astra Motor / Fortuner GR Sport')]
folder=Path('output/fleet');folder.mkdir(parents=True,exist_ok=True)
out=[]
for j,v in enumerate(csv.DictReader(open('data/specs.csv'))):
 d=Path(f'build/fleet/{j}')
 if not (d/'4.png').exists():continue
 caption,desc,error,source=studies[j]
 out.append(dict(**v,generation=caption,visual_features=desc,uncertainty=error,specification_reference=source,review='proxy / measured against input, not approved OEM reproduction',registration='KORGEEK'))
 im=Image.new('RGB',(1824,1508),light)
 title(im,'JAKARTA     /     VEHICLE STUDY     '+str(j+1).zfill(2),v['model'],caption)
 for idx,(n,view) in enumerate([(0,'정면'),(1,'측면'),(2,'후면'),(3,'후면 사선')]):
   x=40+(idx%2)*886;y=167+(idx//2)*505
   paste(im,d/f'{n}.png',x,y,856,481)
   box(im,x,y,148,43,ink);write(im,x+17,y+10,view,20,white,True)
 box(im,40,1184,1744,272,white)
 write(im,67,1209,'입력 제원  /  mm',22,teal,True)
 write(im,335,1208,'L   %s       W   %s       H   %s       WB   %s       Ø   %s'%(v['length_mm'],v['width_mm'],v['height_mm'],v['wb_mm'],v['diameter_mm']),23,ink,False,True)
 write(im,67,1260,'렌더 메시  /  mm',22,teal,True)
 write(im,335,1260,f"차체 길이  {v['body_z_mm']}     거울 포함 너비  {v['span_including_mirrors_mm']}     최고점  {v['roof_mm']}     삼각형  {int(v['triangles_with_wheels']):,}개",24,ink)
 write(im,67,1315,'확인한 특징',22,teal,True)
 write(im,335,1315,desc,24)
 write(im,67,1369,'남은 차이',22,teal,True)
 wrap(im,335,1369,error,1410,23,steel)
 write(im,43,1471,'FORM STUDY    /    '+source+'    •    Dimensions are model inputs. Independent validation pending.',17,steel)
 im.save(folder/f'{j}.jpg',quality=94,subsampling=0)
json.dump(out,open('data/vehicles.json','w'),ensure_ascii=False,indent=2)
print('sheets',len(out))
from specimen import update
if Path('reports/measurements.csv').exists():update()
