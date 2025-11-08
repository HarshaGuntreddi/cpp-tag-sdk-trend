cmake_minimum_required(VERSION 3.16)
project(cpp-tag-sdk-trend LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(ENABLE_ASAN "Enable AddressSanitizer" ON)
option(ENABLE_UBSAN "Enable UndefinedBehaviorSanitizer" ON)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
    if(ENABLE_ASAN)
        add_compile_options(-fsanitize=address)
        add_link_options(-fsanitize=address)
    endif()
    if(ENABLE_UBSAN)
        add_compile_options(-fsanitize=undefined)
        add_link_options(-fsanitize=undefined)
    endif()
endif()

add_library(tag_sdk_trend STATIC
    tag_types.hpp
    tag_transport.hpp
    tag_client.hpp
    tag_subscription.hpp
    trend_engine.hpp
    dummy_transport.hpp
)

target_include_directories(tag_sdk_trend PUBLIC .)

add_executable(tag_sdk_trend_example main.cpp)
target_link_libraries(tag_sdk_trend_example PRIVATE tag_sdk_trend)

enable_testing()
add_executable(tag_sdk_trend_tests tests.cpp)
target_link_libraries(tag_sdk_trend_tests PRIVATE tag_sdk_trend)
add_test(NAME tag_sdk_trend_tests COMMAND tag_sdk_trend_tests)
