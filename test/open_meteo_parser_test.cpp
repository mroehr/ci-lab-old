#include "catch.hpp"
#include "forecast.hpp"
#include "open_meteo_parser.hpp"

// Shortened response of the weather service; the value for the second hour
// is missing
const std::string RESPONSE = R"({
    "current": {"time": "2026-12-17T08:00", "temperature_2m": 6.2},
    "hourly": {
        "time": ["2026-12-17T08:00", "2026-12-17T09:00",
                 "2026-12-17T10:00", "2026-12-17T11:00"],
        "temperature_2m": [6.5, null, 5.0, 7.0]
    }
})";

TEST_CASE("Parser: current temperature") {
    std::optional<double> celsius = parseCurrentCelsius(RESPONSE);
    REQUIRE(celsius.has_value());
    CHECK(celsius.value() == 6.2);
}

TEST_CASE("Parser: response without current temperature") {
    CHECK(!parseCurrentCelsius(R"({"hourly": {}})").has_value());
}

TEST_CASE("Parser: no response") {
    CHECK(!parseCurrentCelsius("").has_value());
}

TEST_CASE("Parser: forecast with a missing value") {
    CHECK(parseHourlyCelsius(RESPONSE) ==
          std::vector<double>{6.5, NO_VALUE, 5.0, 7.0});
}

TEST_CASE("Parser: forecast with fewer hours") {
    std::string body = R"({"hourly": {"temperature_2m": [1.5, 2.0]}})";
    CHECK(parseHourlyCelsius(body) ==
          std::vector<double>{1.5, 2.0, NO_VALUE, NO_VALUE});
}

TEST_CASE("Parser: no response, forecast without values") {
    CHECK(parseHourlyCelsius("") ==
          std::vector<double>{NO_VALUE, NO_VALUE, NO_VALUE, NO_VALUE});
}
