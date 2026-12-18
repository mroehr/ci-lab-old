#include "forecast.hpp"
#include <algorithm>

IceForecast forecastFor(std::vector<double>& hourlyCelsius) {
    std::sort(hourlyCelsius.begin(), hourlyCelsius.end());
    double coldestCelsius = hourlyCelsius[0];
    if (coldestCelsius <= 3.0) {
        if (coldestCelsius <= 0.0) {
            return IceForecast::Ice;
        } else {
            return IceForecast::Risk;
        }
    } else {
        return IceForecast::Clear;
    }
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
