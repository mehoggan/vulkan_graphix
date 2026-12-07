#!/usr/bin/env bash
# Builds the library from this checkout and packages it two ways:
#
#   libvulkan-graphix        the shared library
#   libvulkan-graphix-dev    headers, the .so link, the static library and
#   (-devel on rpm)          the pkg-config file
#
# The tutorials and the vulkan_earth game are not packaged: only the library
# is built and installed.
#
#   build_packages.sh deb|rpm OUTPUT_DIRECTORY
#
# Needs the Vulkan, X11, glm and gtest development packages, the autotools,
# and nfpm on PATH. The version comes from packaging/version.sh.
set -euo pipefail

format=${1:-}
output=${2:-}
if { [ "$format" != deb ] && [ "$format" != rpm ]; } || [ -z "$output" ]; then
  echo "usage: $0 deb|rpm OUTPUT_DIRECTORY" >&2
  exit 2
fi

root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"
mkdir -p "$output"
output=$(cd "$output" && pwd)

export VERSION
VERSION=$(packaging/version.sh)
case "$(uname -m)" in
  x86_64) export ARCH=amd64 ;;
  aarch64) export ARCH=arm64 ;;
  *) export ARCH=$(uname -m) ;;
esac

if [ "$format" = deb ]; then
  libdir=/usr/lib/$(dpkg-architecture -qDEB_HOST_MULTIARCH)
  dev_suffix=dev
  lib_depends=("libc6" "libstdc++6" "libgcc-s1" "libvulkan1" "libx11-6")
  dev_depends=("libvulkan-dev" "libx11-dev" "libglm-dev" "libgtest-dev")
  lib_pin="libvulkan-graphix (= ${VERSION})"
else
  libdir=/usr/lib64
  dev_suffix=devel
  lib_depends=("glibc" "libstdc++" "libgcc" "vulkan-loader" "libX11")
  dev_depends=("vulkan-loader-devel" "libX11-devel" "glm-devel" "gtest-devel")
  lib_pin="libvulkan-graphix = ${VERSION}"
fi

work="$root/build-package-$format"
stage="$work/stage"
rm -rf "$work"
mkdir -p "$work"

autoreconf -fi
# configure also checks for what the game needs, and for glm through a
# glm.pc that Rocky Linux's glm-devel does not ship. glm is header-only in
# the default include path, so give those checks values and skip them; only
# the library is built here.
(cd "$work" && "$root/configure" --prefix=/usr --libdir="$libdir" \
  GLM_CFLAGS=-I/usr/include GLM_LIBS=-lm \
  VULKAN_EARTH_SDL_CFLAGS=-DUNUSED VULKAN_EARTH_SDL_LIBS=-lm \
  VULKAN_EARTH_XRANDR_CFLAGS=-DUNUSED VULKAN_EARTH_XRANDR_LIBS=-lm \
  >configure.log 2>&1) || { cat "$work/configure.log"; exit 1; }
make -C "$work/lib" -j"$(nproc)"
make -C "$work/lib" install DESTDIR="$stage"
make -C "$work" install-headers install-pkgconfigDATA DESTDIR="$stage"
find "$stage" -name '*.la' -delete

yaml_list() {
  local item
  for item in "$@"; do
    printf '  - "%s"\n' "$item"
  done
}

lib_files="" dev_files=""
for path in "$stage$libdir"/libvulkan_graphix.so.*; do
  name=$(basename "$path")
  if [ -L "$path" ]; then
    lib_files+="  - src: $(readlink "$path")
    dst: $libdir/$name
    type: symlink
"
  else
    lib_files+="  - src: $path
    dst: $libdir/$name
"
  fi
done
dev_files+="  - src: $(readlink "$stage$libdir/libvulkan_graphix.so")
    dst: $libdir/libvulkan_graphix.so
    type: symlink
  - src: $stage/usr/include/vulkan_graphix
    dst: /usr/include/vulkan_graphix
    type: tree
  - src: $stage$libdir/pkgconfig/vulkan_graphix.pc
    dst: $libdir/pkgconfig/vulkan_graphix.pc
"
if [ -f "$stage$libdir/libvulkan_graphix.a" ]; then
  dev_files+="  - src: $stage$libdir/libvulkan_graphix.a
    dst: $libdir/libvulkan_graphix.a
"
fi

common="arch: ${ARCH}
platform: linux
version: \"${VERSION}\"
version_schema: none
priority: optional
maintainer: Matthew Hoggan <mehoggan@gmail.com>
homepage: https://github.com/mehoggan/vulkan_graphix"

cat >"$work/nfpm-lib.yaml" <<YAML
name: libvulkan-graphix
section: libs
${common}
description: |
  A Vulkan renderer: instance, device and swapchain bring-up behind a
  surface abstraction (X11 or headless), frame loop, resources, text,
  cameras and geometry helpers.
depends:
$(yaml_list "${lib_depends[@]}")
contents:
${lib_files}scripts:
  postinstall: ${root}/packaging/ldconfig.sh
  postremove: ${root}/packaging/ldconfig.sh
YAML

cat >"$work/nfpm-dev.yaml" <<YAML
name: libvulkan-graphix-${dev_suffix}
section: libdevel
${common}
description: |
  Headers, the development link and the pkg-config file for
  libvulkan-graphix.
depends:
  - "${lib_pin}"
$(yaml_list "${dev_depends[@]}")
contents:
${dev_files}
YAML

for config in lib dev; do
  nfpm package --config "$work/nfpm-$config.yaml" --packager "$format" \
    --target "$output"
done
ls -l "$output"
