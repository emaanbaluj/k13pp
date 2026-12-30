#include "audio.hpp"
#include "constants.hpp"
#include <iostream>

int failures = 0;

void check(const char* name, bool passed) {
    std::cout << (passed ? "PASS  " : "FAIL  ") << name << "\n";
    if (!passed) {
        failures++;
    }
}

void test_starting_state() {
    k13::AudioManager audio;
    check("starts at the default volume", audio.get_volume() == k13::VOLUME_DEFAULT);
    check("starts unmuted", !audio.is_muted());
}

void test_set_volume() {
    k13::AudioManager audio;

    audio.set_volume(30);
    check("set_volume stores a normal value", audio.get_volume() == 30);

    audio.set_volume(k13::VOLUME_MAX + 200);
    check("set_volume clamps to max", audio.get_volume() == k13::VOLUME_MAX);

    audio.set_volume(k13::VOLUME_MIN - 1);
    check("set_volume clamps to min", audio.get_volume() == k13::VOLUME_MIN);
}

void test_volume_steps() {
    k13::AudioManager audio;

    audio.set_volume(50);
    audio.increase_volume();
    check("increase goes up one step", audio.get_volume() == 50 + k13::VOLUME_STEP);

    audio.set_volume(50);
    audio.decrease_volume();
    check("decrease goes down one step", audio.get_volume() == 50 - k13::VOLUME_STEP);

    audio.set_volume(k13::VOLUME_MAX - 1);
    audio.increase_volume();
    check("increase stops at max", audio.get_volume() == k13::VOLUME_MAX);

    audio.set_volume(k13::VOLUME_MIN + 1);
    audio.decrease_volume();
    check("decrease stops at min", audio.get_volume() == k13::VOLUME_MIN);
}

void test_mute() {
    k13::AudioManager audio;
    audio.set_volume(40);

    audio.mute();
    check("mute mutes", audio.is_muted());
    check("mute keeps the volume", audio.get_volume() == 40);

    audio.unmute();
    check("unmute unmutes", !audio.is_muted());
    check("unmute keeps the volume", audio.get_volume() == 40);

    audio.mute();
    audio.increase_volume();
    check("increase unmutes", !audio.is_muted());

    audio.mute();
    audio.decrease_volume();
    check("decrease unmutes", !audio.is_muted());
}

int main() {
    test_starting_state();
    test_set_volume();
    test_volume_steps();
    test_mute();

    std::cout << "\n" << failures << " failed\n";
    return failures == 0 ? 0 : 1;
}
