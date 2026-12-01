cmake_minimum_required(VERSION 3.24)
project(OGSR_FSR3_DX11 LANGUAGES C CXX)

if(NOT WIN32 OR NOT MSVC)
    message(FATAL_ERROR "The OGSR DX11 backend requires Windows and MSVC")
endif()

set(FFX_KIT "${CMAKE_CURRENT_SOURCE_DIR}/../..")
set(FFX_FSR3 "${FFX_KIT}/upscalers/fsr3")
set(FFX_GENERATED "${CMAKE_CURRENT_BINARY_DIR}/generated")
file(MAKE_DIRECTORY "${FFX_GENERATED}")
# The upstream source includes this generated build header, even without tracing.
file(WRITE "${FFX_GENERATED}/git_hash_branch.h" "// OGSR source build\n")

add_executable(ffx_shader_compiler_dx11 EXCLUDE_FROM_ALL ffx_shader_compiler_dx11.cpp)
target_compile_features(ffx_shader_compiler_dx11 PRIVATE cxx_std_17)
target_compile_definitions(ffx_shader_compiler_dx11 PRIVATE NOMINMAX FFX_BACKEND_DX11)
target_link_libraries(ffx_shader_compiler_dx11 PRIVATE d3dcompiler dxguid)

file(GLOB_RECURSE FFX_SHADER_INPUTS CONFIGURE_DEPENDS "${FFX_FSR3}/include/gpu/*.h" "${FFX_FSR3}/internal/shaders/*.hlsl" "${FFX_KIT}/api/internal/gpu/*.h")
set(FFX_BLOBS "${FFX_GENERATED}/ffx_fsr3upscaler_dx11_permutations.h")
add_custom_command(OUTPUT "${FFX_BLOBS}"
    COMMAND ffx_shader_compiler_dx11 "${FFX_FSR3}" "${FFX_KIT}/api/internal/gpu" "${FFX_BLOBS}"
    DEPENDS ffx_shader_compiler_dx11 ${FFX_SHADER_INPUTS}
    COMMENT "Compiling FSR3 DX11 shader permutations (FXC, cs_5_0)"
    VERBATIM)

add_library(ffx_backend_dx11_x64 STATIC ffx_dx11.cpp DXBCChecksum.c md5.c
    "${FFX_KIT}/api/internal/ffx_assert.cpp"
    "${FFX_KIT}/api/internal/ffx_message.cpp"
    "${FFX_KIT}/api/internal/ffx_object_management.cpp"
    ffx_backends_dx11.cpp)
target_compile_features(ffx_backend_dx11_x64 PUBLIC cxx_std_17)
# MAKEFOURCC is used by the retained DXBC barrier workaround. Do not define WIN32_LEAN_AND_MEAN.
target_compile_definitions(ffx_backend_dx11_x64 PRIVATE NOMINMAX FFX_BACKEND_DX11)
target_link_libraries(ffx_backend_dx11_x64 PUBLIC d3d11 dxguid)

add_library(ffx_fsr3upscaler_dx11 STATIC
    "${FFX_FSR3}/internal/ffx_fsr3upscaler.cpp"
    ffx_fsr3upscaler_shaderblobs_dx11.cpp "${FFX_BLOBS}")
target_compile_features(ffx_fsr3upscaler_dx11 PUBLIC cxx_std_17)
target_compile_definitions(ffx_fsr3upscaler_dx11 PRIVATE NOMINMAX FFX_BACKEND_DX11)
target_include_directories(ffx_fsr3upscaler_dx11 PRIVATE "${FFX_GENERATED}")
target_link_libraries(ffx_fsr3upscaler_dx11 PUBLIC ffx_backend_dx11_x64)

foreach(FFX_TARGET ffx_backend_dx11_x64 ffx_fsr3upscaler_dx11)
    target_include_directories(${FFX_TARGET} PUBLIC
        "$<BUILD_INTERFACE:${FFX_KIT}>"
        "$<INSTALL_INTERFACE:include/FidelityFX>")
endforeach()

include(GNUInstallDirs)
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/OGSRFSR3DX11Config.cmake" "include(\"\${CMAKE_CURRENT_LIST_DIR}/OGSRFSR3DX11Targets.cmake\")\n")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/OGSRFSR3DX11Config.cmake" DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/OGSRFSR3DX11")
install(TARGETS ffx_backend_dx11_x64 ffx_fsr3upscaler_dx11 EXPORT OGSRFSR3DX11Targets ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")
install(EXPORT OGSRFSR3DX11Targets NAMESPACE OGSR:: DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/OGSRFSR3DX11")
foreach(FFX_DIRECTORY api upscalers)
    install(DIRECTORY "${FFX_KIT}/${FFX_DIRECTORY}" DESTINATION include/FidelityFX FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp")
endforeach()
install(FILES ffx_dx11.h ffx_backends_dx11.h DESTINATION include/FidelityFX/backend/dx11)
