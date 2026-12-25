#include "input_reader.h"
#include <algorithm>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace transport_catalogue::input {

namespace detail {

std::string_view Trim(std::string_view str) {
    const auto start = str.find_first_not_of(" \t\r\n");

    if (start == str.npos) {
        return {};
    }

    const auto end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}

std::vector<std::string_view> Split(
    std::string_view str, char delimiter
) {
    std::vector<std::string_view> result;

    size_t pos = 0;

    while (pos <= str.size()) {
        const size_t end = str.find(delimiter, pos);

        const auto part = Trim(
            str.substr(
                pos, end == str.npos ? str.size() - pos : end - pos
            )
        );

        if (!part.empty()) {
            result.push_back(part);
        }

        if (end == str.npos) {
            break;
        }

        pos = end + 1;
    }

    return result;
}

geo::Coordinates ParseCoordinates(std::string_view description) {
    const auto parts = Split(description, ',');

    return {
        std::stod(std::string(parts.at(0))),
        std::stod(std::string(parts.at(1)))
    };
}

struct DistanceDescription {
    std::string_view stop_name;
    int distance;
};

std::vector<DistanceDescription> ParseDistances(
    std::string_view description
) {
    std::vector<DistanceDescription> result;
    const auto parts = Split(description, ',');

    for (size_t i = 2; i < parts.size(); ++i) {
        const std::string_view part = parts[i];

        const size_t m_pos = part.find('m');

        if (m_pos == part.npos) {
            continue;
        }

        const int distance = std::stoi(
            std::string(Trim(part.substr(0, m_pos)))
        );

        std::string_view destination = Trim(part.substr(m_pos + 1));

        if (destination.substr(0, 2) == "to") {
            destination = Trim(destination.substr(2));
        }

        result.push_back({destination, distance});
    }

    return result;
}

std::vector<std::string_view> SplitRoute(
    std::string_view route,
    std::string_view delimiter
) {
    std::vector<std::string_view> result;

    size_t pos = 0;

    while (true) {
        const size_t end = route.find(delimiter, pos);

        const auto stop = Trim(
            route.substr(
                pos, end == route.npos ? route.size() - pos : end - pos
            )
        );

        if (!stop.empty()) {
            result.push_back(stop);
        }

        if (end == route.npos) {
            break;
        }

        pos = end + delimiter.size();
    }

    return result;
}

std::vector<std::string_view> ParseRoute(
    std::string_view route, bool& is_roundtrip
) {
    if (route.find('>') != route.npos) {
        is_roundtrip = true;
        return SplitRoute(route, ">");
    }

    is_roundtrip = false;

    auto stops = SplitRoute(route, " - ");

    std::vector<std::string_view> result = stops;

    if (stops.size() > 1) {
        for (size_t i = stops.size() - 1; i > 0; --i) {
            result.push_back(stops[i - 1]);
        }
    }

    return result;
}

CommandDescription ParseCommandDescription(
    std::string_view line
) {
    const size_t colon_pos = line.find(':');

    if (colon_pos == line.npos) {
        return {};
    }

    const size_t space_pos = line.find(' ');

    if (space_pos == line.npos || space_pos >= colon_pos) {
        return {};
    }

    const auto command = Trim(line.substr(0, space_pos));
    const auto id = Trim(line.substr(space_pos + 1, colon_pos - space_pos - 1));
    const auto description = Trim(line.substr(colon_pos + 1));

    if (command.empty() || id.empty()) {
        return {};
    }

    return {
        std::string(command),
        std::string(id),
        std::string(description)
    };
}

}

void InputReader::ParseLine(std::string_view line) {
    auto command = detail::ParseCommandDescription(line);

    if (command) {
        commands_.push_back(std::move(command));
    }
}

void InputReader::ApplyCommands(
    catalogue::TransportCatalogue& catalogue
) const {
    for (const auto& command : commands_) {
        if (command.command == "Stop") {
            catalogue.AddStop(command.id,detail::ParseCoordinates(command.description)
            );
        }
    }

    for (const auto& command : commands_) {
        if (command.command != "Stop") {
            continue;
        }

        const catalogue::Stop* from = catalogue.FindStop(command.id);

        if (from == nullptr) {
            continue;
        }

        const auto distances =
            detail::ParseDistances(command.description);

        for (const auto& distance : distances) {
            const catalogue::Stop* to =
                catalogue.FindStop(distance.stop_name);

            if (to != nullptr) {
                catalogue.SetDistance(*from, *to, distance.distance);
            }
        }
    }

    for (const auto& command : commands_) {
        if (command.command != "Bus") {
            continue;
        }

        bool is_roundtrip = false;

        const auto stops = detail::ParseRoute(
            command.description, is_roundtrip
        );

        catalogue.AddBus(command.id, stops, is_roundtrip);
    }
}

} 



} 
