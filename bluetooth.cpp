#include <bluez.hpp>
#include <device.hpp>
#include <bluetooth.hpp>



bool k13::BluetoothAdapter::start_discovery()
{
    if (scanning_ || !bus_) {
        return false;
    }

    int result = sd_bus_call_method(
        bus_,
        bluez::SERVICE,
        bluez::ADAPTER_PATH,
        bluez::adapter::INTERFACE,
        bluez::adapter::START_DISCOVERY,
        nullptr,
        nullptr,
        ""
    );

    if (result < 0) {
        return false;
    }

    scanning_ = true;

    return true;
}


bool k13::BluetoothAdapter::refresh_devices()
{
    if (!bus_) {
        return false;
    }

    sd_bus_message* reply = nullptr;

    int result = sd_bus_call_method(
        bus_,
        bluez::SERVICE,
        bluez::object_manager::PATH,
        bluez::object_manager::INTERFACE,
        bluez::object_manager::GET_MANAGED_OBJECTS,
        nullptr,
        &reply,
        ""
    );

    if (result < 0) {
        return false;
    }

    // Display everything BlueZ returned
    sd_bus_message_dump(reply, stdout, 0);

    sd_bus_message_unref(reply);

    return true;
}

bool k13::BluetoothAdapter::stop_discovery(){

    if (!scanning_ || !bus_) {
        return false;
    }


    int result = sd_bus_call_method(
        bus_,
        k13::bluez::SERVICE,
        k13::bluez::ADAPTER_PATH,
        k13::bluez::adapter::INTERFACE,
        k13::bluez::adapter::STOP_DISCOVERY,
        nullptr,
        nullptr,
        ""
    );


    if (result < 0) {
        return false;
    }

    scanning_ = false;

    return true;

}
