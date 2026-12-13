# PROJECT: JAKARTA DIGITAL TWIN V2
## Dukuh Atas — Bundaran Hotel Indonesia

The current cinematic rendering is visually insufficient. The vehicles look artificial, the buildings do not accurately represent Jakarta, and the overall environment resembles a generic computer-generated city rather than the real Jakarta.

Your primary objective is no longer simply to create an attractive cinematic animation. Your objective is to reconstruct a geographically accurate, visually recognizable, photorealistic digital twin of a specific real-world section of Jakarta.

Geographical authenticity and asset accuracy take precedence over cinematic effects.

## 1. Inspect and Improve the Existing Project

Inspect the existing source code, rendering engine, scene assets, vehicle models, building geometry, shaders, and previous video output.

Identify the root causes of the unrealistic appearance.

Preserve working components of the existing renderer. Do not unnecessarily rebuild functional systems from scratch.

Replace or substantially improve inaccurate geometry, generic assets, unrealistic materials, and incorrect environmental features.

Maintain a recoverable backup of the previous version.

## 2. Reduce the Geographical Scope

Replace the previous Senayan-to-Bundaran-HI journey with a shorter, significantly more detailed route.

Begin on the actual northbound motor-vehicle carriageway of Jalan Jenderal Sudirman near Stasiun Sudirman KRL and the Dukuh Atas transit hub.

Continue northbound along Jalan M.H. Thamrin toward Bundaran Hotel Indonesia.

End with a cinematic arrival at the Selamat Datang Monument.

Research and verify the precise starting coordinates, road geometry, traffic direction, camera trajectory, and ending position before constructing the scene.

Do not drive through pedestrian-only areas, station entrances, buildings, or nonexistent roads.

Prioritize a geographically continuous and believable driving experience. Do not artificially accelerate the vehicle simply to satisfy a predetermined video duration.

Target approximately 40–60 seconds, adapting the duration or using motivated editing when necessary.

## 3. Reference-Driven Geographical Reconstruction

Do not rely on imagination or generic procedural city generation for recognizable buildings.

Research the actual corridor using legally accessible geographical datasets, architectural documentation, photographs, and street-level video references.

Use OpenStreetMap and Overture Maps to obtain available road geometry, building footprints, coordinates, building attributes, and other geographical information.

Use KartaView, appropriately licensed street imagery, official architectural photographs, and user-provided footage when available.

Respect all mapping service terms, imagery licenses, access restrictions, attribution requirements, and intellectual property rights.

Do not scrape Google Maps, bulk-download Street View imagery, or reconstruct 3D geometry from restricted Google Maps content.

The user may use Google Maps independently to inspect and verify the location.

Use permitted reference data as the foundation of the reconstruction.

Convert geographical coordinates into a consistent local metric coordinate system.

Create a georeferenced scene rather than manually arranging buildings for artistic convenience.

## 4. Mandatory Landmark Reconstruction

Research and reconstruct the following buildings and urban features wherever they are genuinely visible from the selected route:

- Stasiun Sudirman and the Dukuh Atas transit environment.
- Thamrin Nine Autograph Tower and Luminary Tower.
- UOB Plaza.
- The City Tower.
- Halte TransJakarta Tosari.
- Menara BCA.
- Grand Indonesia.
- Hotel Indonesia Kempinski.
- Mandarin Oriental Jakarta.
- Deutsche Bank Building.
- Plaza Indonesia and Grand Hyatt Jakarta.
- Wisma Nusantara.
- Pullman Jakarta Indonesia.
- Bundaran HI.
- Selamat Datang Monument and its fountain.
- Actual MRT entrances, road medians, pedestrian infrastructure, and bus lanes.

For each major building, establish a structured reference record containing:

- Verified geographical position.
- Building footprint.
- Building orientation.
- Height and floor count, when available.
- Architectural silhouette.
- Podium and ground-floor geometry.
- Facade material.
- Window spacing and repetition.
- Roof and crown geometry.
- Street-level entrances.
- Visible architectural signage.
- Source references and confidence levels.

Model each important landmark individually.

Do not represent important real buildings using generic rectangular skyscrapers with randomized window textures.

The correct relative height, width, placement, silhouette, facade rhythm, and street-level appearance are mandatory.

For example, reconstruct the actual distinctive architecture of Thamrin Nine rather than merely placing a tall glass tower at approximately the correct location.

Where verified measurements are available, aim for landmark position errors below five meters and height errors below five percent.

Never claim measured accuracy when measurements are unavailable.

## 5. Real Indonesian Vehicle Asset Library

The existing generic vehicle models are unacceptable.

Build or acquire a library of recognizable, accurately proportioned, real-world Indonesian vehicle models.

Prioritize the following:

### Everyday Indonesian Vehicles

- Toyota Kijang Innova Reborn.
- Toyota Kijang Innova Zenix.
- Toyota Avanza.
- Toyota Veloz.
- Mitsubishi Xpander.
- Daihatsu Xenia.
- Daihatsu Sigra.
- Toyota Calya.
- Honda Brio.
- Honda HR-V.
- Toyota Fortuner.
- Mitsubishi Pajero Sport.

### Premium Jakarta Business District Vehicles

- Toyota Alphard.
- Toyota Vellfire.
- Denza D9.
- Other locally relevant premium vehicles supported by references.

### Public Transportation and Motorcycles

- Authentic Bluebird taxi vehicle models and liveries.
- TransJakarta buses appropriate to this corridor.
- Honda Vario.
- Honda Beat.
- Honda PCX.
- Yamaha NMAX.
- Yamaha Aerox.
- Gojek and Grab motorcycle taxi riders.

Research actual Indonesian-market model generations and official manufacturer specifications.

Use legally available, high-quality 3D models where possible. Search for suitable GLB, glTF, OBJ, and FBX assets.

Download, inspect, convert, and optimize compatible licensed assets.

Use Blender or other tools for asset preparation if useful, but retain the custom Metal renderer for the final output.

If a suitable vehicle model cannot be acquired, construct the model using verified measurements and permitted multi-angle visual references.

Do not use a generic car body with a Toyota logo attached to it.

## 6. Mandatory Vehicle Geometry Standards

Every important foreground vehicle must be recognizable without relying on its manufacturer badge.

Verify:

- Overall length, width, and height.
- Wheelbase and ground clearance.
- Front and rear overhang.
- Wheel diameter and tire thickness.
- Windshield angle.
- Roofline and body silhouette.
- Window geometry.
- Pillar placement.
- Front grille.
- Headlight geometry.
- Rear lamp geometry.
- Bumper geometry.
- Side mirrors.
- Door and panel seams.

For example:

Toyota Innova Zenix:
- Length: 4755 mm.
- Width: 1850 mm.
- Height: 1795 mm.
- Wheelbase: 2850 mm.

Toyota Vellfire HEV:
- Length: 5010 mm.
- Width: 1850 mm.
- Height: 1945 mm.
- Wheelbase: 3000 mm.

Verify specifications for the exact generation and variant being modeled.

Target dimensional errors below two percent where manufacturer measurements are available.

Pay particular attention to the rear and rear three-quarter appearance of vehicles because these are the most frequently visible perspectives in a driving POV film.

Produce individual vehicle turntable renders and front, side, rear, and three-quarter comparison sheets before approving important vehicle assets.

Reject vehicles that resemble toys, low-poly placeholders, generic game assets, or physically impossible designs.

## 7. Authentic Jakarta Traffic

Reproduce the actual character of Central Jakarta traffic.

Use a realistic mix of Japanese MPVs, compact hatchbacks, SUVs, premium MPVs, electric vehicles, motorcycles, ride-hailing riders, taxis, and buses.

Determine the traffic composition from legally available reference footage when possible.

Do not fill the road with American pickup trucks, European sports cars, generic sedans, or futuristic vehicles that are inconsistent with this specific location.

Use authentic Indonesian right-hand-drive vehicle interiors and left-hand traffic.

Include realistic Jakarta-style license plate formats using fictional registrations.

Reproduce locally appropriate vehicle colors, tinted windows, tire materials, brake lights, indicators, road dirt, and subtle imperfections.

Motorcycle riders must have realistic human proportions, natural riding posture, correctly positioned hands and feet, and appropriate helmets.

Model natural motorcycle filtering, stop-and-go traffic, braking behavior, vehicle spacing, wheel rotation, steering, and suspension movement.

All wheels must maintain believable contact with the road.

## 8. Reconstruct Street-Level Jakarta Identity

Reproduce the elements that distinguish Jakarta from other Asian cities:

- Actual lane counts and road widths.
- TransJakarta bus lanes and median bus stops.
- Realistic pavement patterns and sidewalk materials.
- Road curbs and median geometry.
- Correctly positioned traffic lights.
- Locally appropriate Indonesian road signs.
- MRT entrance structures.
- Pedestrian crossings and barriers.
- Tropical trees and planted medians.
- Office tower podiums and commercial entrances.
- Indonesian-language environmental signage.
- Typical street lighting.
- Actual fountain geometry at Bundaran HI.
- Locally appropriate pedestrian clothing and activity.

Avoid generic international city assets where local architectural or infrastructure characteristics are visually important.

Do not invent excessive neon lights, futuristic structures, American traffic signals, or unrealistic streetscape elements.

## 9. Reference Matching and Visual Quality Gates

Establish at least 12 geographical visual checkpoints along the route.

Where permitted reference images are available, create matching virtual camera positions, headings, focal lengths, and approximate camera heights.

Render each checkpoint from the same perspective as its reference.

Create side-by-side comparison sheets containing:

- Permitted real-world reference image.
- Corresponding rendered image.
- Camera position and viewing direction.
- Identified visual discrepancies.
- Required corrections.
- Confidence level and verification status.

Compare:

- Road curvature.
- Horizon position.
- Vanishing points.
- Building silhouettes.
- Relative building heights.
- Building spacing.
- Facade patterns.
- Road lane geometry.
- Vehicle proportions.
- Street furniture.
- Vegetation placement.
- Landmark visibility and occlusion.

Use OpenCV or other suitable computer vision tools where useful to compare structural edges, silhouettes, relative positions, and perspective geometry.

Do not rely exclusively on pixel similarity because lighting, weather, vegetation, traffic, and capture dates may differ.

Prioritize geometric and semantic consistency.

Maintain a quality assessment using the following proposed weights:

- Architectural fidelity: 30%.
- Geographical and road accuracy: 20%.
- Vehicle model accuracy: 20%.
- Jakarta street identity: 10%.
- Lighting and material realism: 10%.
- Camera and motion realism: 10%.

Target a score of at least 90 out of 100.

Treat this score as a documented internal assessment, not a scientifically validated benchmark.

Do not fabricate evaluation results.

Major geographical errors, visibly incorrect landmarks, or unrecognizable foreground vehicle models are blocking defects regardless of the overall score.

Correct the most significant discrepancies before proceeding to final rendering.

## 10. Native Apple Silicon M4 Execution

Execute the project directly on the physical Apple Silicon Mac.

Preserve and improve the existing native Metal renderer.

Prefer C++20 with Metal-cpp and Metal Shading Language, or an equivalent native Rust implementation if already established.

Inspect the actual GPU configuration, unified memory, Metal capabilities, storage, SDK, and available development tools.

Install missing tools and dependencies autonomously using trusted software sources within permitted execution privileges.

Use Homebrew, Xcode tools, Metal Toolchain, CMake, Ninja, Python, geographic processing libraries, asset conversion utilities, OpenCV, FFmpeg, and other appropriate tools as necessary.

Use native ARM64 execution.

Optimize asset streaming, geometry instancing, texture compression, level of detail, visibility culling, unified memory usage, and GPU workload.

Use hardware-accelerated ray tracing, hybrid rendering, MetalFX, and VideoToolbox where available and beneficial.

Do not sacrifice accurate building and vehicle models merely to implement more advanced rendering effects.

Prioritize authentic geometry before lighting sophistication.

## 11. Cinematography

Use a realistic driver's first-person perspective from inside a right-hand-drive Toyota Innova Zenix or Toyota Vellfire.

Reconstruct the actual interior of the selected vehicle where visible.

Use a natural camera height, believable windshield geometry, realistic field of view, subtle suspension movement, and physically plausible motion blur.

Avoid extreme wide-angle distortion, artificial cinematic shaking, and excessive dashboard obstruction.

First establish photorealistic daytime reference renders under neutral lighting conditions.

Only after the environment passes visual reference checks should cinematic lighting be introduced.

For the final film, use realistic late-afternoon Jakarta lighting or a subtle post-rain golden-hour atmosphere.

Do not use fog, darkness, bloom, excessive reflections, or aggressive color grading to conceal inaccurate geometry.

The city should remain recognizable even when cinematic effects are disabled.

## 12. Iterative Production Strategy

Create your own custom renderer in C++ or Rust to render on GPUs. Work on this for 12 hours to achieve the best possible visual quality.

Allocate the majority of the improvement budget to accurate urban reconstruction and realistic vehicle assets rather than unnecessary rendering-engine complexity.

Suggested priorities:

- 10%: inspect the existing project and diagnose visual failures.
- 15%: geographical research and reference acquisition.
- 25%: building reconstruction and street infrastructure.
- 25%: accurate vehicle assets and traffic simulation.
- 15%: reference matching, visual inspection, and corrections.
- 10%: final rendering, encoding, and validation.

Adjust the schedule dynamically using measured rendering performance.

Produce a complete preview early enough to protect the final deliverable.

Continuously inspect actual rendered frames. Compare them with permitted real-world references. Identify the most obvious errors and correct them.

Keep working checkpoints and intermediate outputs.

Do not stop after producing something merely functional or aesthetically pleasing.

## 13. Required Deliverables

Deliver:

1. A completed cinematic MP4 film, targeting 4K at 30 FPS.
2. A 1080p preview video.
3. At least 12 geographical checkpoint comparison sheets where suitable references are available.
4. Individual vehicle asset comparison sheets.
5. High-resolution rendered still images.
6. Updated native Metal renderer source code.
7. Georeferenced scene data and building manifest.
8. Vehicle asset manifest and manufacturer specifications.
9. Source and license records.
10. A documented quality assessment report.
11. A limitations and approximation report.
12. Reproducible macOS build and rendering scripts.

Verify all video files with FFprobe or equivalent tools.

Ensure every deliverable actually exists and can be opened.

Disclose internal rendering resolution, upscaling, unavailable assets, unverified measurements, and remaining geographical approximations.

## 14. Final Acceptance Standard

The final result must not resemble a generic city with Indonesian names attached to buildings.

It must resemble the actual experience of driving from Dukuh Atas near Stasiun Sudirman to Bundaran HI.

A Jakarta resident should be able to recognize the location from the buildings, road geometry, transportation infrastructure, and surrounding traffic without reading the title.

An Indonesian driver should be able to recognize the Innova, Vellfire, Alphard, Avanza, and other vehicles from their geometry alone.

Make the city recognizable before making it spectacular.

Accuracy first. Authenticity second. Cinematic beauty third.

Do not hide incorrect architecture behind impressive lighting.

Do not make a beautiful fictional Jakarta.

Reconstruct the real Jakarta.
