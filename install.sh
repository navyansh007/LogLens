#!/bin/sh
# Installs the latest LogLens release.
#
#   curl -fsSL https://raw.githubusercontent.com/navyansh007/LogLens/main/install.sh | sh
#
# Set INSTALL_DIR to choose where the binary goes.

set -e

REPO="navyansh007/LogLens"

os=$(uname -s)
arch=$(uname -m)
case "$os-$arch" in
  Linux-x86_64 | Linux-amd64) target="linux-x86_64" ;;
  Linux-aarch64 | Linux-arm64) target="linux-arm64" ;;
  Darwin-arm64) target="macos-arm64" ;;
  *)
    echo "No prebuilt LogLens for $os $arch."
    echo "Build it from source: https://github.com/$REPO#build-from-source"
    exit 1
    ;;
esac

if ! command -v curl > /dev/null; then
  echo "curl is needed to install LogLens."
  exit 1
fi

url="https://github.com/$REPO/releases/latest/download"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

echo "Downloading loglens for $target..."
curl -fsSL "$url/loglens-$target.tar.gz" -o "$tmp/loglens.tar.gz"
curl -fsSL "$url/sha256sums.txt" -o "$tmp/sha256sums.txt"

expected=$(grep "loglens-$target.tar.gz" "$tmp/sha256sums.txt" | cut -d ' ' -f 1)
if command -v sha256sum > /dev/null; then
  actual=$(sha256sum "$tmp/loglens.tar.gz" | cut -d ' ' -f 1)
else
  actual=$(shasum -a 256 "$tmp/loglens.tar.gz" | cut -d ' ' -f 1)
fi
if [ "$expected" != "$actual" ]; then
  echo "Checksum does not match, stopping."
  exit 1
fi

tar -xzf "$tmp/loglens.tar.gz" -C "$tmp"

if ! "$tmp/loglens" --version > /dev/null 2>&1; then
  echo "The downloaded binary does not run on this system."
  echo "Build it from source: https://github.com/$REPO#build-from-source"
  exit 1
fi

if [ -n "$INSTALL_DIR" ]; then
  dir="$INSTALL_DIR"
elif [ -w /usr/local/bin ]; then
  dir="/usr/local/bin"
elif command -v sudo > /dev/null; then
  dir="/usr/local/bin"
  use_sudo=1
else
  dir="$HOME/.local/bin"
fi

if [ -n "$use_sudo" ]; then
  echo "Installing to $dir (needs sudo)..."
  sudo mkdir -p "$dir"
  sudo install -m 755 "$tmp/loglens" "$dir/loglens"
else
  mkdir -p "$dir"
  install -m 755 "$tmp/loglens" "$dir/loglens"
fi

echo "Installed $("$dir/loglens" --version) to $dir/loglens"
case ":$PATH:" in
  *":$dir:"*) ;;
  *) echo "Add $dir to your PATH to run loglens from anywhere." ;;
esac
