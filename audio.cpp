#include "audio.hpp"
#include "constants.hpp"
#include <algorithm>

namespace k13 {

    void AudioManager::set_volume(int value) {
        volume = static_cast<std::uint8_t>(std::clamp(value, VOLUME_MIN, VOLUME_MAX));
    }

    void AudioManager::increase_volume() {
        muted = false;
        set_volume(volume + VOLUME_STEP);
    }

    void AudioManager::decrease_volume() {
        muted = false;
        set_volume(volume - VOLUME_STEP);
    }

    void AudioManager::mute() {
        muted = true;
    }

    void AudioManager::unmute() {
        muted = false;
    }

    int AudioManager::get_volume() const {
        return volume;
    }

    bool AudioManager::is_muted() const {
        return muted;
    }

}
