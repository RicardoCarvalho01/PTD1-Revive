cmake_minimum_required(VERSION 3.23)

project(ptd1-revive
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

find_package(OpenSSL REQUIRED)
find_package(SQLite3 REQUIRED)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
)

FetchContent_Declare(
    asio
    GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
    GIT_TAG asio-1-28-2
)

FetchContent_GetProperties(asio)

if(NOT asio_POPULATED)
    cmake_policy(PUSH)
    cmake_policy(SET CMP0169 OLD)
    FetchContent_Populate(asio)
    cmake_policy(POP)
endif()

set(ASIO_INCLUDE_DIR
    ${asio_SOURCE_DIR}/asio/include
    CACHE PATH "Asio include directory"
)

FetchContent_Declare(
    Crow
    GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
    GIT_TAG v1.2.1
)

FetchContent_MakeAvailable(
    googletest
    Crow
)

add_library(ptd1)

target_sources(ptd1
    PRIVATE
        src/configuration.cpp
        src/account_service.cpp
        src/routes.cpp
        src/sqlite_account_repository.cpp

    PUBLIC
        FILE_SET public_headers
        TYPE HEADERS
        BASE_DIRS inc
        FILES
            inc/configuration.hpp
            inc/account.hpp
            inc/account_service.hpp
            inc/account_repository.hpp
            inc/routes.hpp
            inc/sqlite_account_repository.hpp
)

target_include_directories(ptd1
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(ptd1
    PUBLIC
        Crow::Crow
        OpenSSL::Crypto
        SQLite::SQLite3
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
    tests/configuration_test.cpp
    tests/account_service_test.cpp
    tests/sqlite_account_repository_test.cpp
)

target_link_libraries(ptd1-tests
    PRIVATE
        ptd1
        GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(ptd1-tests)
