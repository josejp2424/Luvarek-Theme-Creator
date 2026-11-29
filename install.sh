#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
cmake --install "${BUILD_DIR:-$ROOT/build}" "$@"
