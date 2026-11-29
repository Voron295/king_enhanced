#!/usr/bin/env bash
# Минимальная сборка FFmpeg для роликов: libavcodec с двумя распаковщиками (Indeo 5 и Cinepak) и libavutil,
# динамические библиотеки под LGPL. Игра берёт из неё заголовки при сборке и грузит библиотеку при первом ролике.
#
#   tools/ffmpeg/build.sh <префикс> [x86|x64]
#
# Windows: из оболочки MSYS2 с MSVC в PATH; вторым аргументом задаётся
# разрядность. Linux и macOS: обычная оболочка с make и компилятором (разрядность не нужна).
# Результат: <префикс>/include, <префикс>/lib, <префикс>/bin (DLL на Windows).
# Затем: cmake -DKING_FFMPEG_ROOT=<префикс> ...
set -euo pipefail

FFMPEG_VERSION=7.1.1
FFMPEG_SHA256=733984395e0dbbe5c046abda2dc49a5544e7e0e1e2366bba849222ae9e3a03b1

mkdir -p "${1:?prefix}"
prefix=$(cd "$1" && pwd)
arch=${2:-}
if [ -n "${FFMPEG_WORK:-}" ]; then
    work=$FFMPEG_WORK
else
    work=$(mktemp -d)
    trap 'rm -rf "$work"' EXIT
fi

cd "$work"
if [ ! -f ffmpeg-$FFMPEG_VERSION.tar.xz ]; then
    curl -fsSL -o ffmpeg-$FFMPEG_VERSION.tar.xz https://ffmpeg.org/releases/ffmpeg-$FFMPEG_VERSION.tar.xz
fi
# sha256sum есть в Linux и MSYS2, на macOS - shasum
if command -v sha256sum > /dev/null; then
    echo "$FFMPEG_SHA256  ffmpeg-$FFMPEG_VERSION.tar.xz" | sha256sum -c -
else
    echo "$FFMPEG_SHA256  ffmpeg-$FFMPEG_VERSION.tar.xz" | shasum -a 256 -c -
fi
rm -rf ffmpeg-$FFMPEG_VERSION
tar xf ffmpeg-$FFMPEG_VERSION.tar.xz
cd ffmpeg-$FFMPEG_VERSION

# Без GPL и nonfree: сборка остаётся под LGPL 2.1. Ассемблер x86 отключён: на кадрах 640x480 при 12 к/с он не нужен
# (на ARM опция ничего не меняет)
args=(
    --prefix="$prefix"
    --disable-everything
    --enable-decoder=indeo5,cinepak
    --disable-programs --disable-doc --disable-debug
    --disable-avformat --disable-avfilter --disable-avdevice --disable-swscale --disable-swresample
    --disable-network --disable-autodetect --disable-x86asm
    --enable-shared --disable-static
)
case "$(uname -s)" in
Darwin)
    # libavcodec ссылается на libavutil по install name: @loader_path берёт соседний файл, а не префикс сборки
    args+=(--install-name-dir=@loader_path)
    ;;
MINGW* | MSYS* | CYGWIN*)
    case "$arch" in
    x86) args+=(--arch=x86 --target-os=win32 --toolchain=msvc) ;;
    x64) args+=(--arch=x86_64 --target-os=win32 --toolchain=msvc) ;;
    *) echo "на Windows вторым аргументом нужен x86 или x64" >&2; exit 1 ;;
    esac
    ;;
esac

./configure "${args[@]}"
make -j"$(getconf _NPROCESSORS_ONLN)"
make install
