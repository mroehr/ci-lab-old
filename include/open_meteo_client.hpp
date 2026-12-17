#pragma once
#include <string>
#include <vector>
#include "weather_source.hpp"

struct Latitude {
    double value; // latitude in degrees, -90 to 90
};
struct Longitude {
    double value; // longitude in degrees, -180 to 180
};

// Requests temperatures from the weather service Open-Meteo
class OpenMeteoClient : public WeatherSource {
public:
    OpenMeteoClient(Latitude lat, Longitude lon,
                    std::string url = "http://api.open-meteo.com");
    std::optional<double> temperatureCelsius() override;
    // Forecast for the next hours in °C, one value per hour;
    // NO_VALUE for each hour without a forecast value
    std::vector<double> hourlyCelsius();

private:
    // Response of the service as text; empty if there is no response
    std::string fetchForecast();
    Latitude latitude;
    Longitude longitude;
    std::string baseUrl;
};
