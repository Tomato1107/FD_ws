#!/usr/bin/env bash
set -euo pipefail
project=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
if [[ $(uname -s) != Linux ]]; then
  echo "Build this project on Ubuntu. Windows builds belong to FD_rust." >&2
  exit 1
fi
cd "$project"
if ! command -v cargo >/dev/null; then
  private_toolchain="$HOME/.local/share/fd-ubuntu-build"
  export CARGO_HOME="$private_toolchain/cargo"
  export RUSTUP_HOME="$private_toolchain/rustup"
  export PATH="$CARGO_HOME/bin:$PATH"
fi
# User-local development headers are used when administrator installation is unavailable.
private_pkgconfig="$HOME/.local/share/fd-ubuntu-build/sysroot/usr/lib/$(gcc -dumpmachine)/pkgconfig"
if [[ -d "$private_pkgconfig" ]]; then
  export PKG_CONFIG_PATH="$private_pkgconfig${PKG_CONFIG_PATH:+:$PKG_CONFIG_PATH}"
fi
# Keep Linux build output off Windows/NTFS and away from the Windows Rust cache.
export CARGO_TARGET_DIR="${CARGO_TARGET_DIR:-$HOME/.cache/fd-ubuntu-build/target}"
case "${1:-build}" in
  check)
    cargo fmt --all -- --check
    cargo clippy --all-targets --locked -- -D warnings
    cargo test --all-targets --locked
    ;;
  build)
    cargo build --release --locked --bin fd-ubuntu
    mkdir -p "$project/dist"
    install -m755 "$CARGO_TARGET_DIR/release/fd-ubuntu" "$project/dist/fd-ubuntu"
    ;;
  *) echo "Usage: ./build.sh [check|build]" >&2; exit 2 ;;
esac
