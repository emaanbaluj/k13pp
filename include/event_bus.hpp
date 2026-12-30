#pragma once

#include <optional>
#include <queue>

namespace k13 {

    enum class Event {VolumeUp, VolumeDown, Mute, BluetoothConnect, BluetoohDisconnect};

    class EventBus {

        private:
            std::queue<Event> event_bus;

        public:
            void append(Event event);

            std::optional<Event> remove();
    };

}
