// clang-format off
#if defined(__EMSCRIPTEN__)
    #define SOKOL_GLES3
#elif defined(_WIN32)
    #define SOKOL_D3D11
#elif defined(__APPLE__)
    #define SOKOL_METAL
#else
    #define SOKOL_METAL
#endif

#define SOKOL_IMPL
// #include "sokol/sokol_app.h"
// #include "sokol/sokol_gfx.h"


#define SOKOL_IMPL
#define NK_IMPLEMENTATION
#define SOKOL_NUKLEAR_IMPL
#define MINIAUDIO_IMPLEMENTATION
#include "ui.h"
#include "sokol/sokol_glue.h"
#include "sokol/sokol_log.h"
#include "sokol/sokol_time.h"
#include "miniaudio/miniaudio.h"
// clang-format on
