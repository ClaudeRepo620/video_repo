#!/bin/bash
# Install the Bloodshot copy in this folder on Linux x86-64 (written for Ubuntu 24.04). Safe to re-run.
#   bash engine/bloodshot/install.sh
# Uses sudo for apt when not root. Downloads the pinned Blood compiler and wgpu-native from GitHub.
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
WGPU_SHA=95a4d90c071005a98d03eab348beaa6b07e16eb00d1dcdb9f8348f75eb97ec5a
SUDO=; [ "$(id -u)" = 0 ] || SUDO=sudo
$SUDO apt-get update -qq
$SUDO env DEBIAN_FRONTEND=noninteractive apt-get install -y -qq --no-install-recommends \
  ca-certificates curl unzip python3 ffmpeg clang-19 glslc pkg-config util-linux \
  libwayland-dev libxcb1-dev libxkbcommon-dev libfontconfig-dev libharfbuzz-dev libfreetype-dev libfribidi-dev \
  libicu-dev libglu1-mesa-dev libcairo2-dev libpng-dev zlib1g-dev \
  libavcodec-dev libavformat-dev libavutil-dev libavfilter-dev libswscale-dev libswresample-dev libavdevice-dev \
  libvulkan-dev mesa-vulkan-drivers fonts-noto-core fonts-dejavu-core fonts-liberation >/dev/null
# Bloodshot needs a clang with C23 #embed; Ubuntu's default clang 18 lacks it.
mkdir -p ~/cc ~/.local/opt/wgpu-29; ln -sf /usr/bin/clang-19 ~/cc/clang
if [ ! -f ~/.local/opt/wgpu-29/lib/libwgpu_native.a ]; then
  Z=$(mktemp); curl -fsSL -o "$Z" https://github.com/gfx-rs/wgpu-native/releases/download/v29.0.1.1/wgpu-linux-x86_64-release.zip
  echo "$WGPU_SHA  $Z" | sha256sum -c - >/dev/null; unzip -qo "$Z" -d ~/.local/opt/wgpu-29; rm "$Z"
fi
export PATH=~/cc:$PATH; cd "$HERE/upstream"; ./scripts/bloodshot setup
cp "$HERE"/films/*.blood src/examples/flagship/
echo "Ready: cd $HERE/upstream && export PATH=~/cc:\$PATH BLOODSHOT_TRACE=cpu"
