#include "transport_catalogue.h"

#include <utility>

namespace transport_catalogue::catalogue {

void TransportCatalogue::AddStop(
    std::string name,
    geo::Coordinates coordinates
) {
    stops_.push_back({std::move(name), coordinates});

    const Stop* stop = &stops_.back();

    stopname_to_stop_.emplace(stop->name, stop);
}

void TransportCatalogue::AddBus(
    std::string name,
    const std::vector<std::string_view>& stop_names,
    bool is_roundtrip
) {
    Bus bus;
    bus.name = std::move(name);
    bus.is_roundtrip = is_roundtrip;

    for (std::string_view stop_name : stop_names) {
        const Stop* stop = FindStop(stop_name);

        if (stop != nullptr) {
            bus.stops.push_back(stop);
        }
    }

    buses_.push_back(std::move(bus));

    const Bus* stored_bus = &buses_.back();

    busname_to_bus_.emplace(stored_bus->name, stored_bus);

    for (const Stop* stop : stored_bus->stops) {
        buses_by_stop_[stop].insert(stored_bus->name);
    }
}

const Stop* TransportCatalogue::FindStop(
    std::string_view name
) const {
    auto it = stopname_to_stop_.find(name);

    if (it == stopname_to_stop_.end()) {
        return nullptr;
    }

    return it->second;
}

const Bus* TransportCatalogue::FindBus(
    std::string_view name
) const {
    auto it = busname_to_bus_.find(name);

    if (it == busname_to_bus_.end()) {
        return nullptr;
    }

    return it->second;
}

BusInfo TransportCatalogue::GetBusInfo(const Bus& bus) const {
    BusInfo info;

    info.stop_count = bus.stops.size();

    std::unordered_set<std::string_view> unique_stops;

    for (const Stop* stop : bus.stops) {
        unique_stops.insert(stop->name);
    }

    info.unique_stop_count = unique_stops.size();

    for (std::size_t i = 1; i < bus.stops.size(); ++i) {
        info.route_length += geo::ComputeDistance(
            bus.stops[i - 1]->coordinates,
            bus.stops[i]->coordinates
        );
    }

    return info;
}

const std::set<std::string_view>*
TransportCatalogue::GetBusesByStop(const Stop& stop) const {
    auto it = buses_by_stop_.find(&stop);

    if (it == buses_by_stop_.end()) {
        return nullptr;
    }

    return &it->second;
}

} 
