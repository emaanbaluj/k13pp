#include "bluetooth.hpp"
#include <iostream>

// These checks do not need a Bluetooth adapter or a running BlueZ.

int failures = 0;

void check(const char* name, bool passed) {
    std::cout << (passed ? "PASS  " : "FAIL  ") << name << "\n";
    if (!passed) {
        failures++;
    }
}

void test_starting_state() {
    k13::BluetoothAdapter adapter;
    check("starts not scanning", !adapter.is_scanning());
    check("starts with no devices", adapter.get_devices().empty());
}

void test_stop_when_not_scanning() {
    k13::BluetoothAdapter adapter;
    check("stop fails when not scanning", !adapter.stop_discovery());
    check("still not scanning after stop", !adapter.is_scanning());
}

int main() {
    test_starting_state();
    test_stop_when_not_scanning();

    std::cout << "\n" << failures << " failed\n";
    return failures == 0 ? 0 : 1;
}
