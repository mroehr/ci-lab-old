#pragma once
#include <optional>
#include <string>
#include <vector>

// Parses the response of the weather service Open-Meteo (JSON as text).

// Current air temperature in °C; no value if the response cannot be
// parsed
std::optional<double> parseCurrentCelsius(const std::string& body);

// Forecast in °C, one value per hour, always FORECAST_HOURS values;
// NO_VALUE for each hour without a forecast value
std::vector<double> parseHourlyCelsius(const std::string& body);
