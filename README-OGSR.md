# OGSR additions to AMD FSR SDK

This branch contains AMD FSR SDK **2.4.0**, tag `v2.4.0`
(`7539ae8b6568ad29ed78a753404351daf3b5cca7`), plus the native OGSR
Direct3D 11 port of the analytical **FSR 3.1.6 upscaler**.

## Direct3D 12 and Vulkan

Use the upstream API headers, samples, and signed DLLs in `Kits/FidelityFX`.
The current SDK separates its loader, upscaler, and frame-generation DLLs.
See the upstream documentation for redistribution, supported hardware, and
effect-version selection. The DX11 library described below does not add
DX11 support to those DLLs, FSR4 ML upscaling, or frame generation.

## Building the native Direct3D 11 upscaler

From a Visual Studio Developer Command Prompt with CMake on `PATH`:

```bat
cmake -S Kits/FidelityFX/backend/dx11 -B build/dx11 -A x64
cmake --build build/dx11 --config Release --parallel
cmake --install build/dx11 --config Release --prefix build/install
```

Build requires MSVC with C++17 and a Windows SDK containing D3DCompiler.
The build produces `ffx_fsr3upscaler_dx11.lib` and
`ffx_backend_dx11_x64.lib`. Link both libraries (or the exported CMake
target `OGSR::ffx_fsr3upscaler_dx11`, which links its backend dependency).
The shader compiler runs during the build; the application needs neither
shader source files nor a runtime shader compiler.

Headers keep the new SDK layout. For example:

```cpp
#include <backend/dx11/ffx_dx11.h>
#include <upscalers/fsr3/include/ffx_fsr3upscaler.h>
```

Use the native `ffxGetInterfaceDX11` and `ffxFsr3UpscalerContext*` functions.
The new interface uses `FfxApiResource` and related `FfxApi*` types, accepts
shader blobs directly when creating pipelines, and queues pipeline pointers.
The old `sdk/` layout and combined `ffxFsr3Context*` wrapper are gone upstream.
Consumers of the previous OGSR vcpkg port need a corresponding port/API update;
this fork update alone does not update the engine's dependency pin.

The native DX11 port does not expose the new loader/provider API. Optional
pre-creation allocation-size queries return `FFX_ERROR_BACKEND_API_ERROR`, since
D3D11 has no equivalent of DX12's allocation-size query. It does not support
placed heaps, bindless resources, or effects other than the FSR3 upscaler.

## Retained and adapted fixes

- Constant-buffer rings are mapped per upload and unmapped before binding.
  The discard/no-overwrite behavior is retained; unsupported dynamic-buffer
  no-overwrite devices use individual constant buffers.
- The SM5 shared-memory barrier workaround and DXBC synchronization patch are
  retained. DX11 never advertises SM6 or wave operations; its FP16 option uses SM5
  minimum precision rather than native SM6 16-bit types.
- FXC-safe reprojection outputs and zero-initialized accumulation/luma data
  are preserved in the current FSR3 shaders, including upstream 3.1.6 changes.
- Shader permutations are generated from the current source and all shared
  includes. Old 3.1.4 shader headers are removed. All 1,408 SM5 option combinations
  are compiled; identical bytecode is deduplicated.
- Resource initialization handles both explicit buffers and repeated byte
  values in the current resource descriptions.
- Debug resource names use native D3D11 object metadata; the new public
  resource structure no longer contains a name field.
- The DX12 format-patching helper keeps internal linkage, avoiding the
  duplicate symbol with the DX11 backend.

The old interpolation-only shared-resource fix belonged to the removed
combined FSR3 wrapper. Upstream now creates independent frame-generation
contexts; the obsolete wrapper is not retained alongside the new API.

SDK source/shader compilation does not establish in-game visual correctness.
Verify history reset, resizing, resolution changes, exposure, sharpening,
reactive masks, and repeated frames on the target DX11 GPUs after updating
the engine integration.
