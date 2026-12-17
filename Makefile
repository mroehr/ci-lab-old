# Default settings for debug mode, warning mode and whether compiler warnings
# are treated as errors
# To change them, call for example:
# make DEBUG=0 ENABLE_WARNINGS=0 WARNINGS_AS_ERRORS=1
DEBUG ?= 1
ENABLE_WARNINGS ?= 1
WARNINGS_AS_ERRORS ?= 0

# Additional settings that only the pipeline uses:
# COVERAGE=1 measures which lines are executed by the tests
# SANITIZE=1 adds runtime checks (memory errors, undefined behavior)
COVERAGE ?= 0
SANITIZE ?= 0

# Which C++ compiler to use
CXX = g++
# Which C++ standard to compile for
CXX_STANDARD = c++17

# The project's own header files (.hpp) are in the "include" directory
INCLUDE_DIR = include
# The source files (.cpp) are in the "src" directory
SOURCE_DIR = src
# The test source files (.cpp) are in the "test" directory
TEST_DIR = test
# Third-party libraries (cpp-httplib, nlohmann/json, Catch2)
THIRD_PARTY_DIR = third_party
BUILD_DIR = build
TEST_BUILD_DIR = $(BUILD_DIR)/tests

### From here on, nothing usually needs to be changed

# Compiler options for ENABLE_WARNINGS
ifeq ($(ENABLE_WARNINGS), 1)
	CXX_WARNINGS = -Wall -Wextra -Wpedantic
else
	CXX_WARNINGS =
endif

# Compiler options for WARNINGS_AS_ERRORS
ifeq ($(WARNINGS_AS_ERRORS), 1)
	CXX_WARNINGS += -Werror
endif

# In the end, CXXFLAGS contains which warnings and which C++ standard are
# used
CXXFLAGS = $(CXX_WARNINGS) -std=$(CXX_STANDARD)

# CPPFLAGS is for the preprocessor. With -isystem the compiler does not report
# warnings from the third-party libraries. -MMD -MP records for each object
# file which header files it depends on (files with the extension .d).
CPPFLAGS = -I $(INCLUDE_DIR) -isystem $(THIRD_PARTY_DIR) -MMD -MP

# Windows specifics
ifeq ($(OS),Windows_NT)
	# Extension of executable files
	EXE = .exe
	# Linker options (link the Windows-specific library for networking)
	LDFLAGS += -lws2_32
	# make from MinGW (mingw32-make) should always run the commands with cmd.exe,
	# even when it is called from Git Bash. make from MSYS2 or Cygwin, on the
	# other hand, uses a Unix shell and needs the commands further below that
	# also apply to Linux and macOS.
	ifeq ($(findstring msys,$(MAKE_HOST))$(findstring cygwin,$(MAKE_HOST)),)
		SHELL := cmd.exe
		USE_CMD = 1
	endif
endif

# In debug mode, compile with debug symbols (-g) and
# with the lowest optimization level (-O0)
ifeq ($(DEBUG), 1)
	CXXFLAGS += -g -O0
	EXECUTABLE_NAME = mainDebug
	TEST_EXECUTABLE_NAME = testDebug
# Otherwise with the highest optimization level (-O3)
else
	CXXFLAGS += -O3
	EXECUTABLE_NAME = mainRelease
	TEST_EXECUTABLE_NAME = testRelease
endif

# Measuring the test coverage (gcov)
ifeq ($(COVERAGE), 1)
	CXXFLAGS += --coverage
	LDFLAGS += --coverage
endif

# Runtime checks (AddressSanitizer and UndefinedBehaviorSanitizer)
ifeq ($(SANITIZE), 1)
	CXXFLAGS += -fsanitize=address,undefined -fno-omit-frame-pointer
	LDFLAGS += -fsanitize=address,undefined
endif

# Putting together the options for the compiler call
CXX_COMPILER_CALL = $(CXX) $(CXXFLAGS) $(CPPFLAGS)

# CXX_SOURCES contains all .cpp files in src/
CXX_SOURCES = $(wildcard $(SOURCE_DIR)/*.cpp)
# The object files have the same name as the source files, but the
# extension .o, and are placed in the "build" directory
CXX_OBJECTS = $(patsubst $(SOURCE_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(CXX_SOURCES))

# Object file for src/main.cpp. The tests have their own main() function,
# so they are linked without main.o.
MAIN_OBJECT = $(BUILD_DIR)/main.o
LIB_OBJECTS = $(filter-out $(MAIN_OBJECT), $(CXX_OBJECTS))

# TEST_SOURCES contains all .cpp files in test/
TEST_SOURCES = $(wildcard $(TEST_DIR)/*.cpp)
# The test object files have the same name as the test source files, but the
# extension .o, and are placed in the "build/tests" directory
TEST_OBJECTS = $(patsubst $(TEST_DIR)/%.cpp, $(TEST_BUILD_DIR)/%.o, $(TEST_SOURCES))

# The executable files
EXECUTABLE = $(BUILD_DIR)/$(EXECUTABLE_NAME)$(EXE)
TEST_EXECUTABLE = $(TEST_BUILD_DIR)/$(TEST_EXECUTABLE_NAME)$(EXE)

# Files for the formatting check and for the static analysis
# (both without the tests)
FORMAT_FILES = $(CXX_SOURCES) $(wildcard $(INCLUDE_DIR)/*.hpp)
TIDY_FILES = $(CXX_SOURCES)

##############
## TARGETS  ##
##############

# The "all" target indicates that everything is built
# The dependencies are listed after each target
# Since it is the first target in this Makefile, it is run automatically
# by calling "make"
all: build

# The '@' symbol means that the command is executed but not printed
# With the option '-p' the directory "build" is only created if it does
# not exist yet
create:
ifdef USE_CMD
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	@if not exist "$(TEST_BUILD_DIR)" mkdir "$(TEST_BUILD_DIR)"
else
	@mkdir -p $(BUILD_DIR) $(TEST_BUILD_DIR)
endif

# Main build for the program
build: $(EXECUTABLE)

# Run the main program (it is rebuilt first if necessary)
run: $(EXECUTABLE)
	./$(EXECUTABLE)

# Another name for "run"
execute: run

# Test build: compiles the tests and runs them
test: $(TEST_EXECUTABLE)
	./$(TEST_EXECUTABLE)

# Clean up the build directory
clean:
ifdef USE_CMD
	@if exist "$(BUILD_DIR)" rmdir /Q /S "$(BUILD_DIR)"
else
	@rm -rf $(BUILD_DIR)
endif

# Check whether all files follow the style guide in .clang-format
check-format:
	clang-format --dry-run --Werror $(FORMAT_FILES)

# Format all files according to the style guide
format:
	clang-format -i $(FORMAT_FILES)

# Static analysis with the rules from .clang-tidy
tidy:
	clang-tidy --quiet $(TIDY_FILES) -- -std=$(CXX_STANDARD) -I $(INCLUDE_DIR) -isystem $(THIRD_PARTY_DIR)

##############
## PATTERNS ##
##############

# Links the program from all object files
$(EXECUTABLE): $(CXX_OBJECTS)
	$(CXX) $(CXXFLAGS) $(CXX_OBJECTS) $(LDFLAGS) -o $@

# Links the tests: all test object files and the object files without main.o
$(TEST_EXECUTABLE): $(TEST_OBJECTS) $(LIB_OBJECTS)
	$(CXX) $(CXXFLAGS) $(TEST_OBJECTS) $(LIB_OBJECTS) $(LDFLAGS) -o $@

# $@: stands for the file name of the target
# $<: stands for the name of the first dependency
# So each .cpp file is compiled into a corresponding .o file here, e.g.:
# g++ -c src/main.cpp -o build/main.o
# "| create" makes sure that the directories are created first
$(BUILD_DIR)/%.o: $(SOURCE_DIR)/%.cpp | create
	$(CXX_COMPILER_CALL) -c $< -o $@

# Pattern rule for the test object files
$(TEST_BUILD_DIR)/%.o: $(TEST_DIR)/%.cpp | create
	$(CXX_COMPILER_CALL) -c $< -o $@

# Read the dependencies on header files, as far as they already exist: if a
# header file changes, all files that include it are compiled again
-include $(CXX_OBJECTS:.o=.d) $(TEST_OBJECTS:.o=.d)

###########
## PHONY ##
###########

# "Phony" targets are targets that do not represent files
# make always runs these targets when they are called
.PHONY: all create build run execute test clean check-format format tidy
