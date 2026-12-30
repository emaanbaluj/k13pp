#pragma once

namespace k13::bluez {

    inline constexpr const char* SERVICE = "org.bluez";
    inline constexpr const char* ADAPTER_PATH = "/org/bluez/hci0";

    namespace adapter {
        inline constexpr const char* INTERFACE = "org.bluez.Adapter1";
        inline constexpr const char* START_DISCOVERY = "StartDiscovery";
        inline constexpr const char* STOP_DISCOVERY = "StopDiscovery";
        inline constexpr const char* POWERED = "Powered";
    }

    namespace device {
        inline constexpr const char* INTERFACE = "org.bluez.Device1";
        inline constexpr const char* CONNECT = "Connect";
        inline constexpr const char* DISCONNECT = "Disconnect";
        inline constexpr const char* CONNECTED = "Connected";
        inline constexpr const char* SERVICES_RESOLVED = "ServicesResolved";
    }

    namespace object_manager {
        inline constexpr const char* PATH = "/";
        inline constexpr const char* INTERFACE = "org.freedesktop.DBus.ObjectManager";
        inline constexpr const char* GET_MANAGED_OBJECTS = "GetManagedObjects";
    }

}