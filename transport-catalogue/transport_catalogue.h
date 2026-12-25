#pragma once

#include <cstddef>
#include <deque>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "geo.h"

namespace transport_catalogue::catalogue {

struct Stop {
    std::string name;
    geo::Coordinates coordinates;
};

struct Bus {
    std::string name;
    std::vector<const Stop*> stops;
    bool is_roundtrip = false;
};

struct BusInfo {
    size_t stop_count = 0;
    size_t unique_stop_count = 0;
    double route_length = 0.0;
    double geographical_length = 0.0;
    double curvature = 0.0;
};

class TransportCatalogue {
public:
    void AddStop(
        const std::string& name,
        geo::Coordinates coordinates
    );

    void AddBus(
        const std::string& name,
        const std::vector<std::string_view>& stop_names,
        bool is_roundtrip
    );

    void SetDistance(
        const Stop& from,
        const Stop& to,
        int distance
    );

    int GetDistance(
        const Stop& from,
        const Stop& to
    ) const;

    const Stop* FindStop(std::string_view name) const;

    const Bus* FindBus(std::string_view name) const;

    BusInfo GetBusInfo(const Bus& bus) const;

    const std::set<std::string_view>& GetBusesByStop(
        const Stop& stop
    ) const;

private:
    std::deque<Stop> stops_;
    std::deque<Bus> buses_;

    std::unordered_map<std::string_view, const Stop*> stopname_to_stop_;
    std::unordered_map<std::string_view, const Bus*> busname_to_bus_;

    std::unordered_map<
        const Stop*,
        std::set<std::string_view>
    > buses_by_stop_;

    std::map<
        std::pair<const Stop*, const Stop*>,
        int
    > road_distances_;
};

} 
