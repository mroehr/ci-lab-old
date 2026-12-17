#pragma once
#include <optional>

// Interface: source of the temperature at the destination
class WeatherSource {
public:
    virtual ~WeatherSource() = default;
    // Air temperature in °C; no value if no data is available
    virtual std::optional<double> temperatureCelsius() = 0;
};
