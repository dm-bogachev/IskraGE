# All external dependencies are downloaded and built using CMake's FetchContent module.
include(FetchContent)

# If the archive is already unpacked/downloaded, CMake should not change the file dates
# (otherwise, unnecessary re-builds occur). This is the behavior of CMake >= 3.24.
cmake_policy(SET CMP0135 NEW)

function(iskra_check_sha256 dependency_name sha256)
    string(LENGTH "${sha256}" sha256_length)
    if(NOT sha256_length EQUAL 64 OR NOT "${sha256}" MATCHES "^[0-9a-fA-F]+$")
        message(FATAL_ERROR
            "${dependency_name} SHA256 should be exactly 64 hex characters without the 'sha256:' prefix "
            "(current length: ${sha256_length})")
    endif()
endfunction()

# ---------- SDL3 ----------
# Version can be found at https://github.com/libsdl-org/SDL/releases (release-3.x.y tag)
set(ISKRA_SDL_VERSION "3.4.22")
set(ISKRA_SDL_SHA256  "a1835e60125cce9a84ebc6f8cc45895b548d6d4303ff6a35567440b21d3d0fe8")

# What we build in SDL: only the library, statically, without tests and examples.
set(SDL_SHARED   OFF CACHE BOOL "" FORCE)
set(SDL_STATIC   ON  CACHE BOOL "" FORCE)
set(SDL_TESTS    OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)

iskra_check_sha256(SDL3 "${ISKRA_SDL_SHA256}")

FetchContent_Declare(
    SDL3
    URL      https://github.com/libsdl-org/SDL/releases/download/release-${ISKRA_SDL_VERSION}/SDL3-${ISKRA_SDL_VERSION}.zip
    URL_HASH SHA256=${ISKRA_SDL_SHA256}
    DOWNLOAD_DIR ${CMAKE_SOURCE_DIR}/download   # cache for archives
    SOURCE_DIR   ${CMAKE_SOURCE_DIR}/external/SDL  # unpacked source files
)

FetchContent_MakeAvailable(SDL3)