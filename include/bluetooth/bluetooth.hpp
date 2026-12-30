#pragma once

#include <sdbus-c++/sdbus-c++.h>

#include <memory>
#include <string>
#include <vector>

#include "device.hpp"

namespace k13 {

    class BluetoothAdapter {

    private:
        std::unique_ptr<sdbus::IConnection> bus_;

        std::vector<Device> devices_;

        bool scanning_{false};

        bool set_discovery(bool enabled);

    public:
        // Constructor and destructor
        BluetoothAdapter();
        ~BluetoothAdapter();

        // Prevent copying
        BluetoothAdapter(const BluetoothAdapter&) = delete;

        BluetoothAdapter& operator=(
            const BluetoothAdapter&
        ) = delete;

        // Discovery
        bool start_discovery();
        bool stop_discovery();

        bool refresh_devices();

        // Device management
        bool pair_device(const std::string& address);
        bool connect_device(const std::string& address);
        bool disconnect_device(const std::string& address);

        // Event processing
        void process_messages();

        // Getters
        bool is_scanning() const noexcept {
            return scanning_;
        }

        const std::vector<Device>& get_devices() const noexcept {
            return devices_;
        }

    };

}