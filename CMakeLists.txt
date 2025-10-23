cmake_minimum_required(VERSION 3.14)
project(TradeMatching)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# === Include directories for your engine ===
include_directories(
    engine
    engine/models
    engine/network
)

# === Core Engine Source Files ===
set(ENGINE_SOURCES
    engine/OrderBook.cpp
    engine/MatchingEngine.cpp
    engine/network/Server.cpp
)

# === Main Executable (for simulation / demo) ===
add_executable(main src/main.cpp ${ENGINE_SOURCES})

# ===========================================================
# === Unit Tests with Catch2 (using FetchContent) ===========
# ===========================================================
include(FetchContent)

# Download Catch2 automatically from GitHub if not already present
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.8.1    # You can change this to the latest version
)

FetchContent_MakeAvailable(Catch2)

# Collect all test source files
file(GLOB TEST_SOURCES "tests/*.cpp")

# Create one combined test executable
add_executable(runTests ${TEST_SOURCES} ${ENGINE_SOURCES})
target_link_libraries(runTests PRIVATE Catch2::Catch2WithMain)
target_compile_features(runTests PRIVATE cxx_std_17)

# ===========================================================
# === Enable CTest + Catch2 automatic test discovery ========
# ===========================================================
# Catch2 provides an "extras" folder with CMake scripts for this
list(APPEND CMAKE_MODULE_PATH ${Catch2_SOURCE_DIR}/extras)

include(CTest)
include(Catch)
catch_discover_tests(runTests)
