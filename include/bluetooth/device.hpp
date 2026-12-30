#pragma once

#include <string>
#include <cstdint>

namespace k13 {
    enum class ConnectionState : std::uint8_t{

        Disconnected,
        Searching,
        Pairing, 
        Connecting,
        Connected,
        Failed
    };


    struct Device {


        std::string name;
        std::string address;
        ConnectionState state = ConnectionState::Disconnected;

        bool paired{false};
        bool trusted{false};


    };


}

