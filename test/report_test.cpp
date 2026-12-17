#include "catch.hpp"
#include "report.hpp"

TEST_CASE("Text for the ice warning") {
    CHECK(toText(IceStatus::Warning) == "ice warning");
    CHECK(toText(IceStatus::NoWarning) == "no ice warning");
    CHECK(toText(IceStatus::NoData) == "no weather data");
}

TEST_CASE("Text for the forecast") {
    CHECK(toText(IceForecast::Clear) == "no ice");
    CHECK(toText(IceForecast::Risk) == "ice risk");
    CHECK(toText(IceForecast::Ice) == "ice");
    CHECK(toText(IceForecast::NoData) == "no data");
}

TEST_CASE("Temperatures with one decimal place") {
    std::vector<double> hourly{6.5, NO_VALUE, 5.0, -0.3};
    CHECK(formatHourly(hourly) == "6.5 n/a 5.0 -0.3 degC");
}
