#pragma once

#include <algorithm>
#include <cmath>

namespace transport_catalogue::geo {

struct Coordinates {
    double lat;
    double lng;

    bool operator==(const Coordinates& other) const {
        return lat == other.lat && lng == other.lng;
    }

    bool operator!=(const Coordinates& other) const {
        return !(*this == other);
    }
};

inline double ComputeDistance(Coordinates from, Coordinates to) {
    if (from == to) {
        return 0.0;
    }

    static const double dr = 3.1415926535 / 180.0;
    static const double earth_radius = 6371000.0;

    const double from_lat = from.lat * dr;
    const double to_lat = to.lat * dr;
    const double delta_lng = std::abs(from.lng - to.lng) * dr;

    const double result =
        std::sin(from_lat) * std::sin(to_lat) + std::cos(from_lat) 
        * std::cos(to_lat) * std::cos(delta_lng);

    return std::acos(std::clamp(result, -1.0, 1.0)) * earth_radius;
}

} 
