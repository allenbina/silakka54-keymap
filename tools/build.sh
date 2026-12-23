#!/usr/bin/env bash
# Build the firmware in Docker: one UF2 per half.
# Usage (Git Bash, Docker Desktop running): tools/build.sh
set -euo pipefail
export MSYS_NO_PATHCONV=1
repo="$(cd "$(dirname "$0")/.." && (pwd -W 2>/dev/null || pwd))"

docker run --rm -v vial-qmk-src:/src -v "$repo:/repo" ghcr.io/qmk/qmk_cli:latest bash -c '
set -euo pipefail
commit=dd43959ae5c08d8a28d38a1acf7b04e86b14a344
git config --global --add safe.directory "*"
if [ ! -d /src/vial-qmk/.git ]; then
    git init -q /src/vial-qmk
    git -C /src/vial-qmk remote add origin https://github.com/vial-kb/vial-qmk.git
fi
cd /src/vial-qmk
git fetch -q --depth 1 origin "$commit"
git checkout -q -f "$commit"
git submodule update --init --depth 1 lib/chibios lib/chibios-contrib lib/pico-sdk lib/printf
rm -rf keyboards/silakka54/keymaps/corne
cp -r /repo/firmware/keymaps/corne keyboards/silakka54/keymaps/
for side in left right; do
    rm -rf .build
    make -j"$(nproc)" silakka54:corne EXTRAFLAGS=-DINIT_EE_HANDS_${side^^}
    cp .build/silakka54_corne.uf2 /repo/firmware/silakka54_corne_${side}.uf2
done
'
