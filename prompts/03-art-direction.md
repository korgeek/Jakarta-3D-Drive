# Camera reference and art direction

## Original reference request

> A real-world driving video captured along the exact target route is provided at reference/actual_drive_4k.mp4.
>
> Use this footage as the primary visual reference and geographical ground truth.
>
> Extract representative frames, estimate camera motion, identify visible landmarks, analyze traffic composition, and reconstruct the scene using permitted computer vision and photogrammetry techniques.
>
> Where technically feasible, evaluate Structure from Motion, visual localization, camera calibration, and multi-view geometry reconstruction.
>
> Match the rendered camera trajectory to the real camera trajectory.
>
> Compare the synthetic scene against the actual footage throughout development.
>
> Do not simply replay the reference video. Reconstruct a genuine, independently renderable 3D environment using the custom GPU renderer.
>
> Document all reconstruction uncertainties and remaining differences.

The referenced movie turned out to be unavailable. The reconstruction used public street photographs and map data. The camera motion is an estimate.

## Later directions, translated and condensed

- On a base M4 with 16 GB, evaluate hybrid rendering at 1080p and consider MetalFX for a 4K output.
- Prioritize the cars, motorcycles and the finish of each scene. A 1080p movie is enough. A motorcycle can be omitted if it cannot be modeled convincingly.
- Use a single uppercase fictional registration, **KORGEEK**, with room around the outer letters.
- Finish the daylight drive first. Reuse its 3D assets, camera and traffic for a rainy night.
- After the rainy night, reuse the same Jakarta street, vehicles and camera for Christmas. Add falling snow and deep accumulation on the street, trees and cars. The snowy setting is fictional.

The native V2 films run for 57 seconds each. The standard test renders four still frames covering the V1 short and all three V2 variants.
