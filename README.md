# Ice warning with CI pipeline (Lab 7)

This project continues the ice warning of the navigation system from lab 6. New is the
forecast for the next four hours: from the hourly temperatures at the destination, the
program determines a level (`Clear`, `Risk`, `Ice` or `NoData`).

Edited by: Martin Röhricht

## Build, test, run

Run all commands in the top-level directory of the project.

| Command | Effect |
| --- | --- |
| `make test` | Build and run the tests |
| `make run` | Build and start the program (queries the weather service Open-Meteo) |
| `make` | Build the program only |
| `make clean` | Delete the directory `build` |

The first call takes up to a minute because the third-party libraries are compiled. After
that, `make` only compiles files that have changed.

Requirements: `g++` and `make`. On Windows, both are part of MinGW; `mingw32-make.exe` must
be available there as `make.exe` (a copy in the same directory). The Makefile is designed for
PowerShell, Command Prompt and Git Bash on Windows as well as for macOS and Linux.

Output of the program, here with the values of the system test:

```
Current:  no ice warning
Received: 6.5 n/a 5.0 7.0 degC
Forecast: ice
Display:  n/a 5.0 6.5 7.0 degC
```

`Received` shows the forecast as it arrives from the weather service (`n/a`: no value for
this hour), `Display` shows the values that the navigation system then assigns to the four
hours.

## Structure

| File | Content |
| --- | --- |
| `include/weather_source.hpp` | Interface `WeatherSource` (from lab 6) |
| `include/ice_warning.hpp` | Ice warning `IceWarning` for the current temperature (from lab 6) |
| `include/forecast.hpp`, `src/forecast.cpp` | Level for the forecast of the next hours |
| `include/open_meteo_client.hpp`, `src/open_meteo_client.cpp` | Client: queries the weather service via HTTP |
| `include/open_meteo_parser.hpp`, `src/open_meteo_parser.cpp` | Parses the response of the weather service (JSON) |
| `include/report.hpp`, `src/report.cpp` | Texts for the output |
| `src/main.cpp` | Main program |
| `test/*_test.cpp` | Unit tests with Catch2 |
| `test/fake_weather_source.hpp` | Test double `FakeWeatherSource` (from lab 6) |
| `test/server/` | Recorded response of the weather service for the system test |
| `third_party/` | Third-party libraries: cpp-httplib 0.69.0, nlohmann/json 3.12.0, Catch2 2.13.10 |
| `Makefile` | Rules for building, testing and running |
| `.clang-format`, `.clang-tidy`, `gcovr.cfg` | Rules for formatting, static analysis and test coverage |
| `.github/workflows/ci.yml` | Description of the pipeline |
| `tools/` | Scripts that are only called by the pipeline |

## Pipeline

The pipeline starts on every push. If a job fails, the jobs that build on it do not start.

| Group | Job | Check |
| --- | --- | --- |
| Fast feedback | Formatting | Style guide from `.clang-format` is followed in `src` and `include` (clang-format) |
| | Static Analysis | Code smells according to `.clang-tidy` (clang-tidy); reports warnings |
| | Build | The program builds without compiler warnings |
| | Unit Tests | All tests pass |
| Quality | Test Coverage | The unit tests execute at least 90 % of the lines (line coverage, measured with gcovr) |
| | Runtime Checks | Tests with checks for memory errors and undefined behavior (sanitizers) |
| | Platform | Build and tests on Windows, on macOS and with a second compiler |
| | System Test | The built program produces the expected output with a test server |
| Release preparation | Package | Program as an archive with a version |
| | Release | Publishes the package; runs only for a version tag such as `v1.0.0` |

Formatting and static analysis can also be run locally if clang-format and clang-tidy are
installed: `make check-format`, `make format`, `make tidy`.

## Without make

If `make` is not available, the tests and the program can be built directly with `g++`. On
Windows, add `-lws2_32` when building the program; the files are then called
`build\tests.exe` and `build\main.exe`.

```shell
mkdir build
g++ -std=c++17 -I include -isystem third_party test/*.cpp src/forecast.cpp src/open_meteo_parser.cpp src/report.cpp -o build/tests
./build/tests
g++ -std=c++17 -I include -isystem third_party src/*.cpp -o build/main
./build/main
```
