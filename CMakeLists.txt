cmake_minimum_required(VERSION 3.20)
project(cici C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# --- 0. Подключение компилятора шейдеров sokol-shdc ---
include(FetchContent)
FetchContent_Declare(
    sokol-tools-bin
    GIT_REPOSITORY https://github.com/floooh/sokol-tools-bin
    GIT_TAG master
    GIT_SHALLOW ON
)
FetchContent_MakeAvailable(sokol-tools-bin)

# Выбираем бинарник sokol-shdc под текущую хост-машину (на которой запускается сборка)
if(CMAKE_HOST_SYSTEM_NAME STREQUAL "Darwin")
    if(CMAKE_HOST_SYSTEM_PROCESSOR MATCHES "arm64|aarch64")
        set(SOKOL_SHDC_BIN "${sokol-tools-bin_SOURCE_DIR}/bin/osx_arm64/sokol-shdc")
    else()
        set(SOKOL_SHDC_BIN "${sokol-tools-bin_SOURCE_DIR}/bin/osx/sokol-shdc")
    endif()
elseif(CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
    if(CMAKE_HOST_SYSTEM_PROCESSOR MATCHES "arm64|aarch64")
        set(SOKOL_SHDC_BIN "${sokol-tools-bin_SOURCE_DIR}/bin/linux_arm64/sokol-shdc")
    else()
        set(SOKOL_SHDC_BIN "${sokol-tools-bin_SOURCE_DIR}/bin/linux/sokol-shdc")
    endif()
elseif(CMAKE_HOST_SYSTEM_NAME STREQUAL "Windows")
    set(SOKOL_SHDC_BIN "${sokol-tools-bin_SOURCE_DIR}/bin/win32/sokol-shdc.exe")
endif()

# Функция для автоматической компиляции .glsl -> .glsl.h при изменении шейдера
function(target_sokol_shader TARGET SHADER_FILE)
    get_filename_component(SHADER_ABS "${SHADER_FILE}" ABSOLUTE)
    set(SHADER_OUT "${SHADER_ABS}.h")

    add_custom_command(
        OUTPUT "${SHADER_OUT}"
        COMMAND "${SOKOL_SHDC_BIN}"
            --input "${SHADER_ABS}"
            --output "${SHADER_OUT}"
            --slang "glsl430:glsl300es:hlsl5:metal_macos:wgsl"
        DEPENDS "${SHADER_ABS}"
        COMMENT "Compiling Sokol shader: ${SHADER_FILE}"
        VERBATIM
    )
    target_sources(${TARGET} PRIVATE "${SHADER_OUT}")
endfunction()

# --- 1. Сборка сторонних библиотек (Sokol + Nuklear + Miniaudio) ---
add_library(third_party_libs STATIC src/third_party_impl.c)
target_include_directories(third_party_libs PUBLIC src third_party)

# Пробрасываем нужный графический API в PUBLIC, чтобы его видели и third_party_impl.c, и main.c
if(EMSCRIPTEN)
    target_compile_definitions(third_party_libs PUBLIC SOKOL_GLES3)
elseif(APPLE)
    target_compile_definitions(third_party_libs PUBLIC SOKOL_METAL)
    target_compile_options(third_party_libs PRIVATE -x objective-c -fobjc-arc)
elseif(WIN32)
    target_compile_definitions(third_party_libs PUBLIC SOKOL_D3D11)
elseif(UNIX)
    target_compile_definitions(third_party_libs PUBLIC SOKOL_GLCORE)
endif()

# --- 2. Основной исполняемый файл игры ---
add_executable(app src/main.c)
target_include_directories(app PRIVATE src)
target_include_directories(app SYSTEM PRIVATE third_party)

# Подключаем твои шейдеры (раскомментируй и укажи реальные пути к .glsl файлам)
target_sokol_shader(app src/assets/shaders/quad.glsl)


# Строгие флаги + детерминированная физика (только для твоего кода, не трогают third_party)
if(MSVC)
    target_compile_options(app PRIVATE /W4 /WX /fp:strict)
else()
    target_compile_options(app PRIVATE
        -Wall -Wextra -Werror -Wshadow -Wconversion -Wdouble-promotion
        -ffp-contract=off -fno-strict-aliasing -fwrapv
    )
    if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND NOT EMSCRIPTEN)
        target_compile_options(app PRIVATE -fsanitize=address,undefined)
        target_link_options(app PRIVATE -fsanitize=address,undefined)
    endif()
endif()

target_link_libraries(app PRIVATE third_party_libs)

# --- 3. Системные зависимости под платформы ---
if(EMSCRIPTEN)
    set_target_properties(app PROPERTIES SUFFIX ".html")
    target_link_options(app PRIVATE
        -sUSE_WEBGL2=1
        -sALLOW_MEMORY_GROWTH=1
    )
elseif(APPLE)
    target_link_libraries(app PRIVATE
        "-framework Cocoa"
        "-framework QuartzCore"
        "-framework Metal"
        "-framework MetalKit"
        "-framework AudioToolbox"
        "-framework CoreAudio"
        "-framework CoreFoundation"
    )
elseif(WIN32)
    target_link_libraries(app PRIVATE kernel32 user32 shell32 gdi32 d3d11 dxgi ole32)
elseif(UNIX)
    find_package(Threads REQUIRED)
    target_link_libraries(app PRIVATE X11 Xi Xcursor GL dl m asound Threads::Threads)
endif()
