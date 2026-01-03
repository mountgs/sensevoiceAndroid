cmake_minimum_required(VERSION 3.11)   # ← 抬高
project(sensevoice-android)

set(CMAKE_CXX_STANDARD 17)
set(SENSEVOICE_ROOT ${CMAKE_SOURCE_DIR}/sense-voice)
set(SENSEVOICE_CSRC ${SENSEVOICE_ROOT}/csrc)
set(SENSEVOICE_THIRD ${SENSEVOICE_ROOT}/csrc/third-party)

# 版本号手动写死，避免 file(READ) 找不到文件
set(SENSEVOICE_VERSION "1.0.0")

# 源文件

file(GLOB SOURCE_FILES
        ${SENSEVOICE_CSRC}/*.cc
        ${SENSEVOICE_CSRC}/*.c
        ${CMAKE_SOURCE_DIR}/lib.cpp)
find_library(LOG_LIB log)

# ---------- 直接拉本地 ggml ----------
add_subdirectory(${SENSEVOICE_THIRD}/ggml ggml)

# ---------- 编译函数 ----------
function(build_sensevoice TARGET_NAME)
    add_library(${TARGET_NAME} SHARED ${SOURCE_FILES})
    target_include_directories(${TARGET_NAME} PRIVATE
            ${SENSEVOICE_CSRC}
            ${SENSEVOICE_ROOT}/ggml/include)
    target_compile_definitions(${TARGET_NAME} PRIVATE
            GGML_USE_CPU
            SENSEVOICE_VERSION="${SENSEVOICE_VERSION}")

    # ABI 优化
    if (${TARGET_NAME} STREQUAL "sensevoice_v8fp16_va")
        target_compile_options(${TARGET_NAME} PRIVATE -march=armv8.2-a+fp16)
    elseif (${TARGET_NAME} STREQUAL "sensevoice_vfpv4")
        target_compile_options(${TARGET_NAME} PRIVATE -mfpu=neon-vfpv4)
    endif ()

    # Release 瘦身
    if (NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
        target_compile_options(${TARGET_NAME} PRIVATE -O3 -fvisibility=hidden)
        target_link_options(${TARGET_NAME} PRIVATE -Wl,--gc-sections -flto)
    endif ()

    target_link_libraries(${TARGET_NAME} ggml ${LOG_LIB} android)
endfunction()

# ---------- 多 ABI 特供 ----------
if (${ANDROID_ABI} STREQUAL "arm64-v8a")
    build_sensevoice("sensevoice_v8fp16_va")
elseif (${ANDROID_ABI} STREQUAL "armeabi-v7a")
    build_sensevoice("sensevoice_vfpv4")
endif ()
build_sensevoice("sensevoice")