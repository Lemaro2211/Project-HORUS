#!/usr/bin/env bash
# Build the PROJECT HORUS firmware for the XMOS XU316 (U802).
#
# The firmware is the Home Assistant Voice PE XU316 firmware
# (esphome/voice-kit-xmos-firmware, XMOS FFVA reference design) at a pinned
# commit, plus the HORUS board description and one small patch from this folder.
#
# Requirements: XMOS XTC tools 15.2 or newer in PATH (source .../SetEnv),
# cmake >= 3.21, git, make, a host C compiler. Or run it in the XMOS builder
# image, as the GitHub Actions workflow does:
#   docker run --rm -v "$PWD":/work -w /work ghcr.io/xmos/xcore_builder:latest \
#     bash -l firmware/xmos/build.sh
#
# Usage: firmware/xmos/build.sh [--prepare-only]
#   --prepare-only  fetch and patch the sources, don't build (no XTC tools needed)
#
# Output in firmware/xmos/out/:
#   horus_xmos_<version>.xe             for flashing over JTAG (J801)
#   horus_xmos_<version>_upgrade.bin    for updates from the ESP32-S3 over I2C
#   horus_xmos_<version>_upgrade.bin.md5
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
UPSTREAM_URL="https://github.com/esphome/voice-kit-xmos-firmware.git"
UPSTREAM_REF="ef04d4b59d172dfbe5c85ba982bf05fcc85f77f3"   # dev, v1.3.1 + fixes
TARGET="example_ffva_int_horus_fixed_delay"
VERSION="$(cat "${HERE}/VERSION")"

SRC="${HERE}/build/src"
OUT="${HERE}/out"
# The upstream submodules use SSH URLs, use HTTPS so no GitHub key is needed.
GIT=(git -c url.https://github.com/.insteadOf=git@github.com: -c advice.detachedHead=false)

echo "==> Fetching upstream ${UPSTREAM_URL} @ ${UPSTREAM_REF:0:7}"
if [ ! -d "${SRC}/.git" ]; then
    mkdir -p "$(dirname "${SRC}")"
    "${GIT[@]}" clone --quiet "${UPSTREAM_URL}" "${SRC}"
fi
cd "${SRC}"
"${GIT[@]}" fetch --quiet origin "${UPSTREAM_REF}" 2>/dev/null || "${GIT[@]}" fetch --quiet origin
"${GIT[@]}" checkout --quiet --force "${UPSTREAM_REF}"
"${GIT[@]}" clean -fdq -e build -e build_host
"${GIT[@]}" submodule --quiet sync --recursive
"${GIT[@]}" submodule update --init --recursive --force --jobs 4

echo "==> Applying HORUS changes"
for p in "${HERE}"/patches/*.patch; do
    echo "    $(basename "$p")"
    git apply --whitespace=nowarn "$p"
done
# Patches for submodules live in patches/<submodule path>/, e.g.
# patches/modules/rtos/*.patch is applied inside modules/rtos.
while IFS= read -r p; do
    rel="${p#"${HERE}/patches/"}"
    sub="$(dirname "$rel")"
    echo "    ${rel}"
    git -C "${sub}" apply --whitespace=nowarn "$p"
done < <(find "${HERE}/patches" -mindepth 2 -name '*.patch' | sort)
BSP="src/ffva/bsp_config/HORUS"
mkdir -p "${BSP}"
cp "${HERE}/bsp/HORUS/HORUS.xn" "${HERE}/bsp/HORUS/HORUS.cmake" "${BSP}/"
# HORUS uses the Voice PE board code unchanged, only the board file differs.
cp -r src/ffva/bsp_config/NC-VOICE-KIT/platform "${BSP}/platform"
cp "${HERE}/bsp/ffva_int_horus.cmake" src/ffva/

if [ "${1:-}" = "--prepare-only" ]; then
    echo "==> Sources ready in ${SRC}"
    exit 0
fi

command -v xcc >/dev/null || { echo "ERROR: xcc not found - source the XTC tools SetEnv first" >&2; exit 1; }

echo "==> Building host tools"
cmake -S . -B build_host -G "Unix Makefiles" >/dev/null
make -C build_host -j"$(nproc)" fatfs_mkimage datapartition_mkimage >/dev/null
export PATH="${SRC}/build_host/modules/rtos/tools/fatfs_mkimage:${SRC}/build_host/modules/rtos/tools/datapartition_mkimage:${PATH}"

echo "==> Building ${TARGET}"
cmake -S . -B build -G "Unix Makefiles" --toolchain xmos_cmake_toolchain/xs3a.cmake
make -C build -j"$(nproc)" "${TARGET}" "create_upgrade_img_${TARGET}" "make_data_partition_${TARGET}"

mkdir -p "${OUT}"
cp "build/${TARGET}.xe" "${OUT}/horus_xmos_${VERSION}.xe"
cp "build/${TARGET}_upgrade.bin" "${OUT}/horus_xmos_${VERSION}_upgrade.bin"
cp "build/${TARGET}_data_partition.bin" "${OUT}/horus_xmos_${VERSION}_data_partition.bin"
(cd "${OUT}" && md5sum "horus_xmos_${VERSION}_upgrade.bin" > "horus_xmos_${VERSION}_upgrade.bin.md5")
cp LICENSE.rst "${OUT}/LICENSE-XMOS.rst"

echo "==> Done:"
ls -l "${OUT}"
