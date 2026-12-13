# V1 · Sudirman at sunset

[English overview](../README.md) · [한국어 안내](../README.ko.md) · [V2 route reconstruction](../v2/README.md)

![Orange coupe under the pedestrian bridge](../docs/images/v1-sudirman.jpg)

V1 is a 30-second short following an orange coupe down an imagined Jakarta boulevard. Five shots move from a high approach to a low chase, a view of the front of the car, an orbit and a final pullback. The city and the music are generated locally.

## Run from this directory

```sh
scripts/build.sh
scripts/render_preview.sh
```

The silent 1280×720 preview is written to `output/preview.mp4`. For the 900-frame master with synthesized sound, run the following command.

```sh
caffeinate -i scripts/render_final.sh
```

The script tests the hardware encoder and renders five recoverable shots. It uses 16 samples per pixel at 3840×2160 and streams 16-bit RGBA frames into FFmpeg. The master is HEVC Main 10 with stereo AAC. A Lanczos downsample produces a 1920×1080 H.264 copy. The script decodes both outputs and verifies frame timing, duration and checksums.

- `output/Sudirman-4K.mp4` and `output/Sudirman-1080p.mp4` are the finished movies.
- `reports/validation.json` contains the verification results.
- `scripts/validate_output.sh` repeats the checks without rendering.

## Asset guide

| File | Contents |
| --- | --- |
| [geometry.hpp](src/geometry.hpp) | Mesh primitives, transforms, camera choreography and exposure |
| [traffic.hpp](src/traffic.hpp) | Coupe, sedan, SUV, wheels, bus, motorcycle and traffic placement |
| [city.hpp](src/city.hpp) | Towers, palm trees, footbridge, streetlights and road sections |
| [atlas.hpp](src/atlas.hpp) | Core Text signs, fictional plates and opening title |
| [sudirman.cpp](src/sudirman.cpp) · [city.metal](src/city.metal) | Offscreen rasterization, acceleration structures, ray tracing and color processing |
| [score.cpp](src/score.cpp) | Original synth score and road ambience |

The [Sudirman corridor](https://m.beritajakarta.id/potret/album/2700/Kawasan%20Jalan%20Sudirman%20Kini) and [Setiabudi Astra station](https://landingpage-dev.jakartamrt.co.id/id/stasiun/stasiun-setiabudi-astra) inspired the setting. V1 does not claim measured street geometry. The [Apple metal-cpp license](vendor/metal-cpp-main/LICENSE.txt) accompanies the headers.
