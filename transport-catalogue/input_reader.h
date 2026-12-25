#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "transport_catalogue.h"

namespace transport_catalogue::input {

namespace detail {

struct CommandDescription {
    explicit operator bool() const {
        return !command.empty();
    }

    bool operator!() const {
        return !operator bool();
    }

    std::string command;
    std::string id;
    std::string description;
};

} 

class InputReader {
public:
    void ParseLine(std::string_view line);

    void ApplyCommands(
        catalogue::TransportCatalogue& catalogue
    ) const;

private:
    std::vector<detail::CommandDescription> commands_;
};

} 
