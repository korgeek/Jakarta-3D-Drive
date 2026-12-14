# Sources and reuse · 출처와 재사용 안내

The public project includes procedural models, processed scene inputs and rendered examples. Source photos and raw map downloads stay outside the repository. Street imagery © Grab and KartaView Contributors under [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/). The derived map database uses [ODbL 1.0](https://opendatacommons.org/licenses/odbl/1-0/) with credit to [OpenStreetMap contributors](https://www.openstreetmap.org/copyright) and Overture Maps Foundation. V2 street renders are credited under CC BY-SA 4.0. Those data terms do not assign a license to the project code.

## 촬영 자료와 지도

거리 사진과 이를 보정·크롭한 비교표, 사진에서 유도한 공간 정보에는 **© Grab and KartaView Contributors**를 표시한다. [KartaView 이용 조건](https://kartaview.org/terms)과 [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/)을 따른다. 이 작업에서 사진을 조정한 부분은 해상도 표준화, 방사 왜곡 보정, 상하 크롭, 투영 오차 표시와 비교용 배치다. 주행 결과의 공간 구성을 사진과 대조했으며, 출처 표기와 동일조건변경허락을 유지할 수 있도록 주간·우천·크리스마스 영상, 미리보기, 스틸과 지점 비교표에도 해당 정보를 붙였다. 소스 코드, 지리 데이터베이스, 상표와 타사 참고 문헌은 별도다.

- [북행 기록 2352686](https://kartaview.org/details/2352686/204)은 2020년 6월 7일의 간헐 촬영이다. 북행 사진 31장을 사용했다. 이 중 204번부터 251번까지 29장을 비교표에 실었다. 마지막 두 장도 위치 추정에 사용했다.
- [보조 기록 2421890](https://kartaview.org/details/2421890/81)은 2020년 6월 19일의 39장이다. [2024년 파노라마 2503986681](https://api.kartaview.org/2.0/photo/2503986681)에서 UOB 앞 자전거 차로, 맞은편 곡면, 가로수와 정류장 주변을 교차 확인했다. 파노라마는 SfM 입력에서 제외했다.
- [© OpenStreetMap contributors](https://www.openstreetmap.org/copyright)와 [Open Database License 1.0](https://opendatacommons.org/licenses/odbl/1-0/). 지도에서 만든 건축물과 도로의 파생 데이터베이스는 같은 ODbL 조건으로 제공한다. scripts/public_data.sh에 수집 영역 5개를, scripts/route.py에 사용한 도로의 way 번호와 순서를 남겼다. [분수대 영역](https://www.openstreetmap.org/way/48128485)과 [기념물 위치](https://www.openstreetmap.org/node/318076752)도 별도로 확인했다.
- [Overture Maps Foundation](https://docs.overturemaps.org/attribution/)의 [Buildings](https://docs.overturemaps.org/guides/buildings/) 2026-11-18.0을 같은 좌표계로 변환해 대조했다. 매칭된 1,468건의 sources에는 OpenStreetMap이 기록되어 있다. 새 건물을 임의로 추가하거나 두 데이터셋의 합치를 독립적인 측량 검증으로 간주하지 않았다. [각 건물의 지도 URL과 Overture 식별자](data/buildings.json)를 따라갈 수 있다.
- 원본 주행 MP4는 제공되지 않았다. Google Maps, Google Street View 영상이나 비공개 파노라마, 제조사의 독점 메시를 추출하지 않았다. 실제 촬영 프레임이나 사진을 장면 배경, 반사맵 또는 텍스처로 사용하지 않았다.

## 건물과 거리의 시점

- [KPF의 Autograph Tower 소개](https://www.kpf.com/news/jakartas-first-supertall-kpf-designed-autograph-tower-tops-out), [KPF 설계 자료](https://s3.amazonaws.com/kpf.com/20210331_KPF_Thamrin-Nine-Topping-Out.pdf), [Thamrin Nine](https://www.thamrinnine.com/building). 적층 형태, 스카이 박스와 타워의 상대 규모를 정할 때 참고했다. OSM의 Luminary 높이 태그 300m와 작업값 304m가 다르다. 양쪽 최상부는 주행 화각 밖으로 나가는 경우가 많다.
- [ANTARA의 Tosari 재개통 보도](https://www.antaranews.com/berita/3325854/pt-transjakarta-kembali-operasikan-halte-tosari-usai-direvitalisasi)와 [Beritajakarta의 구 정류장 철거 보도](https://www.beritajakarta.id/read/148779/transjakarta-bongkar-halte-tosari-lama-dan-bnn)를 반영했다. 2020년 사진의 단층 시설과 장면의 복층 건물이 다르다.
- 광장 동쪽은 [옛 건물의 2026년 2월 보도 사진](https://news.detik.com/foto-news/d-8348491/penampakan-bekas-gedung-kedubes-inggris-yang-akan-dibangun-kantor-mui-40-lantai) 및 [지도 외곽선](https://www.openstreetmap.org/way/481919574)을 참고한 저층 근사다. 계획 단계의 신축 고층동은 넣지 않았다.
- 기타 호텔·사무실·상가의 형태는 위의 두 사진 기록과 개별 지도 도형을 함께 봤다. 외벽의 모든 창 간격, 지하철 출입구 형태, 간판 임차인, 분사 압력, 인도 가구 위치가 검증된 것은 아니다.

## 차량과 시각 자료

[차량별 사양, 추정값, 참고 URL](data/vehicles.json), [입력과 메시 치수](data/specs.csv), [정점 검사](../docs/data/measurements.csv)를 함께 읽는다. 제닉스와 벨파이어의 기준 치수는 [제작 지침](../prompts/02-jakarta-reconstruction.md)에도 명시되었다. 앞뒤 오버행 배분과 윤거, 트림별 타이어·지상고·그릴은 미확인 항목이 있다. 안내 링크는 참고 대상이며 모든 연식의 원본 PDF를 로컬에 확보했다는 의미가 아니다.

|차량|검토 자료|
|---|---|
|Innova Zenix V|[Toyota-Astra](https://www.toyota.astra.co.id/product/kijang-innova-zenix), [인도네시아 카탈로그 사본](https://autocatalogarchive.com/wp-content/uploads/2022/11/Toyota-Innova-Zenix-2023-ID.pdf), [OTOPLUS 시승기](https://www.otoplus-online.com/post/toyota-kijang-innova-zenix-sempurna-tunggu-dulu-simak-hasil-test-drive-kami)의 G 트림 정후면 사진에서 후미등과 범퍼의 비율을 참고했다. V 트림 고유의 장식은 미확인이다.|
|Vellfire, Alphard|[Vellfire HEV](https://www.toyota.astra.co.id/product/vellfire-hev), [Alphard](https://www.toyota.astra.co.id/sites/default/files/2023-08/brochures/LEAFLET%20ALPHARD%202023_compressed.pdf), [2024 비교 자료](https://www.toyotaintercom.com/assets/brosur/Leaflet_All_New_Alphard_Vellfire_-_24-04-2024_compressed1.pdf)|
|Avanza, 택시|[Toyota-Astra의 차체 치수 설명](https://www.toyota.astra.co.id/corporate-information/news-promo/read/pahami-dimensi-toyota-avanza-untuk-kenyamanan-berkendara), [Bluebird 차량 안내](https://info.bluebirdgroup.com/product/taxi-service?lang=id). Transmover의 대용으로 Avanza G 계열 모델을 사용했다.|
|Innova Reborn V|[Innova](https://www.toyota.astra.co.id/product/kijang-innova), [계열 카탈로그](https://www.toyota.astra.co.id/sites/default/files/2022-02/brochures/catalog%20Venturer%20230222.pdf). Venturer와 V의 트림 차이에 주의한다.|
|Brio Satya E|[Honda Indonesia](https://www.honda-indonesia.com/brochures/35/download)|
|Vario 160|[Astra Motor](https://www.astramotor-honda.com/vario-160/), [160 브로슈어](https://ik.imagekit.io/zlt25mb52fx/ahmcdn/uploads/download/fa-e-brochure-vario-160-9-16-mock-up-01-lowres-18062025-015136.pdf). 이전 125 관련 캐시는 사양 근거에서 제외했다.|
|TransJakarta|KartaView 2352686의 234~235번 사진에 보이는 파란 계열 차량, 12m급 가정|
|Veloz Q|[2022 카탈로그 사본](https://toyotamobile.id/wp-content/uploads/2023/02/Catalog-Veloz.pdf), [현지 사양 기사](https://tirto.id/spesifikasi-dan-harga-all-new-veloz-2022-terbaru-di-indonesia-glw3)|
|Fortuner GR Sport|[Toyota-Astra 카탈로그](https://www.toyota.astra.co.id/sites/default/files/2024-09/brochures/Catalog%20-%20New%20Fortuner%20GR%20Sport_compressed_0.pdf)|

[후보 사진 목록](data/vehicle_views.json) 중 로컬에서 실제 대조한 Commons 사진은 Toyota_Avanza_0, 45, 47 및 Toyota_Alphard_60, Honda_Vario_7이다. 나머지 후보에는 요청 제한으로 받지 못한 파일이 포함되어 있다. 사진 저작자와 이용 범위는 각각의 파일 페이지에 있고 사진을 결과물에 복제하지 않았다. [Sketchfab의 제닉스 후보](https://sketchfab.com/3d-models/toyota-kijang-innova-zenix-2023-highpoly-c8e1bbc9292b4e198dba839c32f02fa9)처럼 배포 가능하고 내려받을 수 있는 파일을 확인하지 못한 자산은 사용하지 않았다. 제조사와 운영사 명칭은 모델 식별을 위한 것이며 상표권과 제휴를 주장하지 않는다.

## 구현

Apple의 [metal-cpp](https://github.com/apple/metal-cpp) 헤더와 원래 LICENSE.txt를 소스 배포본에 포함한다. [OpenCV Zoo YOLOX](https://github.com/opencv/opencv_zoo/tree/main/models/object_detection_yolox)는 오프라인 검출에 사용했으며 가중치는 포함하지 않는다. [COLMAP](https://colmap.github.io/)의 pycolmap, OpenCV, NumPy, SciPy, Shapely, pyproj와 Pillow 등 분석 의존성은 requirements.txt에 기록했다. FFmpeg와 VideoToolbox는 사용자 시스템의 실행 파일과 프레임워크를 호출한다. 음향은 src/sound.cpp에서 합성한다. 프로젝트 소스 코드의 라이선스는 별도로 지정되지 않았다.
