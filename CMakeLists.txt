cmake_minimum_required(VERSION 3.16)
project(ethernet_switch_lab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# the switch logic, as a library
add_library(switchlab src/mac.cpp src/vlan.cpp src/algo.cpp src/eth_parser.cpp)
target_include_directories(switchlab PUBLIC include)
target_compile_options(switchlab PRIVATE -Wall -Wextra -Wpedantic)

# GoogleTest, downloaded at configure time
include(FetchContent)
FetchContent_Declare(googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(switchlab_tests tests/test_mac.cpp tests/test_vlan.cpp tests/test_algo.cpp tests/test_eth_parser.cpp) 
target_link_libraries(switchlab_tests PRIVATE switchlab GTest::gtest_main)
target_compile_options(switchlab_tests PRIVATE -Wall -Wextra)
include(GoogleTest)
gtest_discover_tests(switchlab_tests)