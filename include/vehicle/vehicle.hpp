#pragma once

#include <cstdint>

namespace k13 {

    class VehicleState {
    private:
        std::uint16_t speed_ = 0;         // km/h
        std::uint16_t rpm_ = 0;
        std::int16_t coolant_temp_ = 0;   // °C
        std::int16_t oil_temp_ = 0;       // °C
        std::uint8_t fuel_level_ = 0;     // %
        std::uint8_t engine_load_ = 0;    // %
        std::uint8_t throttle_pos_ = 0;   // %
        float battery_voltage_ = 0.0f;    // V

    public:
        VehicleState() = default;
    };

}