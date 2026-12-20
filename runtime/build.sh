#!/bin/sh
# SPDX-License-Identifier: AGPL-3.0-only
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
# Build Rhythmer for the MPC Sample (linux/arm64) in its build image (the base's
# plus tools/plugin_support/Dockerfile),
# and the stem separator, the note program and the iPhone's programs beside it (make stems, tools/stems/build.py; make
# notes, tools/notes/build.py; make iphone, tools/iphone/build.py),
# then run the tests, the sound self-test, the monkey test (random hands on every
# control, src/rhythmer/monkey.cpp) and the page previews, the MPC's and Ableton Move's (build/rhythmer-move-preview).
set -eu
cd "$(dirname "$0")"
[ -f base/base.mk ] && [ -f core/core.mk ] || git submodule update --init
python3 tools/dependencies.py
# The version the Credits page shows: ./release.sh names it, else git describe.
RHYTHMER_VERSION=$(printf %s "${RHYTHMER_VERSION:-$(git describe --tags --always --dirty 2>/dev/null || echo dev)}" | tr -cd 'A-Za-z0-9._+-')
export RHYTHMER_VERSION
sha() { if command -v sha256sum >/dev/null; then sha256sum; else shasum -a 256; fi | cut -c1-64; }
# An image is built again only when its Dockerfile (or the base's, under Rhythmer's) changed: the hash is the image's
# label. (Built every time, the base image got a new digest each run and Rhythmer's apt-get ran again, a minute.)
image() {
    if [ "$(docker image inspect -f '{{index .Config.Labels "rhythmer.dockerfile"}}' "$1" 2>/dev/null)" != "$2" ]; then
        docker build --platform linux/arm64 --label "rhythmer.dockerfile=$2" -t "$1" "$3"
    fi
}
BASE_IMAGE=$(sha < base/tools/Dockerfile)
image sample-base-builder "$BASE_IMAGE" base/tools
# Rhythmer's own image on top: the plug-in support pack's cross compiler and GUI libraries.
image rhythmer-builder "$(cat base/tools/Dockerfile tools/plugin_support/Dockerfile | sha)" tools/plugin_support
# The tree as built: commit, changes, untracked files and the submodules' own. A release (./release.sh) of a tree whose
# tests passed in an earlier ./build.sh (build/tests-passed) runs the sound self-test only, not the tests again.
tree() {
    { git rev-parse HEAD; git diff HEAD; git ls-files -o --exclude-standard | while IFS= read -r f; do echo "$f"; cat "$f"; done
      git submodule foreach --quiet --recursive 'git rev-parse HEAD; git diff HEAD; git ls-files -o --exclude-standard'; } | sha
}
TREE=$(tree)
RHYTHMER_TESTS=run
if [ "${RHYTHMER_RELEASE:-}" = 1 ] && [ "$(cat build/tests-passed 2>/dev/null)" = "$TREE" ]; then
    RHYTHMER_TESTS=skip
    echo "build.sh: this tree's tests passed before (build/tests-passed): the self-test only"
fi
export RHYTHMER_TESTS
# The tests (tools/run_tests.py) run as many modules at once as there are cores.
docker run --rm --platform linux/arm64 -v "$PWD:/work" -e RHYTHMER_VERSION -e RHYTHMER_TESTS rhythmer-builder \
    sh -c 'make -j$(nproc) && make stems && make notes && make iphone && build/rhythmer --self-test build/test.wav && { [ "$RHYTHMER_TESTS" = skip ] || { python3 tools/run_tests.py && build/rhythmer --rhythmer-monkey && build/rhythmer --rhythmer-move-jobs && build/rhythmer --rhythmer-record-notes && mkdir -p build/rhythmer-preview && build/rhythmer --rhythmer-preview build/rhythmer-preview && build/rhythmer --rhythmer-move-preview build/rhythmer-move-preview; }; }'
# Passed on a tree that did not change while they ran.
if [ "$RHYTHMER_TESTS" = run ] && [ "$(tree)" = "$TREE" ]; then
    printf '%s\n' "$TREE" > build/tests-passed
fi
