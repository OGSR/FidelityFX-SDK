#pragma once
#include "../../api/internal/ffx_interface.h"

FfxErrorCode GetResourceSizeFromDescription(FfxDevice device, const FfxCreateResourceDescription* description, uint64_t* sizeInBytes, uint64_t* alignment = nullptr);
