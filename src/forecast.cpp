#include "forecast.hpp"
#include <algorithm>

const double ICE_LIMIT_CELCIUS = 0.0;
const double RISK_LIMIT_CELSIUS = 3.0;

IceForecast forecastFor(const std::vector<double>& hourlyCelsius) {
    std::optional<double> coldest = coldestValue(hourlyCelsius);
    if (!coldest.has_value())
        return IceForecast::NoData;
    double coldestCelsius = coldest.value();
    if (coldestCelsius <= ICE_LIMIT_CELCIUS)
        return IceForecast::Ice;
    if (coldestCelsius <= RISK_LIMIT_CELSIUS)
        return IceForecast::Risk;
    return IceForecast::Clear;
}

std::optional<double> coldestValue(const std::vector<double>& hourlyCelsius) {
    std::optional<double> coldest;
    for (double celsius : hourlyCelsius) {
        if (celsius == NO_VALUE) {
            continue;
        }
        if (!coldest.has_value() || celsius < coldest.value()) {
            coldest = celsius;
        }
    }
    return coldest;
}
