#include <bluez.hpp>
#include <device.hpp>
#include <bluetooth.hpp>
#include <utils.hpp>

#include <chrono>
#include <map>
#include <string>
#include <utility>
#include <algorithm>

namespace {

    // Give up on a call after this long, for example when BlueZ is not running
    constexpr auto TIMEOUT = std::chrono::seconds(3);

    // What GetManagedObjects returns: object path -> interface -> property -> value
    using Interfaces = std::map<std::string, k13::Properties>;
    using Objects = std::map<sdbus::ObjectPath, Interfaces>;

}


// Once initialised, create a connection to the DBus
k13::BluetoothAdapter::BluetoothAdapter()
{
    try {
        bus_ = sdbus::createSystemBusConnection();
    } catch (const sdbus::Error&) {
        // bus_ stays null and the other functions return false
    }
}


// Closes the connection. BlueZ ends our discovery when we disconnect
k13::BluetoothAdapter::~BluetoothAdapter() = default;


// Start discovery of nearby objects, if an object has been found return true, if unsucessful return false
bool k13::BluetoothAdapter::start_discovery()
{
    if (scanning_ || !bus_) {
        return false;
    }

    try {

        // Creates a proxy for BlueZ's adapter object 
        auto adapter = sdbus::createProxy(
            *bus_,
            sdbus::ServiceName{bluez::SERVICE},
            sdbus::ObjectPath{bluez::ADAPTER_PATH}
        );
         
        adapter->callMethod(bluez::adapter::START_DISCOVERY) // Which method
            .onInterface(bluez::adapter::INTERFACE) //Which interface it belongs to
            .withTimeout(TIMEOUT); // Give up after three seconds
    } catch (const sdbus::Error&) {
        return false;
    }

    scanning_ = true;

    return true;
}


// Stop the discovery of devices, return true, if unsucessful return false
bool k13::BluetoothAdapter::stop_discovery()
{
    if (!scanning_ || !bus_) {
        return false;
    }

    try {
        auto adapter = sdbus::createProxy(
            *bus_,
            sdbus::ServiceName{bluez::SERVICE},
            sdbus::ObjectPath{bluez::ADAPTER_PATH}
        );

        adapter->callMethod(bluez::adapter::STOP_DISCOVERY)
            .onInterface(bluez::adapter::INTERFACE)
            .withTimeout(TIMEOUT);
    } catch (const sdbus::Error&) {
        return false;
    }

    scanning_ = false;

    return true;
}

// Refresh and find nearby devices, if devices have been found add them to std::vector<Devices> devices_
// Users will then be able to click which device they want to pair with out of std::vector<Devices> devices_
bool k13::BluetoothAdapter::refresh_devices()
{
    if (!bus_) {
        return false;
    }
    
    // Initialise empty vector of found devices
    std::vector<Device> found;

    try {
        auto manager = sdbus::createProxy(
            *bus_,
            sdbus::ServiceName{bluez::SERVICE},
            sdbus::ObjectPath{bluez::object_manager::PATH}
        );
        
        // Found objects will be added to this
        // We will need to parse through objects to get relevant information to fill std::vector<Devices>
        // Will hold everything BlueZ knows about: path -> interfaces -> properties
        // "/org/bluez/hci0/dev_AA_BB_CC_DD_EE_FF"  ->  "org.bluez.Device1"  ->  "Name" = "Test Phone"
        //       path (which object)                 interface               property

        Objects objects;



        manager->callMethod(bluez::object_manager::GET_MANAGED_OBJECTS)
            .onInterface(bluez::object_manager::INTERFACE)
            .withTimeout(TIMEOUT)
            .storeResultsTo(objects);


        // Objects
        // └── /org/bluez/hci0/dev_AA_BB_CC_DD_EE_FF      <- Interfaces
        //     └── org.bluez.Device1                      <- Properties
        //         ├── Address = "AA:BB:CC:DD:EE:FF"      <- Variant
        //         ├── Name    = "Test Phone"
        //         └── Paired  = true

        for (const auto& [path, interfaces] : objects) {

            // Look for "org.bluez.Device1" in objects interface, for specific namespaces go to bluez.hpp
            auto entry = interfaces.find(bluez::device::INTERFACE);

            if (entry == interfaces.end()) {
                continue;   // not a device, for example the adapter itself
            }

            const Properties& properties = entry->second;

            // Fill in information of that device
            Device device;
            device.name = get_or<std::string>(properties, "Name", "");
            device.address = get_or<std::string>(properties, "Address", "");
            device.paired = get_or(properties, "Paired", false);
            device.trusted = get_or(properties, "Trusted", false);

            if (get_or(properties, bluez::device::CONNECTED, false)) {
                device.state = ConnectionState::Connected;
            }
            
            // Move device from Device in line 146 to std::vector<Device> found

            // Device device; // a temporary variable, only exists in this loop turn
            // device.name = "Test Phone";
            found.push_back(std::move(device));
            // found [{"Test Phone"}]
            // device { emptied }
        }
    } catch (const sdbus::Error&) {
        return false;   // devices_ keeps the previous list
    }

    // Same principle std::move, moves everything in found to devices_ and then found is emptied
    devices_ = std::move(found);

    return true;
}

bool k13::BluetoothAdapter::connect_device(const std::string& address){

    if (!bus_) {
        return false;
    }

    try {

        // AA:BB:CC:DD:EE:FF -> /org/bluez/hci0/dev_AA_BB_CC_DD_EE_FF
        std::string path = std::string(bluez::ADAPTER_PATH) + "/dev_" + address;
        std::replace(path.begin(), path.end(), ':', '_');

        auto device = sdbus::createProxy(
            *bus_,
            sdbus::ServiceName{bluez::SERVICE},
            sdbus::ObjectPath{path}                  // <- the address is in here
        );

        device->callMethod(bluez::device::CONNECT)
            .onInterface(bluez::device::INTERFACE)
            .withTimeout(std::chrono::seconds(30));

    } catch (const sdbus::Error&) {
        return false;
    }

    return true;

}
