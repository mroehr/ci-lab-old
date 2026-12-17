#pragma once
#include "weather_source.hpp"

// Test double: returns the answer that is given when it is created
class FakeWeatherSource : public WeatherSource {
public:
    FakeWeatherSource(std::optional<double> celsius) : fixedCelsius(celsius) {}
    std::optional<double> temperatureCelsius() override {
        return fixedCelsius;
    }

private:
    std::optional<double> fixedCelsius;
};
