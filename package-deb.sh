#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
BUILD=$(realpath "$1"); PREFIX=${2:-}; CONFIG=${3:-}; VERSION=$(cat "$ROOT/VERSION"); ARCH=$(dpkg --print-architecture)
STAGE=$(mktemp -d); trap 'rm -rf -- "$STAGE"' EXIT
DESTDIR="$STAGE" cmake --install "$BUILD" --prefix /usr
mkdir -p "$STAGE/DEBIAN" "$ROOT/output"
# Qt from the distribution: calculate dependencies using dpkg-shlibdeps. Custom SDKs
# must supply their own runtime package name, or explicitly opt out of Debian packaging.
if [[ -z $PREFIX || $PREFIX == /usr ]] && [[ -z $CONFIG || $CONFIG == /usr/* ]]; then
  mkdir -p "$STAGE/debian"; printf 'Source: luvarek-theme-creator\n\nPackage: luvarek-theme-creator\nArchitecture: any\nDescription: Theme creator\n' > "$STAGE/debian/control"
  deps=$(cd "$STAGE" && dpkg-shlibdeps -O -eusr/bin/luvarek-theme-creator -eusr/bin/luvarek-studio-gtk-probe | sed -n 's/^shlibs:Depends=//p')
  rm -rf "$STAGE/debian"
else
  qtdep=${QT_DEB_DEPENDS:-}; if [[ -z $qtdep && $PREFIX == /opt/essora/qt6 ]] && dpkg-query -W -f='${Status}' essora-qt6 2>/dev/null | grep -q 'install ok installed'; then qtdep=essora-qt6; fi
  [[ -n $qtdep ]] || { echo 'For a private Qt SDK set QT_DEB_DEPENDS to its runtime package, or use PACKAGE_DEB=0.' >&2; exit 1; }
  # Non-Qt shared libraries are still resolved against distro metadata.
  mkdir -p "$STAGE/debian"; printf 'Source: luvarek-theme-creator\n\nPackage: luvarek-theme-creator\nArchitecture: any\nDescription: Theme creator\n' > "$STAGE/debian/control"
  libdir=${PREFIX:+$PREFIX/lib}; [[ -n $libdir ]] || libdir=$(realpath "$CONFIG/../..")
  deps=$(cd "$STAGE" && dpkg-shlibdeps --ignore-missing-info -l"$libdir" -O -eusr/bin/luvarek-theme-creator -eusr/bin/luvarek-studio-gtk-probe | sed -n 's/^shlibs:Depends=//p')
  rm -rf "$STAGE/debian"; deps="${deps:+$deps, }$qtdep"
fi
cat > "$STAGE/DEBIAN/control" <<CONTROL
Package: luvarek-theme-creator
Version: $VERSION
Architecture: $ARCH
Maintainer: Essora Project
Section: utils
Priority: optional
Installed-Size: $(du -sk "$STAGE/usr" | cut -f1)
Depends: $deps
Recommends: libgtk-3-0t64 | libgtk-3-0, python3, tar
Description: Standalone Luvarek desktop theme creator
 Edit global theme manifests, generate GTK3 themes and Qt6 palettes,
 preview colours and create optional Neon icon variants.
CONTROL
dpkg-deb --root-owner-group --build "$STAGE" "$ROOT/output/luvarek-theme-creator_${VERSION}_${ARCH}.deb"
