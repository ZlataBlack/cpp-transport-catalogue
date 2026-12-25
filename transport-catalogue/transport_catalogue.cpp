#include "transport_catalogue.h"
#include <utility>

namespace transport_catalogue::catalogue {

void TransportCatalogue::AddStop(
    const std::string& name,
    geo::Coordinates coordinates
) {
    stops_.push_back({name, coordinates});

    const Stop* stop = &stops_.back();
    stopname_to_stop_.emplace(stop->name, stop);
}

void TransportCatalogue::AddBus(
    const std::string& name,
    const std::vector<std::string_view>& stop_names,
    bool is_roundtrip
) {
    Bus bus;

    bus.name = name;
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

void TransportCatalogue::SetDistance(
    const Stop& from,
    const Stop& to,
    int distance
) {
    road_distances_[{&from, &to}] = distance;
}

int TransportCatalogue::GetDistance(
    const Stop& from,
    const Stop& to
) const {
    const auto it = road_distances_.find({&from, &to});

    if (it != road_distances_.end()) {
        return it->second;
    }

    const auto reverse_it = road_distances_.find({&to, &from});

    if (reverse_it != road_distances_.end()) {
        return reverse_it->second;
    }

    return static_cast<int>(
        geo::ComputeDistance(from.coordinates, to.coordinates)
    );
}

const Stop* TransportCatalogue::FindStop(
    std::string_view name
) const {
    const auto it = stopname_to_stop_.find(name);

    if (it == stopname_to_stop_.end()) {
        return nullptr;
    }

    return it->second;
}

const Bus* TransportCatalogue::FindBus(
    std::string_view name
) const {
    const auto it = busname_to_bus_.find(name);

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

    for (size_t i = 1; i < bus.stops.size(); ++i) {
        const Stop& from = *bus.stops[i - 1];
        const Stop& to = *bus.stops[i];

        info.route_length += GetDistance(from, to);

        info.geographical_length += geo::ComputeDistance(
            from.coordinates,
            to.coordinates
        );
    }

    if (bus.is_roundtrip
        && bus.stops.size() > 1
        && bus.stops.front() != bus.stops.back()) {

        const Stop& from = *bus.stops.back();
        const Stop& to = *bus.stops.front();

        info.route_length += GetDistance(from, to);

        info.geographical_length += geo::ComputeDistance(
            from.coordinates,
            to.coordinates
        );
    }

    if (info.geographical_length > 0.0) {
        info.curvature = info.route_length / info.geographical_length;
    }

    return info;
}

const std::set<std::string_view>&
TransportCatalogue::GetBusesByStop(const Stop& stop) const {
    static const std::set<std::string_view> empty_buses;

    const auto it = buses_by_stop_.find(&stop);

    if (it == buses_by_stop_.end()) {
        return empty_buses;
    }

    return it->second;
}

} 
 
