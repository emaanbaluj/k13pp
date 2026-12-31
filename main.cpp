
#include "audio/audio.hpp"
#include "bluetooth/bluetooth.hpp"
#include "bluetooth/bluez.hpp"
#include "bluetooth/device.hpp"
#include "bluetooth/utils.hpp"
#include "event_bus.hpp"             // directly in include, so no folder

#include <chrono>
#include <iostream>
#include <thread>

int main() {
    k13::BluetoothAdapter adapter;

    if (!adapter.start_discovery()) {
        std::cout << "Could not start scanning\n";
        return 1;
    }

    std::cout << "Scanning...\n";
    std::this_thread::sleep_for(std::chrono::seconds(10));

    adapter.refresh_devices();
    adapter.stop_discovery();

    const auto& devices = adapter.get_devices();

    for (std::size_t i = 0; i < devices.size(); i++) {
        std::cout << i << ": " << devices[i].name << " " << devices[i].address << "\n";
    }

    std::cout << "Connect to which number? ";
    std::size_t choice;

    if (!(std::cin >> choice) || choice >= devices.size()) {
        std::cout << "Not a valid choice\n";
        return 1;
    }

    bool connected = adapter.connect_device(devices[choice].address);
    std::cout << (connected ? "Connected\n" : "Could not connect\n");
}