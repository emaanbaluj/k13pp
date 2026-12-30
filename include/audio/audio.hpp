#pragma once

#include <cstdint>
#include "constants.hpp"

namespace k13 {

    class AudioManager {

        private:
            std::uint8_t volume{VOLUME_DEFAULT};
            bool muted = false;

        public:
            void set_volume(int value);

            void increase_volume();

            void decrease_volume();

            void mute();

            void unmute();

            int get_volume() const;

            bool is_muted() const;
    };

}
