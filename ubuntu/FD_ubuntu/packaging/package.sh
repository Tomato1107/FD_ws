#!/usr/bin/env bash
set -euo pipefail
project=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
if [[ $(uname -s) != Linux || $(dpkg --print-architecture) != amd64 ]]; then
  echo "Package on Ubuntu x86_64." >&2
  exit 1
fi
version=0.1.3
release="${1:-$project/dist/packages}"
mkdir -p "$release"
release=$(cd "$release" && pwd)
binary="$project/dist/fd-ubuntu"
test -x "$binary"
stage=$(mktemp -d)
trap 'rm -rf -- "$stage"' EXIT
bundle="$stage/FD-Ubuntu-$version-ubuntu22.04-x86_64"
mkdir -p "$bundle"
install -m755 "$binary" "$bundle/fd-ubuntu"
install -m644 "$project/README.md" "$bundle/README.md"
install -m644 "$project/assets/fd-ubuntu.png" "$bundle/fd-ubuntu.png"
install -m644 "$project/packaging/fd-ubuntu.desktop" "$bundle/fd-ubuntu.desktop"
cat > "$bundle/run.sh" <<'RUN'
#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
exec ./fd-ubuntu "$@"
RUN
chmod 755 "$bundle/run.sh"
(cd "$bundle" && sha256sum fd-ubuntu fd-ubuntu.png README.md > SHA256SUMS)
tar -C "$stage" -czf "$release/FD-Ubuntu-$version-ubuntu22.04-x86_64.tar.gz" "$(basename "$bundle")"
deb="$stage/deb"
mkdir -p "$deb/DEBIAN" "$deb/usr/bin" "$deb/usr/share/applications" "$deb/usr/share/icons/hicolor/32x32/apps" "$deb/usr/share/doc/fd-ubuntu"
install -m755 "$binary" "$deb/usr/bin/fd-ubuntu"
install -m644 "$project/packaging/fd-ubuntu.desktop" "$deb/usr/share/applications/fd-ubuntu.desktop"
install -m644 "$project/assets/fd-ubuntu.png" "$deb/usr/share/icons/hicolor/32x32/apps/fd-ubuntu.png"
install -m644 "$project/README.md" "$deb/usr/share/doc/fd-ubuntu/README.md"
cat > "$deb/DEBIAN/control" <<CONTROL
Package: fd-ubuntu
Version: $version
Section: electronics
Priority: optional
Architecture: amd64
Maintainer: Local FD Reconstruction <local@localhost>
Depends: libc6 (>= 2.35), libgcc-s1, libstdc++6, libudev1, libgtk-3-0, libgl1, libegl1, libx11-6, libxcursor1, libxrandr2, libxi6, libxkbcommon0, libxkbcommon-x11-0, libwayland-client0, fonts-noto-cjk, xdg-desktop-portal, xdg-desktop-portal-gnome | xdg-desktop-portal-gtk
Installed-Size: $(du -sk "$deb/usr" | cut -f1)
Description: FD servo assistant for Ubuntu 22.04
 Independent Linux desktop adaptation of the FD reconstruction.
 Supports SCServo, PWM and Modbus. Hardware validation remains required.
CONTROL
dpkg-deb --root-owner-group --build "$deb" "$release/fd-ubuntu_${version}_amd64.deb"
tar -C "$(dirname "$project")" --exclude='FD_ubuntu/target' --exclude='FD_ubuntu/dist' --exclude='FD_ubuntu/build' --exclude='FD_ubuntu/.impeccable' -czf "$release/FD-Ubuntu-$version-source.tar.gz" "$(basename "$project")"
(cd "$release" && sha256sum ./*.deb ./*.tar.gz > SHA256SUMS)
printf 'Packages saved in %s\n' "$release"
