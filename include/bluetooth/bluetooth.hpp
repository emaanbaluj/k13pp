#pragma once

#include <systemd/sd-bus.h>
#include <vector>
#include "device.hpp"

namespace k13 {

    class BluetoothAdapter {

    private:
        sd_bus* bus_{nullptr};

        std::vector<Device> devices_;
        bool scanning_{false};

    public:
        BluetoothAdapter();
        ~BluetoothAdapter();


        // Prevents copying BluetoothAdapter
        // BluetoothAdapter a;
        // BluetoothAdapter b = a; Compilation Error
        BluetoothAdapter(const BluetoothAdapter&) = delete;
        BluetoothAdapter& operator=(const BluetoothAdapter&) = delete;

        bool start_discovery();
        bool stop_discovery();

        bool is_scanning() const noexcept;

        const std::vector<Device>& get_devices() const noexcept;
    };

}