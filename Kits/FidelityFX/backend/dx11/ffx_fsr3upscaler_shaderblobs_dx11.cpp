// OGSR DX11 adapter for the current upstream FSR3 upscaler.
#include "../../upscalers/fsr3/internal/ffx_fsr3upscaler_shaderblobs.h"
#include "ffx_fsr3upscaler_dx11_permutations.h"

// Fail loudly if upstream changes the generator's pass ordering.
static_assert(FFX_FSR3UPSCALER_PASS_PREPARE_INPUTS == 0 && FFX_FSR3UPSCALER_PASS_LUMA_PYRAMID == 1 &&
    FFX_FSR3UPSCALER_PASS_SHADING_CHANGE_PYRAMID == 2 && FFX_FSR3UPSCALER_PASS_SHADING_CHANGE == 3 &&
    FFX_FSR3UPSCALER_PASS_PREPARE_REACTIVITY == 4 && FFX_FSR3UPSCALER_PASS_LUMA_INSTABILITY == 5 &&
    FFX_FSR3UPSCALER_PASS_ACCUMULATE == 6 && FFX_FSR3UPSCALER_PASS_ACCUMULATE_SHARPEN == 7 &&
    FFX_FSR3UPSCALER_PASS_RCAS == 8 && FFX_FSR3UPSCALER_PASS_DEBUG_VIEW == 9 &&
    FFX_FSR3UPSCALER_PASS_GENERATE_REACTIVE == 10 && FFX_FSR3UPSCALER_PASS_TCR_AUTOGENERATE == 11);

FfxErrorCode fsr3UpscalerGetPermutationBlobByIndex(FfxFsr3UpscalerPass passId, uint32_t permutationOptions, FfxShaderBlob* outBlob)
{
    FFX_RETURN_ON_ERROR(outBlob, FFX_ERROR_INVALID_POINTER);
    *outBlob = {};
    // FXC maps the FP16 option to SM5 minimum precision. Wave-size selection is unavailable.
    FFX_RETURN_ON_ERROR(passId >= 0 && passId < FFX_FSR3UPSCALER_PASS_TCR_AUTOGENERATE && (permutationOptions & ~191u) == 0, FFX_ERROR_INVALID_ARGUMENT);
    *outBlob = GetDX11ShaderBlob(g_DX11PermutationIndices[passId][(permutationOptions & 63u) | ((permutationOptions & 128u) >> 1)]);
    return FFX_OK;
}

FfxErrorCode fsr3UpscalerIsWave64(uint32_t, bool& isWave64)
{
    isWave64 = false;
    return FFX_OK;
}
