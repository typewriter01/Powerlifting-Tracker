cmake_minimum_required(VERSION 3.20)
project(PowerliftingTracker VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
  cpp_httplib
  GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
  GIT_TAG v0.18.7
)

FetchContent_Declare(
  nlohmann_json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.11.3
)

FetchContent_MakeAvailable(cpp_httplib nlohmann_json)

add_library(powerlifting_core
  src/calculators.cpp
  src/models.cpp
  src/storage.cpp
)

target_include_directories(powerlifting_core PUBLIC include)
target_link_libraries(powerlifting_core PUBLIC nlohmann_json::nlohmann_json)

add_executable(powerlifting_app src/main.cpp)
target_link_libraries(powerlifting_app PRIVATE powerlifting_core httplib::httplib)

enable_testing()

add_executable(calculator_tests tests/calculator_tests.cpp)
target_link_libraries(calculator_tests PRIVATE powerlifting_core)
add_test(NAME calculator_tests COMMAND calculator_tests)

