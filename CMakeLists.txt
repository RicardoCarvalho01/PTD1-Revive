cmake_minimum_required(VERSION 3.23)

project(ptd1-server
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
)

FetchContent_Declare(
    Crow
    GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
    GIT_TAG v1.2.1
)

FetchContent_Declare(
    asio
    GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
    GIT_TAG asio-1-36-0
)

FetchContent_GetProperties(asio)

if(NOT asio_POPULATED)
    FetchContent_Populate(asio)
endif()

set(ASIO_INCLUDE_DIR
    ${asio_SOURCE_DIR}/asio/include
    CACHE PATH "Asio include directory"
)

FetchContent_MakeAvailable(
    asio
    googletest
    Crow
)

add_library(ptd1)

target_sources(ptd1
    PRIVATE
        src/account_service.cpp
        src/routes.cpp

    PUBLIC
        FILE_SET public_headers
        TYPE HEADERS
        BASE_DIRS inc
        FILES
            inc/account_service.hpp
            inc/account_repository.hpp
            inc/routes.hpp
)

target_include_directories(ptd1
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(ptd1
    PUBLIC
        Crow::Crow
)

add_executable(ptd1-server
    src/main.cpp
)

target_link_libraries(ptd1-server
    PRIVATE
        ptd1
)

enable_testing()

add_executable(ptd1-tests
    tests/account_service_test.cpp
)

target_link_libraries(ptd1-tests
    PRIVATE
        ptd1
        GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(ptd1-tests)
