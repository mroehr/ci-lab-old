#pragma once
#include "weather_source.hpp"

enum class IceStatus { Warning, NoWarning, NoData };

// Up to this temperature in °C an ice warning is issued
const double WARNING_LIMIT_CELSIUS = 3.0;

// Ice warning for the destination
class IceWarning {
public:
    IceWarning(WeatherSource& source) : weather(source) {}
    IceStatus status() {
        std::optional<double> celsius = weather.temperatureCelsius();
        if (!celsius.has_value()) {
            return IceStatus::NoData;
        }
        if (celsius.value() <= WARNING_LIMIT_CELSIUS) {
            return IceStatus::Warning;
        }
        return IceStatus::NoWarning;
    }

private:
    WeatherSource& weather;
};
