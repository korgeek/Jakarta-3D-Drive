# APPLE SILICON M4 — NATIVE EXECUTION AND GPU OPTIMIZATION

The target execution environment is a physical Apple Silicon Mac with an M4-series processor running macOS.

The following hardware-specific instructions take precedence over any conflicting general implementation instructions.

## 1. Hardware Discovery

Automatically inspect and identify:

- Exact Apple Silicon chip model: M4, M4 Pro, or M4 Max.
- Available CPU and GPU cores.
- Total and available unified memory.
- GPU recommended maximum working set size.
- Available SSD storage.
- macOS version and SDK version.
- Installed Xcode and Metal toolchain versions.
- Supported Metal GPU families and rendering features.
- Hardware ray-tracing capabilities.
- Hardware video-encoding capabilities.
- Thermal conditions and sustained rendering performance.

Do not assume a fixed hardware configuration. Dynamically adapt the implementation to the actual machine.

## 2. Native Apple Silicon Development

Prefer C++20 or later with Apple's official Metal-cpp interface and Metal Shading Language.

Rust is acceptable if it provides equivalent native Metal functionality without compromising visual quality or development efficiency.

Compile and execute everything natively for ARM64.

Use Apple Clang, CMake, and Ninja where appropriate.

Avoid Rosetta, x86 emulation, unnecessary virtualization, Docker-based GPU rendering, CUDA, OptiX, DirectX, and unnecessary graphics translation layers.

Execute the renderer directly on macOS with native access to the physical Apple GPU.

## 3. Autonomous Tool Installation

Install and configure any missing tools required to complete the project, within the available permissions.

Inspect and use the following where appropriate:

- Xcode and Xcode Command Line Tools.
- Apple Metal Toolchain.
- Official Metal-cpp headers.
- Homebrew.
- CMake and Ninja.
- FFmpeg and FFprobe.
- Python and project-local virtual environments.
- Geographic data processing libraries.
- Asset import and texture processing utilities.
- Metal-compatible denoising libraries.

If the Metal shader compiler is missing, investigate and install the appropriate Apple Metal Toolchain.

Use official software sources and native ARM64 dependencies.

Verify installations by compiling and executing small test programs before beginning full implementation.

Do not unnecessarily reinstall working tools or modify system security settings.

## 4. Metal Rendering Architecture

Develop a custom, headless, offscreen Metal rendering engine optimized specifically for Apple Silicon.

Evaluate and utilize, where beneficial:

- Hardware-accelerated ray tracing.
- Metal acceleration structures.
- GPU compute shaders.
- Physically based rendering.
- GPU-driven rendering and instancing.
- Tile-based rendering optimizations.
- Mesh shaders where appropriate.
- GPU-based frustum and occlusion culling.
- Indirect command buffers.
- Efficient texture sampling and mipmapping.
- Temporal accumulation.
- Motion vectors.
- Physically plausible reflections.
- Metal Performance Shaders.
- MetalFX temporal or spatial upscaling.

Prefer a high-quality hybrid rendering architecture if full path tracing cannot complete the entire film within the time budget.

Prioritize ray tracing for visually important surfaces such as wet asphalt, vehicle bodies, windows, and architectural glass.

Do not implement advanced features merely to demonstrate technical complexity. Every feature should contribute to the final cinematic quality.

## 5. Unified Memory Optimization

Apple Silicon uses a unified memory architecture.

Design the renderer around the actual shared memory capacity instead of assuming dedicated VRAM.

Monitor Metal's recommendedMaxWorkingSetSize, currentAllocatedSize, system memory pressure, and swap usage.

Use appropriate Metal resource storage modes, efficient resource reuse, texture compression, GPU instancing, level-of-detail systems, and spatial scene partitioning.

Stream geographically relevant city assets into memory as the camera travels along Jalan Jenderal Sudirman.

Avoid loading unnecessary buildings, textures, and geometry outside the camera's relevant surroundings.

Prevent excessive swapping, uncontrolled memory growth, and out-of-memory failures.

## 6. Adaptive Rendering Quality

Benchmark representative scenes before committing to final rendering settings.

Test multiple combinations of:

- Internal rendering resolution.
- Output resolution.
- Samples per pixel.
- Ray-tracing depth.
- Shadow quality.
- Reflection quality.
- Volumetric lighting quality.
- Texture resolution.
- Geometry complexity.
- Temporal denoising and upscaling.

Select the combination that maximizes perceived cinematic quality while remaining within the available memory and execution budget.

Target 4K output at 30 FPS.

If native 4K rendering is too expensive, use MetalFX or another verified Metal-compatible temporal reconstruction technique to upscale from a lower internal rendering resolution.

Disclose the actual native rendering resolution.

Avoid temporal flickering, ghosting, unstable reflections, and inconsistent fine architectural details.

## 7. Hardware-Accelerated Video Encoding

Use Apple's hardware media engine through VideoToolbox where available.

Prefer FFmpeg with:

- h264_videotoolbox for widely compatible MP4 delivery.
- hevc_videotoolbox for high-quality, efficient 4K delivery.
- ProRes hardware encoding for intermediate or master files when appropriate.

Verify encoder availability and perform a test encode before the final render.

Use efficient frame buffering and asynchronous processing where beneficial.

Avoid unnecessarily storing thousands of uncompressed 4K frames.

Maintain recoverable render segments or frame checkpoints to prevent losing completed work after an interruption.

## 8. Sustained Execution and Thermal Management

The project is intended to run for approximately 12 hours.

Use macOS caffeinate or an equivalent permitted, temporary mechanism to prevent idle system sleep during active rendering.

Keep the machine responsive.

Monitor thermal pressure, memory usage, disk capacity, GPU performance, and sustained frame-rendering throughput.

Adapt workload intensity if thermal throttling or memory pressure materially reduces performance.

Do not disable thermal protections, modify firmware, or bypass operating system security mechanisms.

Ensure that any temporary sleep-prevention processes terminate automatically after the project finishes.

## 9. Hardware-Aware Quality Management

Conduct a sustained rendering benchmark using representative dense urban scenes, not just simple test geometry.

Continuously estimate the remaining rendering time based on measured performance.

Reserve sufficient time for final video encoding, visual inspection, and integrity validation.

Generate a complete preview early and progressively improve it.

Use the full available execution budget productively without risking an incomplete final deliverable.

The highest achievable visual quality on this specific Apple Silicon Mac is more important than blindly adhering to an impractical rendering configuration.

## 10. Reproducibility and Deliverables

Provide a native macOS build and execution workflow.

Include:

- scripts/check_environment.sh
- scripts/setup_dependencies.sh
- scripts/build.sh
- scripts/benchmark.sh
- scripts/render_preview.sh
- scripts/render_final.sh
- scripts/validate_output.sh
- CMakeLists.txt or equivalent native build configuration.
- Complete C++ or Rust source code.
- Metal shader source files.
- Hardware and rendering benchmark reports.
- Final playable MP4 video.

Document the actual Apple Silicon configuration, Metal features used, memory consumption, average rendering time per frame, total rendering duration, encoding method, and any hardware-specific limitations.

Actually execute the renderer and verify the final output.

Do not substitute a written implementation plan for a completed cinematic film.

Exploit the Apple Silicon architecture intelligently. Make the best possible use of the physical M4 GPU.
