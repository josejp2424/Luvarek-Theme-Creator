#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
MODE=${QT_MODE:-auto}; PREFIX=${QT_ROOT:-${QT_PREFIX:-}}; CONFIG=${Qt6_DIR:-}; JOBS=${JOBS:-$(getconf _NPROCESSORS_ONLN || echo 2)}
case "$MODE" in auto|system|essora) ;; *) echo 'QT_MODE must be auto, system or essora' >&2; exit 2;; esac
[[ $JOBS =~ ^[1-9][0-9]*$ ]] || exit 2
find_qt(){ local x; for x in "$1"/lib/cmake/Qt6/Qt6Config.cmake "$1"/lib64/cmake/Qt6/Qt6Config.cmake "$1"/lib/*/cmake/Qt6/Qt6Config.cmake "$1"/lib/qt6/lib/cmake/Qt6/Qt6Config.cmake; do if [[ -f $x ]]; then dirname "$x"; return; fi; done; return 1; }
if [[ -n $PREFIX ]]; then CONFIG=$(find_qt "$PREFIX") || { echo "Qt6 SDK not found: $PREFIX" >&2; exit 1; }
elif [[ -n $CONFIG ]]; then [[ -f $CONFIG/Qt6Config.cmake ]] || { echo 'Invalid Qt6_DIR' >&2; exit 1; }
elif [[ $MODE == essora ]]; then PREFIX=/opt/essora/qt6; CONFIG=$(find_qt "$PREFIX") || { echo 'Essora Qt6 SDK not found' >&2; exit 1; }
elif [[ $MODE == auto ]] && CONFIG=$(find_qt /opt/essora/qt6); then PREFIX=/opt/essora/qt6
elif [[ $MODE == system ]]; then CONFIG=$(find_qt /usr) || { echo 'System Qt6 SDK not found' >&2; exit 1; }; PREFIX=/usr
else CONFIG=''; for cmd in qtpaths6 qmake6; do if command -v "$cmd" >/dev/null; then p=$($cmd --query QT_INSTALL_PREFIX 2>/dev/null || $cmd -query QT_INSTALL_PREFIX 2>/dev/null || true); if [[ -n $p ]] && CONFIG=$(find_qt "$p"); then PREFIX=$p; break; fi; fi; done; fi
BUILD=${BUILD_DIR:-$ROOT/build}; mkdir -p "$BUILD"; BUILD=$(cd "$BUILD" && pwd)
identity="$MODE|$PREFIX|$CONFIG|${CMAKE_PREFIX_PATH:-}"
if [[ -f $BUILD/.studio-qt && $(cat "$BUILD/.studio-qt") != "$identity" ]]; then echo 'Qt SDK changed: select another BUILD_DIR.' >&2; exit 1; fi
printf '%s\n' "$identity" > "$BUILD/.studio-qt"
args=(-DCMAKE_BUILD_TYPE=Release "-DCMAKE_INSTALL_PREFIX=${INSTALL_PREFIX:-/usr}" -DBUILD_TESTING=ON)
[[ -z $CONFIG ]] || args+=("-DQt6_DIR=$CONFIG")
if [[ -n $PREFIX && $PREFIX != /usr ]]; then args+=("-DCMAKE_PREFIX_PATH=$PREFIX" "-DCMAKE_INSTALL_RPATH=$PREFIX/lib;$PREFIX/lib64;$PREFIX/lib/$(gcc -dumpmachine 2>/dev/null || true)"); elif [[ -n $CONFIG && $CONFIG != /usr/* ]]; then libdir=$(realpath "$CONFIG/../.."); args+=("-DCMAKE_INSTALL_RPATH=$libdir"); fi
cmake -S "$ROOT" -B "$BUILD" "${args[@]}" "$@"
cmake --build "$BUILD" --parallel "$JOBS"
ctest --test-dir "$BUILD" --output-on-failure
case ${PACKAGE_DEB:-auto} in 0) ;; 1) "$ROOT/package-deb.sh" "$BUILD" "$PREFIX" "$CONFIG";; auto) if [[ -f /etc/debian_version ]] && command -v dpkg-deb >/dev/null; then "$ROOT/package-deb.sh" "$BUILD" "$PREFIX" "$CONFIG"; fi;; *) exit 2;; esac
