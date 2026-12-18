#include "forecast.hpp"
#include <algorithm>

IceForecast chk(std::vector<double>& t) {
    std::sort(t.begin(), t.end());
    double m = t[0];
    if (m <= 3.0) {
        if (m <= 0.0) {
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
