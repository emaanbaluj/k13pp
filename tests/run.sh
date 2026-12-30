#!/bin/sh
# Builds and runs every test. Usage: sh tests/run.sh
# The Bluetooth test needs sdbus-c++ 2 (Ubuntu: libsdbus-c++-dev).

cd "$(dirname "$0")/.." || exit 1
out=$(mktemp -d) || exit 1
trap 'rm -rf "$out"' EXIT
status=0

build() {
    name="$1"
    shift
    "${CXX:-c++}" -std=c++17 -Wall -Wextra \
        -Iinclude -Iinclude/audio -Iinclude/bluetooth "$@" -o "$out/$name"
}

echo "== audio"
build test_audio tests/test_audio.cpp audio.cpp && "$out/test_audio" || status=1
echo "== event bus"
build test_event_bus tests/test_event_bus.cpp event_bus.cpp && "$out/test_event_bus" || status=1
echo "== device"
build test_device tests/test_device.cpp && "$out/test_device" || status=1
echo "== main"
build k13 main.cpp audio.cpp event_bus.cpp && sh tests/test_main.sh "$out/k13" || status=1
echo "== bluetooth"
if pkg-config --exists 'sdbus-c++ >= 2' 2>/dev/null; then
    build test_bluetooth tests/test_bluetooth.cpp bluetooth.cpp $(pkg-config --cflags --libs sdbus-c++) && "$out/test_bluetooth" || status=1
else
    echo "SKIP  sdbus-c++ 2 not found"
fi

exit $status
