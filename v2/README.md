# V2 · Dukuh Atas to Bundaran HI

[English overview](../README.md) · [한국어 안내](../README.ko.md) · [V1 short film](../v1/README.md) · [Sources](SOURCES.md)

| Daylight | Rain at night | Christmas snow |
| :--- | :--- | :--- |
| ![Tosari · Daylight · 38.5 s](../docs/images/v2-tosari-day.jpg) | ![Tosari · Rain at night · 38.5 s](../docs/images/v2-tosari-rain.jpg) | ![Tosari · Christmas snow · 38.5 s](../docs/images/v2-tosari-snow.jpg) |

V2 follows a right-hand-drive vehicle north for approximately 854 m. The camera turns toward the Selamat Datang Monument as it reaches the circle. All three variants share the same 1,710 camera times and traffic functions. [Download the 1080p films](https://github.com/korgeek/Jakarta-3D-Drive/releases/tag/v2.1.0).

## Render one frame

Run these commands from `v2/`. The engine compiles the Metal shader at runtime. A frame render requires the included numeric scene inputs, the Apple toolchain and FFmpeg.

```sh
scripts/build.sh build/sudirman
AFTERNOON=1 VARIANT=day  QUALITY=4 scripts/inspect.sh 1280 1 1155 1 24 build/day
AFTERNOON=1 VARIANT=rain QUALITY=4 scripts/inspect.sh 1280 1 1155 1 24 build/rain
AFTERNOON=1 VARIANT=snow QUALITY=4 scripts/inspect.sh 1280 1 1155 1 24 build/snow
```

Open `build/day/000.jpg`, `build/rain/000.jpg` and `build/snow/000.jpg`. The six arguments are width, number of frames, first frame, frame step, samples per pixel and destination. Use widths divisible by 16. Frame indices are zero-based. Keep `AFTERNOON=1` for all three film settings. Omitting it selects neutral daylight for reference checks.

## Vehicle IDs

| ID | Geometry | ID | Geometry |
| ---: | --- | ---: | --- |
| 0 | Kijang Innova Zenix V | 5 | Brio Satya E |
| 1 | Vellfire 2.5 HEV | 6 | Vario 160 with rider |
| 2 | Alphard 2.5 HEV | 7 | TransJakarta-style 12 m bus |
| 3 | Avanza 1.5 G, also used for taxis | 8 | Veloz Q |
| 4 | Kijang Innova Reborn V | 9 | Fortuner GR Sport |

```sh
STUDIO=6 QUALITY=4 scripts/inspect.sh 1280 4 0 45 24 build/scooter
```

This renders four views at quarter turns. For all ten 6-second rotations, run `scripts/fleet.sh`. The movies go to `output/fleet/`. These vehicles are procedural approximations. See the [model specifications](data/vehicles.json), [geometry measurements](../docs/data/measurements.csv) and [tire and wheel code](src/coaches.hpp). All synthetic V2 plates use KORGEEK.

## Production settings

For fast inspection, start with one frame. For full 57-second movies, the following commands replay the measured production schedules. Each variant takes hours on a base M4. FFmpeg must support H.264 VideoToolbox. Validation uses Python 3.

```sh
SPP=160 SCHEDULE=data/production-day.csv caffeinate -i scripts/render_final.sh day
SPP=232 SCHEDULE=data/production-rain.csv caffeinate -i scripts/render_final.sh rain
SPP=228 SCHEDULE=data/production-snow.csv caffeinate -i scripts/render_final.sh snow
scripts/validate_output.sh
```

| Mode | Movie | Native resolution | Cadence |
| --- | --- | --- | --- |
| Day | `output/Jakarta-1080p.mp4` | 1920×1080 | 30 fps |
| Rain | `output/Jakarta-Rain-1080p.mp4` | 1920×1080 | 30 fps |
| Snow | `output/Jakarta-Christmas-1080p.mp4` | 1920×1080 | 30 fps |

For a lower sample count, omit `SCHEDULE` and specify a positive `SPP`. The renderer reuses verified one-second segments under `build/`. Use a fresh build directory if you change an existing schedule. Repeating a render replaces the corresponding output movie. Completed scenes are validated automatically. Use `scripts/validate_output.sh` after **all three** movies exist to generate `reports/validation.json`, `reports/frames.jpg` and checksums.

## Christmas in Jakarta

The [winter geometry](src/winter.hpp) follows the same road and traffic layout. Fir trees, wreaths, raised banks and garlands are separate meshes. Roof snow follows each vehicle's profile. The [weather shader](src/weather.inc) projects falling flakes through the moving camera and tests scene depth. Dark tracks follow the lane geometry. They approximate compacted snow without accumulating a history of wheel contact. The [bell melody](src/chimes.inc) and tire sounds are synthesized locally.

Run `scripts/check_continuity.sh` to compare vehicle types, positions, headings and dimensions at every frame midpoint. During production the three modes gave identical logs of 135,343 records each. This keeps the comparison aligned even though actual traffic would respond to weather. The snowfall, winter decorations and night lighting are artistic choices.

## Scene inputs

| Files | Role |
| --- | --- |
| [road0.txt](data/road0.txt) through [road3.txt](data/road3.txt), [timing.txt](data/timing.txt) | Sampled carriageways and distance along the route over time |
| [footprints.txt](data/footprints.txt), [buildings.json](data/buildings.json), [landmarks.json](data/landmarks.json) | Render geometry, source records for 1,468 footprints and 24 landmark records |
| [checks.txt](data/checks.txt), [checks.json](data/checks.json) | 29 reference camera positions and viewing directions |
| [track.csv](data/track.csv), [sound.cpp](src/sound.cpp) | Speed history, cabin noise, traffic, rain, wipers and the winter score |
| [route.geojson](data/route.geojson), [map](../docs/data/route.png) | The route in geographic coordinates and a plotted overview |

## Reconstruction limits

The two street photo sequences are from June 2020. A structure-from-motion pass registered 70 images and estimated 11,916 sparse points. The mean reprojection error was 0.678 pixels. This is an internal consistency metric. It cannot establish street-level accuracy in meters. Building footprints, transit infrastructure and facade references come from different years.

The [checkpoint table](../docs/data/checkpoints.csv) describes discrepancies and confidence at each view. The road surface is flat, vehicle spacing is scripted and the final turn is an artistic camera choice. Trim details and rider poses were approximated. The original internal assessment was 77/100 against a target of 90. This is a visual reconstruction for testing, with no survey certification.

## Engine interface

```text
build/sudirman nativeWidth outputWidth firstFrame count spp quality fx [step] [discard]
```

The executable writes raw RGBA to stdout. Use a pipe or the supplied scripts. Mode 0 emits native 8-bit RGBA, modes 1 and 2 evaluate MetalFX spatial and temporal scaling, and mode 3 emits native 16-bit RGBA. `scripts/benchmark.sh` compares these paths. The films use mode 3. Diagnostic logs and intermediate outputs stay local.
