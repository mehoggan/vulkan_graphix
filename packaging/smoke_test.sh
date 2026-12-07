#!/usr/bin/env bash
# Installs the built packages, then compiles and runs a program against them
# through pkg-config, so a package that builds but cannot be used fails here.
# The program needs no GPU: it calls the library's projectile math.
#   smoke_test.sh deb|rpm PACKAGE_DIRECTORY
set -euo pipefail

format=${1:?deb or rpm}
packages=$(cd "${2:?package directory}" && pwd)

if [ "$format" = deb ]; then
  ${SUDO:-sudo} apt-get install -y "$packages"/*.deb
else
  ${SUDO:-} dnf install -y "$packages"/*.rpm
fi

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cat >"$tmp/check.cpp" <<'CPP'
#include <cmath>

#include "vulkan_graphix/Ballistics.h"

// Flying at 3 units per second with no gravity, two seconds out is 6 along x.
int main() {
  vulkan_graphix::Ballistics::Launch launch;
  launch.m_origin = {0.0F, 0.0F, 0.0F};
  launch.m_velocity = {3.0F, 0.0F, 0.0F};
  const auto position =
      vulkan_graphix::Ballistics::positionAt(launch, 0.0F, 2.0F);
  return std::fabs(position.x - 6.0F) < 1e-5F ? 0 : 1;
}
CPP
g++ -std=c++20 "$tmp/check.cpp" -o "$tmp/check" \
  $(pkg-config --cflags --libs vulkan_graphix)
"$tmp/check"
echo "smoke test passed"
