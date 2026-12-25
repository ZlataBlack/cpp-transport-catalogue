#include "stat_reader.h"

#include <iomanip>
#include <ostream>

namespace transport_catalogue::stat_reader {

namespace {

// Выводит информацию об автобусе
void PrintBusStat(
    const catalogue::TransportCatalogue& transport_catalogue,
    std::string_view bus_name,
    std::ostream& output
) {
    const catalogue::Bus* bus = transport_catalogue.FindBus(bus_name);

    if (bus == nullptr) {
        output << "Bus " << bus_name << ": not found\n";
        return;
    }

    const catalogue::BusInfo info =
        transport_catalogue.GetBusInfo(*bus);

    output << "Bus " << bus_name << ": "
           << info.stop_count << " stops on route, "
           << info.unique_stop_count << " unique stops, "
           << std::setprecision(6)
           << info.route_length << " route length, "
           << info.curvature << " curvature\n";
}

// Выводит информацию об остановке
void PrintStopStat(
    const catalogue::TransportCatalogue& transport_catalogue,
    std::string_view stop_name,
    std::ostream& output
) {
    const catalogue::Stop* stop = transport_catalogue.FindStop(stop_name);

    if (stop == nullptr) {
        output << "Stop " << stop_name << ": not found\n";
        return;
    }

    const auto& buses = transport_catalogue.GetBusesByStop(*stop);

    if (buses.empty()) {
        output << "Stop " << stop_name << ": no buses\n";
        return;
    }

    output << "Stop " << stop_name << ": buses";

    for (std::string_view bus_name : buses) {
        output << " " << bus_name;
    }

    output << '\n';
}

} 

void ParseAndPrintStat(
    const catalogue::TransportCatalogue& transport_catalogue,
    std::string_view request,
    std::ostream& output
) {
    if (request.substr(0, 4) == "Bus ") {
        PrintBusStat(
            transport_catalogue,
            request.substr(4),
            output
        );
    } else if (request.substr(0, 5) == "Stop ") {
        PrintStopStat(
            transport_catalogue,
            request.substr(5),
            output
        );
    }
}

} 

} 
