// The native DX11 port does not expose the loader/provider API. These helpers
// support the analytical upscaler's optional pre-creation memory query.
#include "ffx_backends_dx11.h"

FfxErrorCode GetResourceSizeFromDescription(FfxDevice, const FfxCreateResourceDescription*, uint64_t* sizeInBytes, uint64_t* alignment)
{
    if (sizeInBytes)
        *sizeInBytes = 0;
    if (alignment)
        *alignment = 0;
    // D3D11 has no resource allocation-size query. Do not report a made-up size.
    return FFX_ERROR_BACKEND_API_ERROR;
}
