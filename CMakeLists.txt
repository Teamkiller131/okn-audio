cmake_minimum_required(VERSION 3.20)
project(okn-audio LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(MSVC)
    add_compile_options(/FS)
endif()

option(BUILD_SAMPLES "Build samples" OFF)
option(BUILD_TESTS   "Build tests"   ON)

# Feature toggles
option(OKN_AUDIO_ENABLE_STREAMING      "Enable streaming (BGM/VO long audio)" ON)
option(OKN_AUDIO_ENABLE_DSP            "Enable DSP/effects chain" ON)
option(OKN_AUDIO_ENABLE_SPATIAL        "Enable spatialization/HRTF" ON)
option(OKN_AUDIO_ENABLE_BACKENDS       "Enable platform backends" ON)
option(OKN_AUDIO_ENABLE_HOTRELOAD      "Enable hot reload" ON)
option(OKN_AUDIO_ENABLE_DRM            "Enable DRM/encrypted streams" ON)
option(OKN_AUDIO_ENABLE_CLI            "Enable CLI tools" ON)
option(OKN_AUDIO_ENABLE_PROFILE_HOOKS  "Enable profile hooks" ON)
option(OKN_AUDIO_ENABLE_LOG_HOOKS      "Enable log hooks" ON)
option(OKN_AUDIO_ENABLE_MEMORY_HOOKS   "Enable memory allocator hooks" ON)

file(GLOB_RECURSE ${PROJECT_NAME}_SRC
        CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(${PROJECT_NAME} STATIC ${${PROJECT_NAME}_SRC})
target_include_directories(${PROJECT_NAME} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(${PROJECT_NAME} PUBLIC okn-core-interfaces okn-math okn-platform)

# ── miniaudio detection ──
find_file(MINIAUDIO_HEADER miniaudio.h)
if(MINIAUDIO_HEADER)
    message(STATUS "Found miniaudio: ${MINIAUDIO_HEADER}")
    get_filename_component(MINIAUDIO_INCLUDE_DIR "${MINIAUDIO_HEADER}" DIRECTORY)
    target_include_directories(${PROJECT_NAME} PRIVATE "${MINIAUDIO_INCLUDE_DIR}")
    target_compile_definitions(${PROJECT_NAME} PUBLIC OKN_AUDIO_HAS_MINIAUDIO=1)
else()
    message(WARNING "miniaudio not found, audio backend will be a stub")
endif()

# ── stb (stb_vorbis) for OGG/Vorbis decoding (miniaudio has no built-in Vorbis) ──
find_package(Stb QUIET)
if(Stb_FOUND)
    target_include_directories(${PROJECT_NAME} PRIVATE ${Stb_INCLUDE_DIR})
    target_compile_definitions(${PROJECT_NAME} PUBLIC OKN_AUDIO_HAS_STB=1)
else()
    message(WARNING "stb not found; OGG/Vorbis decoding will be a stub")
endif()

# Compile definitions
if(OKN_AUDIO_ENABLE_STREAMING)
    target_compile_definitions(${PROJECT_NAME} PUBLIC OKN_AUDIO_ENABLE_STREAMING=1)
endif()
if(OKN_AUDIO_ENABLE_DSP)
    target_compile_definitions(${PROJECT_NAME} PUBLIC OKN_AUDIO_ENABLE_DSP=1)
endif()
if(OKN_AUDIO_ENABLE_SPATIAL)
    target_compile_definitions(${PROJECT_NAME} PUBLIC OKN_AUDIO_ENABLE_SPATIAL=1)
endif()
if(OKN_AUDIO_ENABLE_BACKENDS)
    target_compile_definitions(${PROJECT_NAME} PUBLIC OKN_AUDIO_ENABLE_BACKENDS=1)
endif()
if(OKN_AUDIO_ENABLE_HOTRELOAD)
    target_compile_definitions(${PROJECT_NAME} PUBLIC OKN_AUDIO_ENABLE_HOTRELOAD=1)
endif()
if(OKN_AUDIO_ENABLE_DRM)
    target_compile_definitions(${PROJECT_NAME} PUBLIC OKN_AUDIO_ENABLE_DRM=1)
endif()
if(OKN_AUDIO_ENABLE_CLI)
    target_compile_definitions(${PROJECT_NAME} PUBLIC OKN_AUDIO_ENABLE_CLI=1)
endif()
if(OKN_AUDIO_ENABLE_PROFILE_HOOKS)
    target_compile_definitions(${PROJECT_NAME} PUBLIC OKN_AUDIO_ENABLE_PROFILE_HOOKS=1)
endif()
if(OKN_AUDIO_ENABLE_LOG_HOOKS)
    target_compile_definitions(${PROJECT_NAME} PUBLIC OKN_AUDIO_ENABLE_LOG_HOOKS=1)
endif()
if(OKN_AUDIO_ENABLE_MEMORY_HOOKS)
    target_compile_definitions(${PROJECT_NAME} PUBLIC OKN_AUDIO_ENABLE_MEMORY_HOOKS=1)
endif()

# Samples
if(BUILD_SAMPLES)
    add_subdirectory(samples)
endif()

# Tests
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
