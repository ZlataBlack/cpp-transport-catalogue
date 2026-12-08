#include "stat_reader.h"

#include <iomanip>
#include <ostream>

namespace transport_catalogue::stat_reader {

void ParseAndPrintStat(
    const catalogue::TransportCatalogue& transport_catalogue,
    std::string_view request,
    std::ostream& output
) {
    // Запрос информации об автобусе
    if (request.substr(0, 4) == "Bus ") {
        const std::string_view bus_name = request.substr(4);

        const catalogue::Bus* bus = transport_catalogue.FindBus(bus_name);

        if (bus == nullptr) {
            output << "Bus " << bus_name << ": not found\n";
            return;
        }

        const catalogue::BusInfo info = transport_catalogue.GetBusInfo(*bus);

        output << "Bus " << bus_name << ": "
               << info.stop_count << " stops on route, "
               << info.unique_stop_count << " unique stops, "
               << std::setprecision(6)
               << info.route_length << " route length\n";

        return;
    }

    // Запрос информации об остановке
    if (request.substr(0, 5) == "Stop ") {
        const std::string_view stop_name = request.substr(5);

        const catalogue::Stop* stop = transport_catalogue.FindStop(stop_name);

        if (stop == nullptr) {
            output << "Stop " << stop_name << ": not found\n";
            return;
        }

        const auto* buses = transport_catalogue.GetBusesByStop(*stop);

        if (buses == nullptr || buses->empty()) {
            output << "Stop " << stop_name << ": no buses\n";
            return;
        }

        output << "Stop " << stop_name << ": buses";

        for (std::string_view bus_name : *buses) {
            output << " " << bus_name;
        }

        output << "\n";
    }
}

} 
