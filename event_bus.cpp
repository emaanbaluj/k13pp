#include "event_bus.hpp"

namespace k13 {

    void EventBus::append(Event event) {
        event_bus.push(event);
    }

    std::optional<Event> EventBus::remove() {
        if (event_bus.empty()) {
            return std::nullopt;
        }

        Event next = event_bus.front();

        event_bus.pop();

        return next;
    }

}
