#include "report.hpp"
#include <iomanip>
#include <sstream>

std::string toText(IceStatus status) {
    switch (status) {
    case IceStatus::Warning: return "ice warning";
    case IceStatus::NoWarning: return "no ice warning";
    case IceStatus::NoData: return "no weather data";
    }
    return "unknown";
}

// Deliberately without default: the compiler reports a value without a case.
std::string toText(IceForecast forecast) {
    switch (forecast) {
    case IceForecast::Clear: return "no ice";
    case IceForecast::Risk: return "ice risk";
    case IceForecast::Ice: return "ice";
    case IceForecast::NoData: return "no data";
    }
    return "unknown";
}

std::string formatHourly(const std::vector<double>& hourlyCelsius) {
    std::ostringstream text;
    text << std::fixed << std::setprecision(1);
    for (double celsius : hourlyCelsius) {
        if (celsius == NO_VALUE) {
            text << "n/a ";
        } else {
            text << celsius << " ";
        }
    }
    text << "degC";
    return text.str();
}
