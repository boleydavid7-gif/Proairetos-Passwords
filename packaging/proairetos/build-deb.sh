#!/usr/bin/env bash
set -euo pipefail
source /etc/os-release
[[ "${ID:-}" == ubuntu && "${VERSION_ID:-}" == 26.04 && "$(dpkg --print-architecture)" == amd64 ]] || { echo 'Requires Ubuntu 26.04 amd64' >&2; exit 1; }
cd "$(git rev-parse --show-toplevel)"
root="$PWD"
build="$root/build-proairetos"
stage="$(mktemp -d)"
trap 'rm -rf "$stage"' EXIT
cmake -S "$root" -B "$build" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/opt/proairetos-passwords -DPROAIRETOS_PASSWORDS=ON -DKEEPASSXC_BUILD_TYPE=Snapshot -DWITH_TESTS=ON -DWITH_GUI_TESTS=OFF -DKPXC_FEATURE_DOCS=OFF
cmake --build "$build" --parallel "${JOBS:-2}"
# Fail closed if an upstream unit test fails; use an isolated HOME and config.
mkdir -p "$stage/test-home"
env -u WAYLAND_DISPLAY -u WAYLAND_SOCKET LANG=C.UTF-8 LC_ALL=C.UTF-8 QT_QPA_PLATFORM=xcb HOME="$stage/test-home" XDG_CONFIG_HOME="$stage/test-home/config" XDG_STATE_HOME="$stage/test-home/state" XDG_CACHE_HOME="$stage/test-home/cache" xvfb-run -a ctest --test-dir "$build" --output-on-failure
pkg="$stage/package"
DESTDIR="$pkg" cmake --install "$build"
install -d "$pkg/usr/bin" "$pkg/usr/share/applications" "$pkg/usr/share/icons/hicolor/scalable/apps" "$pkg/DEBIAN"
# Private install prefix keeps all upstream binaries and resources out of system KeePassXC locations.
ln -s /opt/proairetos-passwords/bin/keepassxc "$pkg/usr/bin/proairetos-passwords"
install -m644 packaging/proairetos/org.proairetos.Passwords.desktop "$pkg/usr/share/applications/"
install -m644 packaging/proairetos/org.proairetos.Passwords.svg "$pkg/usr/share/icons/hicolor/scalable/apps/"
# Derive linked library dependencies on the target OS instead of hard-coding Qt/Botan ABI names.
mkdir -p "$stage/debian"
cat > "$stage/debian/control" <<'CONTROL'
Source: proairetos-passwords
Section: utils
Priority: optional
Maintainer: ProairetOS maintainers <support@proairetos.com>

Package: proairetos-passwords
Architecture: amd64
Description: ProairetOS Passwords development build
CONTROL
deps="$(cd "$stage" && dpkg-shlibdeps -O -e"$pkg/opt/proairetos-passwords/bin/keepassxc" -e"$pkg/opt/proairetos-passwords/bin/keepassxc-cli" | sed -n 's/^shlibs:Depends=//p')"
[[ -n "$deps" ]]
version="0.1.0~dev.$(git rev-list --count HEAD)+$(git rev-parse --short HEAD)"
cat > "$pkg/DEBIAN/control" <<CONTROL
Package: proairetos-passwords
Version: $version
Architecture: amd64
Maintainer: ProairetOS maintainers <support@proairetos.com>
Depends: $deps, qt6-wayland
Section: utils
Priority: optional
Description: ProairetOS Passwords development build
 Native encrypted KDBX vault manager based on KeePassXC.
 Development snapshot; use disposable test vaults only.
CONTROL
install -d "$pkg/usr/share/doc/proairetos-passwords"
for license in COPYING LICENSE LICENSE.GPL-2 LICENSE.GPL-3; do
  if [[ -f "$license" ]]; then install -m644 "$license" "$pkg/usr/share/doc/proairetos-passwords/"; fi
done
install -m644 docs/PROAIRETOS_PASSWORDS.md "$pkg/usr/share/doc/proairetos-passwords/"
mkdir -p "$root/dist"
dpkg-deb --root-owner-group --build "$pkg" "$root/dist/proairetos-passwords_${version}_amd64.deb"
