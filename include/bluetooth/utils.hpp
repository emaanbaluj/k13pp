#pragma once

#include <sdbus-c++/sdbus-c++.h>

#include <map>
#include <string>

namespace k13 {

    // The properties of one BlueZ interface: name -> value
    using Properties = std::map<std::string, sdbus::Variant>;

    // BlueZ leaves out properties it does not know, so use a fallback for those
    template <typename T>
    T get_or(const Properties& properties, const char* name, T fallback)
    {
        auto found = properties.find(name);
        return found == properties.end() ? fallback : found->second.get<T>();
    }

}
