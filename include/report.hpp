#pragma once
#include <string>
#include <vector>
#include "forecast.hpp"
#include "ice_warning.hpp"

// Texts for the output of the program

std::string toText(IceStatus status);
std::string toText(IceForecast forecast);

// Temperatures with one decimal place, e.g. "6.5 n/a 5.0 7.0 degC";
// n/a stands for an hour without a forecast value
std::string formatHourly(const std::vector<double>& hourlyCelsius);
