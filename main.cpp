#include "audio.hpp"
#include "event_bus.hpp"
#include <iostream>
#include <optional>

std::optional<k13::Event> key_to_event(char key) {
    switch (key) {
        case '=':   // same key as +, without shift
        case '+': return k13::Event::VolumeUp;
        case '-': return k13::Event::VolumeDown;
        case 'm': return k13::Event::Mute;
        default:  return std::nullopt;
    }
}




int main() {
    k13::AudioManager audio;
    k13::EventBus bus;

    char key;
    while (std::cin >> key) {
        if (auto event = key_to_event(key)) {
            bus.append(*event);
        }

        while (auto event = bus.remove()) {
            switch (*event) {
                case k13::Event::VolumeUp:
                    audio.increase_volume();
                    break;
                case k13::Event::VolumeDown:
                    audio.decrease_volume();
                    break;
                case k13::Event::Mute:
                    audio.mute();
                    break;
            }
        }

        std::cout << "volume: " << audio.get_volume() << (audio.is_muted() ? " (muted)" : "") << "\n";
    }
}