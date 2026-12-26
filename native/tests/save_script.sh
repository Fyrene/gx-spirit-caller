#!/bin/bash
# Run from native with the EUR data directory in build and ROM set.
set -euo pipefail
export RESOURCE_DIR=build SHUFFLE_SETUP=${SHUFFLE_SETUP:-build/map287/map.bin}
: "${ROM:?Set ROM to the private EUR cartridge image}"
work=$(mktemp -d build/save-script.XXXXXX)
echo "$work"
for action in save cancel; do
    unset GX_TEST_CANCEL_SAVE
    if [[ $action == cancel ]]; then export GX_TEST_CANCEL_SAVE=1; fi
    GX_TEST_SAVE_SCRIPT="${work#build/}/$action-host.bin" make -s -f pc.mk test-entry
    GX_TEST_SAVE_SCRIPT="${work#build/}/$action-win.bin" make -s -f pc.mk test-entry-windows
    cmp "$work/$action-host.bin" "$work/$action-win.bin"
done
