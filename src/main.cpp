#include <cstdlib>
#include <iostream>
#include "forecast.hpp"
#include "ice_warning.hpp"
#include "open_meteo_client.hpp"
#include "report.hpp"

// Destination: Esslingen am Neckar
const double DESTINATION_LATITUDE = 48.74;
const double DESTINATION_LONGITUDE = 9.31;

// Address of the weather service. For the system test, the environment
// variable OPEN_METEO_URL redirects it to a test server.
std::string serviceUrl() {
    const char* url = std::getenv("OPEN_METEO_URL");
    if (url == nullptr) {
        return "http://api.open-meteo.com";
    }
    return url;
}

int main() {
    OpenMeteoClient client(Latitude{DESTINATION_LATITUDE},
                           Longitude{DESTINATION_LONGITUDE}, serviceUrl());

    IceWarning warning(client);
    std::cout << "Current:  " << toText(warning.status()) << "\n";

    std::vector<double> hourly = client.hourlyCelsius();
    std::cout << "Received: " << formatHourly(hourly) << "\n";
    std::cout << "Forecast: " << toText(forecastFor(hourly)) << "\n";
    std::cout << "Display:  " << formatHourly(hourly) << "\n";
}
