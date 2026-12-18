#include "catch.hpp"
#include "forecast.hpp"

// So that Catch2 prints the names of the values when a test fails
CATCH_REGISTER_ENUM(IceForecast, IceForecast::Clear, IceForecast::Risk,
                    IceForecast::Ice, IceForecast::NoData)

// Tests for R2: the lowest temperature determines the level

TEST_CASE("Lowest temperature 3.5 degrees: Clear") {
    std::vector<double> hourly{5.5, 3.5, 4.0, 6.0};
    CHECK(forecastFor(hourly) == IceForecast::Clear);
}

TEST_CASE("Lowest temperature 3.0 degrees: Risk") {
    std::vector<double> hourly{5.5, 3.0, 4.0, 6.0};
    CHECK(forecastFor(hourly) == IceForecast::Risk);
}

TEST_CASE("Lowest temperature 0.5 degrees: Risk") {
    std::vector<double> hourly{2.5, 1.0, 0.5, 2.0};
    CHECK(forecastFor(hourly) == IceForecast::Risk);
}

TEST_CASE("Lowest temperature 0.0 degrees: Ice") {
    std::vector<double> hourly{2.5, 1.0, 0.0, 2.0};
    CHECK(forecastFor(hourly) == IceForecast::Ice);
}

TEST_CASE("Lowest temperature -4.5 degrees: Ice") {
    std::vector<double> hourly{-1.0, -4.5, -2.0, 0.5};
    CHECK(forecastFor(hourly) == IceForecast::Ice);
}

// As-is tests: record today's behavior, including where it deviates from
// the requirements

TEST_CASE("To-be: hour without a value is skipped", "[to-be]") {
    std::vector<double> hourly{6.5, NO_VALUE, 5.0, 7.0};
    CHECK(forecastFor(hourly) == IceForecast::Clear);
}

TEST_CASE("To-be: without any values the level is NoData", "[to-be]") {
    std::vector<double> hourly{NO_VALUE, NO_VALUE, NO_VALUE, NO_VALUE};
    CHECK(forecastFor(hourly) == IceForecast::NoData);
}

TEST_CASE("To-be: list remains unchanged", "[to-be]") {
    std::vector<double> hourly{6.5, NO_VALUE, 5.0, 7.0};
    forecastFor(hourly);
    CHECK(hourly == std::vector<double>{6.5, NO_VALUE, 5.0, 7.0});
}

// As-is tests: record today's behavior, including where it deviates from
// the requirements

TEST_CASE("As-is: hour without a value leads to Ice", "[as-is]") {
    std::vector<double> hourly{6.5, NO_VALUE, 5.0, 7.0};
    CHECK(forecastFor(hourly) == IceForecast::Ice);
}

TEST_CASE("As-is: without any values the level is Ice", "[as-is]") {
    std::vector<double> hourly{NO_VALUE, NO_VALUE, NO_VALUE, NO_VALUE};
    CHECK(forecastFor(hourly) == IceForecast::Ice);
}

TEST_CASE("As-is: list is sorted after the call", "[as-is]") {
    std::vector<double> hourly{6.5, NO_VALUE, 5.0, 7.0};
    forecastFor(hourly);
    CHECK(hourly == std::vector<double>{NO_VALUE, 5.0, 6.5, 7.0});
}

// Tests for the helper function coldestValue()

TEST_CASE("coldestValue: hours without a value are skipped") {
    std::vector<double> hourly{6.5, NO_VALUE, 5.0, 7.0};
    std::optional<double> coldest = coldestValue(hourly);
    REQUIRE(coldest.has_value());
    CHECK(coldest.value() == 5.0);
}

TEST_CASE("coldestValue: no values, no result") {
    std::vector<double> hourly{NO_VALUE, NO_VALUE, NO_VALUE, NO_VALUE};
    CHECK(!coldestValue(hourly).has_value());
}
