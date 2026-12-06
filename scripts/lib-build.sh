#!/usr/bin/env bash
# Common functions for building on Linux and WSL. Connected via `source`.

iskra_require_cmake() {
    command -v cmake >/dev/null 2>&1 || { echo "ERROR: cmake not found." >&2; exit 1; }
    local have need=3.24
    have="$(cmake --version | head -n1 | awk '{print $3}')"
    # sort -V sorts by version; if the smaller of the two is not need, then have < need
    if [ "$(printf '%s\n%s\n' "$need" "$have" | sort -V | head -n1)" != "$need" ]; then
        echo "ERROR: CMake >= $need required, found $have." >&2
        exit 1
    fi
}

# iskra_build <src_dir> <build_dir> <config> [additional cmake arguments...]
iskra_build() {
    local src="$1" build="$2" config="$3"
    shift 3

    iskra_require_cmake

    echo "==> Configuration: $build ($config)"
    cmake -S "$src" -B "$build" -DCMAKE_BUILD_TYPE="$config" "$@"

    echo "==> Build: $config"
    cmake --build "$build" -j "$(nproc)"
}