#include "event_bus.hpp"
#include <iostream>

int failures = 0;

void check(const char* name, bool passed) {
    std::cout << (passed ? "PASS  " : "FAIL  ") << name << "\n";
    if (!passed) {
        failures++;
    }
}

void test_empty_bus() {
    k13::EventBus bus;
    check("a new bus is empty", bus.remove() == std::nullopt);
}

void test_append_then_remove() {
    k13::EventBus bus;

    bus.append(k13::Event::VolumeUp);
    check("remove returns the appended event", bus.remove() == k13::Event::VolumeUp);
    check("remove takes the event off the bus", bus.remove() == std::nullopt);
}

void test_order() {
    k13::EventBus bus;

    bus.append(k13::Event::VolumeUp);
    bus.append(k13::Event::Mute);
    bus.append(k13::Event::VolumeDown);

    check("first in is first out", bus.remove() == k13::Event::VolumeUp);
    check("second in is second out", bus.remove() == k13::Event::Mute);
    check("third in is third out", bus.remove() == k13::Event::VolumeDown);
    check("bus is empty afterwards", bus.remove() == std::nullopt);
}

void test_repeated_events() {
    k13::EventBus bus;

    bus.append(k13::Event::VolumeUp);
    bus.append(k13::Event::VolumeUp);

    check("keeps the first of two identical events", bus.remove() == k13::Event::VolumeUp);
    check("keeps the second of two identical events", bus.remove() == k13::Event::VolumeUp);
    check("does not add extra events", bus.remove() == std::nullopt);
}

void test_reuse_after_empty() {
    k13::EventBus bus;

    bus.append(k13::Event::Mute);
    bus.remove();
    bus.remove();   // already empty, should do nothing

    bus.append(k13::Event::VolumeDown);
    check("works again after being emptied", bus.remove() == k13::Event::VolumeDown);
}

int main() {
    test_empty_bus();
    test_append_then_remove();
    test_order();
    test_repeated_events();
    test_reuse_after_empty();

    std::cout << "\n" << failures << " failed\n";
    return failures == 0 ? 0 : 1;
}
