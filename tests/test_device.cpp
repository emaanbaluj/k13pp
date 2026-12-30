#include "device.hpp"
#include <iostream>

int failures = 0;

void check(const char* name, bool passed) {
    std::cout << (passed ? "PASS  " : "FAIL  ") << name << "\n";
    if (!passed) {
        failures++;
    }
}

void test_starting_state() {
    k13::Device device;
    check("starts with no name", device.name.empty());
    check("starts with no address", device.address.empty());
    check("starts disconnected", device.state == k13::ConnectionState::Disconnected);
    check("starts unpaired", !device.paired);
    check("starts untrusted", !device.trusted);
}

int main() {
    test_starting_state();

    std::cout << "\n" << failures << " failed\n";
    return failures == 0 ? 0 : 1;
}
