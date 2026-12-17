#include "open_meteo_parser.hpp"
#include "forecast.hpp"
#include "json.hpp"

std::optional<double> parseCurrentCelsius(const std::string& body) {
    auto data = nlohmann::json::parse(body, nullptr, false);
    if (data.is_discarded() || !data.contains("current") ||
        !data["current"].contains("temperature_2m") ||
        !data["current"]["temperature_2m"].is_number()) {
        return std::nullopt; // response cannot be parsed
    }
    return data["current"]["temperature_2m"].get<double>();
}

std::vector<double> parseHourlyCelsius(const std::string& body) {
    std::vector<double> hourlyCelsius(FORECAST_HOURS, NO_VALUE);
    auto data = nlohmann::json::parse(body, nullptr, false);
    if (data.is_discarded() || !data.contains("hourly") ||
        !data["hourly"].contains("temperature_2m") ||
        !data["hourly"]["temperature_2m"].is_array()) {
        return hourlyCelsius; // response cannot be parsed
    }
    const auto& values = data["hourly"]["temperature_2m"];
    for (std::size_t hour = 0; hour < hourlyCelsius.size(); ++hour) {
        if (hour < values.size() && values[hour].is_number()) {
            hourlyCelsius[hour] = values[hour].get<double>();
        }
    }
    return hourlyCelsius;
}
