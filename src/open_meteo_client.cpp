#include "open_meteo_client.hpp"
#include "forecast.hpp"
#include "httplib.h"
#include "open_meteo_parser.hpp"

const int TIMEOUT_SECONDS = 5;
const int HTTP_OK = 200;

OpenMeteoClient::OpenMeteoClient(Latitude lat, Longitude lon, std::string url)
    : latitude(lat), longitude(lon), baseUrl(url) {}

std::optional<double> OpenMeteoClient::temperatureCelsius() {
    return parseCurrentCelsius(fetchForecast());
}

std::vector<double> OpenMeteoClient::hourlyCelsius() {
    return parseHourlyCelsius(fetchForecast());
}

std::string OpenMeteoClient::fetchForecast() {
    httplib::Client http(baseUrl);
    http.set_connection_timeout(TIMEOUT_SECONDS);
    http.set_read_timeout(TIMEOUT_SECONDS);

    std::string path =
        "/v1/forecast?latitude=" + std::to_string(latitude.value) +
        "&longitude=" + std::to_string(longitude.value) +
        "&current=temperature_2m&hourly=temperature_2m&forecast_hours=" +
        std::to_string(FORECAST_HOURS);
    auto response = http.Get(path);
    if (!response || response->status != HTTP_OK) {
        return ""; // no response or an error status
    }
    return response->body;
}
