#include "catch.hpp"
#include "fake_weather_source.hpp"
#include "ice_warning.hpp"

// So that Catch2 prints the names of the values when a test fails
CATCH_REGISTER_ENUM(IceStatus, IceStatus::Warning, IceStatus::NoWarning,
                    IceStatus::NoData)

TEST_CASE("5.0 degrees: no warning") {
    FakeWeatherSource weather(5.0);
    IceWarning warning(weather);
    CHECK(warning.status() == IceStatus::NoWarning);
}

TEST_CASE("3.0 degrees: warning") {
    FakeWeatherSource weather(3.0);
    IceWarning warning(weather);
    CHECK(warning.status() == IceStatus::Warning);
}

TEST_CASE("-5.0 degrees: warning") {
    FakeWeatherSource weather(-5.0);
    IceWarning warning(weather);
    CHECK(warning.status() == IceStatus::Warning);
}

TEST_CASE("No value: no data") {
    FakeWeatherSource weather(std::nullopt); // weather source without a value
    IceWarning warning(weather);
    CHECK(warning.status() == IceStatus::NoData);
}
