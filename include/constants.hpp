#pragma once

namespace k13
{
    inline constexpr int VOLUME_MIN = 0;
    inline constexpr int VOLUME_MAX = 100;
    inline constexpr int VOLUME_STEP = 5;
    inline constexpr int VOLUME_DEFAULT = 50;
    static_assert(VOLUME_MIN <= VOLUME_DEFAULT && VOLUME_DEFAULT <= VOLUME_MAX);
}
