# Jakarta 3D Drive

**English** · [한국어](README.ko.md)

**I asked Astra 6.3 for a 30-second drive through Jakarta. I ended up with a 3D renderer.**

Follow a blue taxi through Jakarta, past the Tosari stop and on to the fountain at Bundaran HI. I rendered the same 854 m in daylight, in heavy rain and under an imagined blanket of Christmas snow on a **base M4 Mac mini with 16 GB**.

![One continuous drive past Tosari as daylight gives way to rain and then snow](docs/images/v2-weather.webp)

**[Download the films](https://github.com/korgeek/Jakarta-3D-Drive/releases/tag/v2.1.0)** · 57 seconds each · 1080p · 30 fps

[Daylight](https://github.com/korgeek/Jakarta-3D-Drive/releases/download/v2.1.0/Jakarta-1080p.mp4) · [Rain at night](https://github.com/korgeek/Jakarta-3D-Drive/releases/download/v2.1.0/Jakarta-Rain-1080p.mp4) · [Christmas snow](https://github.com/korgeek/Jakarta-3D-Drive/releases/download/v2.1.0/Jakarta-Christmas-1080p.mp4)

[Run the demo](#run-the-demo) · [Compare V1 and V2](#v1-and-v2) · [Explore the assets](#where-the-assets-live) · [Read the prompts](prompts/README.md) · [Render a film](#render-a-film)

## How a short film turned into a renderer

The first brief called for a short film and a native Metal implementation on a **base M4 with 16 GB**. The orange coupe looked good under the bridge, but the buildings could have belonged to many cities. For the second pass, the question became more specific. Could someone who drives through central Jakarta recognize the street from the passenger cars, bus stop and skyline alone?

I used Astra 6.3 to iterate on the C++ scene generators and Metal shaders. We shortened the route, checked the view against street photographs, reshaped the vehicles and rendered the daylight pass first. Then we kept the camera, traffic and buildings in place and changed the lighting, pavement, windshield and sound for the rainy night. For Christmas, we piled snow on the cars and pavements, strung lights over the road and gave the drive its own bell melody. Compare the three versions at frame 1155. The same black MPV is still on the right.

The [original briefs and follow-up directions](prompts/README.md) show how the project changed. The final pixels come from the local renderer. You can build it, edit the scene and render a new view without an AI account or API key.

## Run the demo

Use an Apple silicon Mac with hardware ray tracing, Apple Command Line Tools, FFmpeg and FFprobe. The test ran on a **base M4 Mac mini with 16 GB of unified memory**. Metal-cpp headers are included. Once the tools are installed, the sample render runs offline.

```sh
git clone https://github.com/korgeek/Jakarta-3D-Drive.git
cd Jakarta-3D-Drive
bash test.sh
```

The test compiles both versions, renders four 960×540 PNGs at 12 samples per pixel, decodes them and checks that all three V2 images differ. It leaves any completed movies in place.

| Open this file | What to look for |
| --- | --- |
| `v1/build/samples/sudirman.png` | A rear tracking shot of the orange coupe under the footbridge |
| `v2/build/samples/day.png` | The MPV on the right, the Tosari stop and the monument ahead |
| `v2/build/samples/rain.png` | The same view with street lighting, rain and reflections |
| `v2/build/samples/snow.png` | Snow on the roof of the MPV, tire tracks and a lit tree by the stop |

<details>
<summary>First-time setup and troubleshooting</summary>

- Install the Apple toolchain with `xcode-select --install` if needed. Check it with `xcrun --find clang++` and `xcrun --show-sdk-path`.
- If you use Homebrew, `brew install ffmpeg` supplies both FFmpeg and FFprobe. Full movie renders require Python 3 and FFmpeg with VideoToolbox encoders.
- Run `uname -m` in Terminal. It should print `arm64`. Use a native terminal with access to the Mac GPU. The renderer checks Metal ray-tracing support at startup.
- To inspect device capabilities, run `cd v2 && scripts/check_environment.sh`. Review machine-specific paths before sharing diagnostic logs.

</details>

## V1 and V2

| | [V1 · Sudirman](v1/README.md) | [V2 · Dukuh Atas → Bundaran HI](v2/README.md) |
| --- | --- | --- |
| Scene | An imagined stretch of the boulevard at sunset | An estimated 854 m route using street imagery and map footprints |
| Camera | Five edited exterior shots following a coupe | One continuous right-hand-drive view, turning toward the monument |
| Traffic | Hero coupe, generic cars, scooters and buses | Eight passenger vehicle shapes, a Vario-style scooter and a TransJakarta-style bus |
| Weather | A wet road after rain | Daylight, rain at night and an imagined snowy Christmas |
| Finished render | 30 s · 900 frames · 4K HEVC and a 1080p H.264 copy | 57 s per variant · 1,710 frames each · native 1080p H.264 |

### V1 · Under the footbridge

![V1 orange coupe and a bus passing under a lit pedestrian bridge at sunset](docs/images/v1-sudirman.jpg)

### V2 · One camera, three drives

Follow the taxi on Thamrin at **6.5 s**, pass the Tosari stop at **38.5 s** and turn toward the Selamat Datang Monument at **55.5 s**. Each row shows the same frame from the three finished films.

| Daylight | Rain at night | Christmas snow |
| :--- | :--- | :--- |
| ![Thamrin · Daylight · 6.5 s](docs/images/v2-thamrin-day.jpg) | ![Thamrin · Rain at night · 6.5 s](docs/images/v2-thamrin-rain.jpg) | ![Thamrin · Christmas snow · 6.5 s](docs/images/v2-thamrin-snow.jpg) |
| ![Tosari · Daylight · 38.5 s](docs/images/v2-tosari-day.jpg) | ![Tosari · Rain at night · 38.5 s](docs/images/v2-tosari-rain.jpg) | ![Tosari · Christmas snow · 38.5 s](docs/images/v2-tosari-snow.jpg) |
| ![Bundaran HI · Daylight · 55.5 s](docs/images/v2-bundaran-day.jpg) | ![Bundaran HI · Rain at night · 55.5 s](docs/images/v2-bundaran-rain.jpg) | ![Bundaran HI · Christmas snow · 55.5 s](docs/images/v2-bundaran-snow.jpg) |

The original dashcam recording was unavailable. V2 uses 70 public street photographs for camera and geometry estimates. The renderer builds the scene from geometry and numeric data. Traffic and sound are synthesized. Building heights, facade details and the final camera turn include approximations. See the [route map](docs/data/route.png), [29 checkpoint measurements](docs/data/checkpoints.csv) and [sources](v2/SOURCES.md).

## Where the assets live

Most assets are **C++ functions that generate meshes at startup**. For example, change a vehicle cross-section in `coaches.hpp`, rebuild and inspect the car in the studio. The renderers require no external 3D editor or model download.

| Innova Zenix · 0 | Vario 160 · 6 | TransJakarta · 7 |
| :---: | :---: | :---: |
| ![Procedural MPV in a rear three-quarter view](docs/images/v2-zenix.jpg) | ![Scooter with a helmeted rider](docs/images/v2-vario.jpg) | ![Blue single-body city bus](docs/images/v2-bus.jpg) |

| To inspect or change | Start here |
| --- | --- |
| V1 coupe, wheels, bus and motorcycle | [traffic.hpp](v1/src/traffic.hpp) |
| V1 towers, bridge, palms and camera | [city.hpp](v1/src/city.hpp) · [geometry.hpp](v1/src/geometry.hpp) |
| V2 vehicle proportions, bodywork and seats | [vehicle manifest](v2/data/vehicles.json) · [coaches.hpp](v2/src/coaches.hpp) · [seating.inc](v2/src/seating.inc) · [measurements](docs/data/measurements.csv) |
| Scooter, rider, bus and pedestrians | [vario.hpp](v2/src/vario.hpp) · [transit.hpp](v2/src/transit.hpp) · [cyclists.hpp](v2/src/cyclists.hpp) |
| Towers, hotels, street-level facades | [landmarks](v2/data/landmarks.json) · [architecture.hpp](v2/src/architecture.hpp) · [podium.hpp](v2/src/podium.hpp) |
| Streets, plants, bus stops, monument and fountain | [streets.hpp](v2/src/streets.hpp) · [garden.hpp](v2/src/garden.hpp) · [island.hpp](v2/src/island.hpp) |
| Route, driver position and traffic | [route.geojson](v2/data/route.geojson) · [path.hpp](v2/src/path.hpp) · [traffic.hpp](v2/src/traffic.hpp) |
| Night lights, rain, windshield and wipers | [lighting.hpp](v2/src/lighting.hpp) · [evening.inc](v2/src/evening.inc) · [weather.inc](v2/src/weather.inc) |
| Christmas trees, strings of lights, snowbanks and bells | [winter.hpp](v2/src/winter.hpp) · [chimes.inc](v2/src/chimes.inc) |
| Original music and cabin sound | [V1 score](v1/src/score.cpp) · [V2 sound](v2/src/sound.cpp) |

### Try a single vehicle

From the repository root, render the studio view shown above. Change `STUDIO=0` to another [vehicle ID](v2/README.md#vehicle-ids) to inspect it at the same angle.

```sh
(
  cd v2
  scripts/build.sh build/sudirman
  STUDIO=0 QUALITY=4 scripts/inspect.sh 1280 1 112 1 24 build/studio
)
```

Open `v2/build/studio/000.jpg`. Frame 112 is a rear three-quarter view in a 180-frame rotation.

## How rendering works

1. **Build the world.** C++ creates triangle meshes for the city, vehicles and vegetation. V2 reads the road samples, building footprints and camera timing from [data](v2/data). Each frame updates the transforms of moving objects.
2. **Find visible surfaces.** The [Metal renderer](v2/src/sudirman.cpp) rasterizes object IDs, triangle IDs and barycentric coordinates into an offscreen visibility buffer. The [shading kernel](v2/src/city.metal) reconstructs the nearest surface and traces secondary rays for shadows, occlusion, glass and reflections.
3. **Integrate the exposure.** The renderer samples camera and vehicle movement across the shutter interval, accumulates linear light and applies the display transform. The rainy pass projects moving drops against scene depth and adds windshield refraction and wiper sweeps. The winter pass uses depth-tested flakes, modeled snowbanks and lane-relative tracks.
4. **Encode and verify.** Raw frames stream into FFmpeg and Apple's VideoToolbox. V2 saves one-second segments, checks each segment, then adds 48 kHz stereo AAC. All three films play at 30 fps. Rendering happens offline. MetalFX is available for experiments, and the example films use native rendering.

## Render a film

Run one command at a time from the repository root. These jobs take substantially longer than the four-frame test. The V2 commands below use 24 samples per pixel for a first pass. The [V2 guide](v2/README.md#production-settings) explains how to replay the higher sample counts used for the screenshots.

```sh
(cd v1 && caffeinate -i scripts/render_final.sh)
(cd v2 && SPP=24 caffeinate -i scripts/render_final.sh day)
(cd v2 && SPP=24 caffeinate -i scripts/render_final.sh rain)
(cd v2 && SPP=24 caffeinate -i scripts/render_final.sh snow)
```

Movies appear under `v1/output/` and `v2/output/`. Keep each version's source and data together. The scripts use relative paths and the same output names on later runs.

## Measured on the base M4

| Run | Samples per pixel | Elapsed time |
| --- | ---: | ---: |
| V2 daylight · [schedule](v2/data/production-day.csv) | 132–248 | 2 h 31 min 57 s |
| V2 rainy night · [schedule](v2/data/production-rain.csv) | 232–352 | 3 h 07 min 50 s |
| V2 Christmas snow · [schedule](v2/data/production-snow.csv) | 228–352 | 3 h 22 min 57 s |

Each time covers one 57-second production run from render start through encoding and validation. Research, modeling and test renders are separate. Times will vary with the Mac and settings.

## Sources and credits

V2 uses street imagery © Grab and KartaView Contributors under [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/), map data [© OpenStreetMap contributors](https://www.openstreetmap.org/copyright) and Overture Maps Foundation data. See [source and data notes](v2/SOURCES.md) for provenance and reuse terms. The repository includes Apple's metal-cpp headers and license in [V1](v1/vendor/metal-cpp-main/LICENSE.txt) and [V2](v2/vendor/metal-cpp-main/LICENSE.txt).
