#pragma once
#include <optional>
#include <vector>

// Value in the list for an hour without a forecast value
const double NO_VALUE = -999.0;

// Number of hours for which a forecast is requested
const int FORECAST_HOURS = 4;

enum class IceForecast { Clear, Risk, Ice, NoData };

IceForecast forecastFor(const std::vector<double>& hourlyCelsius);

// Lowest temperature in the list in °C. Hours without a forecast value are
// skipped. No value if there is no forecast value for any hour.
std::optional<double> coldestValue(const std::vector<double>& hourlyCelsius);
