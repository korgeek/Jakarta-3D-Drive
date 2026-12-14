# Jakarta 3D Drive

[English](README.md) · **한국어**

**Astra 6.3에 Jakarta 주행 영상 하나를 부탁했다가 3D 렌더러까지 만들었습니다.**

파란 택시가 지나가고 토사리 정류장 너머로 분수가 보입니다. Jakarta 도심의 같은 854m를 낮과 비 오는 밤에 달리고, 마지막에는 눈이 소복이 쌓인 크리스마스를 상상했습니다. 세 편 모두 **기본 M4 Mac mini, 메모리 16GB**에서 렌더링했습니다.

![토사리를 지나는 동안 주간에서 비 오는 밤, 크리스마스 설경으로 바뀌는 주행 장면](docs/images/v2-weather.webp)

**[본편 다운로드](https://github.com/korgeek/Jakarta-3D-Drive/releases/tag/v2.1.0)** · 편당 57초 · 1080p · 30fps

[주간](https://github.com/korgeek/Jakarta-3D-Drive/releases/download/v2.1.0/Jakarta-1080p.mp4) · [비 오는 밤](https://github.com/korgeek/Jakarta-3D-Drive/releases/download/v2.1.0/Jakarta-Rain-1080p.mp4) · [눈 내리는 크리스마스](https://github.com/korgeek/Jakarta-3D-Drive/releases/download/v2.1.0/Jakarta-Christmas-1080p.mp4)

[실행하기](#실행하기) · [버전 비교](#버전-비교) · [에셋 위치](#에셋-위치) · [제작 프롬프트](prompts/README.md) · [본편 렌더링](#본편-렌더링)

## 영상 하나에서 시작한 이유

처음 목표는 30초짜리 주행 영상을 Mac에서 직접 렌더링하는 것이었습니다. V1에서 주황색 쿠페가 조명 켜진 육교를 통과하는 장면은 마음에 들었습니다. 그런데 도시 이름을 가리면 어디인지 알아보기 어려웠습니다.

V2에서는 질문을 바꿨습니다. **평소 이 길을 운전하는 사람이 차종과 버스 정류장, 건물만 보고도 Jakarta를 알아볼 수 있을까?**

Astra 6.3과 함께 여러 차례 C++ 모델 생성 코드와 Metal 셰이더를 수정했습니다. 경로를 854m로 좁히고 거리 사진과 건물 배치를 대조했습니다. 차량마다 옆유리와 후미등, 휠과 실내를 다르게 만들었습니다. 주간 영상을 완성한 뒤에는 같은 카메라와 교통 흐름을 유지하고 야간 조명과 젖은 노면, 와이퍼와 소리를 추가했습니다. 크리스마스에는 차 지붕과 보도에 눈을 쌓고 도로 위에 전구를 걸었습니다. 차 안에서 들리는 종소리 선율도 직접 만들었습니다.

[처음 사용한 두 지침과 후속 요청](prompts/README.md)에서 목표가 바뀐 과정을 확인할 수 있습니다. 저장소에는 직접 작성한 3D 에셋 생성 코드, 렌더러와 가공한 지도 데이터가 들어 있습니다. 실행할 때 AI 계정이나 API 키가 필요하지 않습니다.

## 실행하기

하드웨어 레이 트레이싱을 지원하는 Apple Silicon Mac과 Apple Command Line Tools, FFmpeg, FFprobe가 필요합니다. Metal-cpp 헤더는 포함했습니다. 도구 설치 후에는 오프라인으로 실행할 수 있습니다.

```sh
git clone https://github.com/korgeek/Jakarta-3D-Drive.git
cd Jakarta-3D-Drive
bash test.sh
```

두 버전을 컴파일하고 픽셀당 12개 표본으로 960×540 PNG 네 장을 만듭니다. 이미지가 정상적으로 열리는지, V2의 세 장면이 서로 다른지도 검사합니다.

|결과 파일|장면|
|---|---|
|`v1/build/samples/sudirman.png`|육교를 통과하는 쿠페|
|`v2/build/samples/day.png`|토사리 정류장에 접근하는 38.5초의 주간 장면|
|`v2/build/samples/rain.png`|같은 위치와 시각의 비 오는 밤|
|`v2/build/samples/snow.png`|차 지붕에 쌓인 눈과 타이어 자국, 정류장 옆 트리|

<details>
<summary>처음 설치할 때 확인할 사항</summary>

- Apple 도구가 없으면 `xcode-select --install`을 실행합니다. `xcrun --find clang++`로 컴파일러 위치를 확인합니다.
- Homebrew를 사용한다면 `brew install ffmpeg`로 FFmpeg와 FFprobe를 설치합니다. 본편 제작에는 Python 3과 VideoToolbox 인코더가 포함된 FFmpeg가 필요합니다.
- 터미널에서 `uname -m`의 결과가 `arm64`인지 확인합니다. 렌더러는 시작할 때 Metal 광선 추적 지원 여부를 검사합니다.
- `cd v2 && scripts/check_environment.sh`로 장치 정보를 확인할 수 있습니다. 진단 로그를 공유할 때는 개인 경로를 가려 주세요.

</details>

## 버전 비교

|구분|[V1 · Sudirman](v1/README.md)|[V2 · Dukuh Atas → Bundaran HI](v2/README.md)|
|---|---|---|
|도로|수디르만 대로에서 영감을 받은 가상 구간|지도와 사진으로 추정한 북행 854m|
|시점|쿠페를 따라가는 외부 카메라 5개 장면|오른쪽 운전석에서 연속 주행 후 기념물 쪽으로 시선 이동|
|차량|쿠페, 세단, SUV, 버스, 스쿠터|승용차 8종, Vario 계열 스쿠터와 TransJakarta 계열 버스|
|날씨|비가 그친 노을 무렵|같은 경로의 주간, 비 오는 밤, 눈 내리는 크리스마스|
|출력|30초, 900프레임, 4K HEVC와 1080p H.264|편당 57초, 1,710프레임, 네이티브 1080p H.264|

### V1 · 조명이 켜진 육교

![주황색 쿠페와 노을에 물든 Sudirman](docs/images/v1-sudirman.jpg)

### V2 · 같은 경로, 세 가지 날씨

**6.5초**에는 탐린의 파란 택시, **38.5초**에는 토사리 정류장 옆 검은 차, **55.5초**에는 셀라맛 다탕 기념물이 보입니다. 각 행은 세 본편의 같은 프레임을 뽑아 놓은 것입니다.

| 주간 | 비 오는 밤 | 눈 내리는 크리스마스 |
| :--- | :--- | :--- |
| ![Thamrin · 주간 · 6.5초](docs/images/v2-thamrin-day.jpg) | ![Thamrin · 비 오는 밤 · 6.5초](docs/images/v2-thamrin-rain.jpg) | ![Thamrin · 눈 내리는 크리스마스 · 6.5초](docs/images/v2-thamrin-snow.jpg) |
| ![Tosari · 주간 · 38.5초](docs/images/v2-tosari-day.jpg) | ![Tosari · 비 오는 밤 · 38.5초](docs/images/v2-tosari-rain.jpg) | ![Tosari · 눈 내리는 크리스마스 · 38.5초](docs/images/v2-tosari-snow.jpg) |
| ![Bundaran HI · 주간 · 55.5초](docs/images/v2-bundaran-day.jpg) | ![Bundaran HI · 비 오는 밤 · 55.5초](docs/images/v2-bundaran-rain.jpg) | ![Bundaran HI · 눈 내리는 크리스마스 · 55.5초](docs/images/v2-bundaran-snow.jpg) |

실제 주행 동영상이 없어 공개 거리 사진 70장과 지도를 이용해 위치를 추정했습니다. 건물 높이와 외장, 마지막 카메라 회전에는 추정이 들어갔습니다. 교통 흐름과 소리는 합성했습니다. [경로 지도](docs/data/route.png)와 [29개 지점 대조 결과](docs/data/checkpoints.csv)에서 검토한 내용을 볼 수 있습니다.

## 에셋 위치

대부분의 3D 에셋은 실행할 때 삼각형 메시를 만드는 **C++ 함수**입니다. 예를 들어 `coaches.hpp`에서 차체 단면을 수정한 뒤 아래 차량 보기 명령으로 확인할 수 있습니다. 외부 모델 다운로드나 3D 편집기는 필요하지 않습니다.

|이노바 제닉스 · 0|바리오 160 · 6|트랜스자카르타 · 7|
|:---:|:---:|:---:|
|![제닉스 후면](docs/images/v2-zenix.jpg)|![스쿠터와 운전자](docs/images/v2-vario.jpg)|![시내버스](docs/images/v2-bus.jpg)|

|대상|소스와 데이터|
|---|---|
|V1 쿠페, 바퀴, 버스, 오토바이|[traffic.hpp](v1/src/traffic.hpp)|
|V1 건물, 육교, 야자수, 카메라|[city.hpp](v1/src/city.hpp) · [geometry.hpp](v1/src/geometry.hpp)|
|V2 차체, 시트, 제원|[차량 목록](v2/data/vehicles.json) · [coaches.hpp](v2/src/coaches.hpp) · [seating.inc](v2/src/seating.inc) · [치수 검사](docs/data/measurements.csv)|
|스쿠터와 운전자, 버스, 보행자|[vario.hpp](v2/src/vario.hpp) · [transit.hpp](v2/src/transit.hpp) · [cyclists.hpp](v2/src/cyclists.hpp)|
|고층 건물, 호텔, 상가|[랜드마크](v2/data/landmarks.json) · [architecture.hpp](v2/src/architecture.hpp) · [podium.hpp](v2/src/podium.hpp)|
|도로, 가로수, 정류장, 기념물과 분수|[streets.hpp](v2/src/streets.hpp) · [garden.hpp](v2/src/garden.hpp) · [island.hpp](v2/src/island.hpp)|
|경로, 운전석 시점과 교통|[지도](v2/data/route.geojson) · [path.hpp](v2/src/path.hpp) · [traffic.hpp](v2/src/traffic.hpp)|
|가로등, 야간 조명, 비와 와이퍼|[lighting.hpp](v2/src/lighting.hpp) · [evening.inc](v2/src/evening.inc) · [weather.inc](v2/src/weather.inc)|
|크리스마스트리, 전구, 눈더미와 종소리|[winter.hpp](v2/src/winter.hpp) · [chimes.inc](v2/src/chimes.inc)|
|음악과 차내 소리|[V1 음악](v1/src/score.cpp) · [V2 소리](v2/src/sound.cpp)|

### 차량 한 대만 렌더링하기

저장소의 최상위 폴더에서 실행합니다. `STUDIO=0`을 [차량 번호](v2/README.md#vehicle-ids)로 바꾸면 같은 각도로 다른 차를 볼 수 있습니다.

```sh
(
  cd v2
  scripts/build.sh build/sudirman
  STUDIO=0 QUALITY=4 scripts/inspect.sh 1280 1 112 1 24 build/studio
)
```

결과는 `v2/build/studio/000.jpg`입니다. 180프레임으로 한 바퀴 도는 장면 중 112번 프레임을 선택했습니다.

## 렌더링 방식

1. **장면 구성** — C++로 차체, 건물, 수목의 메시를 생성합니다. V2는 도로 좌표, 건물 외곽과 주행 시각을 [data](v2/data)에서 읽어 이동하는 물체의 위치와 자세를 갱신합니다.
2. **표면과 반사 계산** — [Metal 렌더러](v2/src/sudirman.cpp)가 화면에 보이는 삼각형을 찾고, [셰이더](v2/src/city.metal)가 해당 표면의 위치와 재질을 복원합니다. 그림자와 주변광 가림, 유리와 반사에는 광선 추적을 사용합니다.
3. **노출과 날씨 표현** — 셔터가 열려 있는 동안 차량과 카메라의 위치를 여러 번 계산해 빛을 누적합니다. 우천 장면은 공간 안에서 떨어지는 빗방울과 유리에 맺힌 물방울, 와이퍼를 별도로 계산합니다. 겨울에는 눈송이가 물체에 가려지는지 판정하고, 눈더미는 입체로 만들고, 차로를 따라 타이어 자국을 그립니다.
4. **인코딩과 검사** — FFmpeg와 VideoToolbox로 프레임을 압축합니다. V2는 1초씩 저장하고 검사한 뒤 48kHz 스테레오 AAC를 합칩니다. 완성 영상의 재생 속도는 30fps이며 렌더링은 오프라인으로 진행합니다. MetalFX는 비교 시험용이며 본편은 원래 해상도에서 렌더링했습니다.

## 본편 렌더링

최상위 폴더에서 원하는 명령을 하나씩 실행하세요. V2 예시는 처음 확인하기 좋은 픽셀당 24표본입니다. 스크린샷 제작 당시의 표본 수로 실행하려면 [V2 제작 설정](v2/README.md#production-settings)을 참고하세요.

```sh
(cd v1 && caffeinate -i scripts/render_final.sh)
(cd v2 && SPP=24 caffeinate -i scripts/render_final.sh day)
(cd v2 && SPP=24 caffeinate -i scripts/render_final.sh rain)
(cd v2 && SPP=24 caffeinate -i scripts/render_final.sh snow)
```

영상은 `v1/output/`과 `v2/output/`에 저장합니다. 다시 실행하면 이름이 같은 완성본이 갱신됩니다.

### 기본 M4에서 측정한 시간

|본편|픽셀당 표본|소요 시간|
|---|---:|---:|
|[V2 주간](v2/data/production-day.csv)|132~248|2시간 31분 57초|
|[V2 비 오는 밤](v2/data/production-rain.csv)|232~352|3시간 7분 50초|
|[V2 크리스마스](v2/data/production-snow.csv)|228~352|3시간 22분 57초|

각각 57초짜리 영상 한 편을 렌더링하고 인코딩과 검증을 마치기까지 걸린 시간입니다. 자료 조사와 모델링, 시험 렌더링 시간은 제외했습니다. 기기와 설정에 따라 달라집니다.

## 출처와 라이선스

거리 사진 © Grab and KartaView Contributors, [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/). 지도 [© OpenStreetMap contributors](https://www.openstreetmap.org/copyright), Overture Maps Foundation. [자료 사용 내역](v2/SOURCES.md)과 Apple metal-cpp의 [V1 라이선스](v1/vendor/metal-cpp-main/LICENSE.txt), [V2 라이선스](v2/vendor/metal-cpp-main/LICENSE.txt)를 참고하세요.
