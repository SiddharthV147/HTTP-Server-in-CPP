cmake_minimum_required(VERSION 3.16)
project(HttpServer CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    cli11
    GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
    GIT_TAG v2.4.2
)

FetchContent_Declare(
    tomlplusplus
    GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
    GIT_TAG        v3.4.0
)

FetchContent_MakeAvailable(cli11 tomlplusplus)

# Recursively collect all .cpp files under src/
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
)

add_executable(http_server ${SOURCES}
        src/main.cpp)

target_link_libraries(http_server PRIVATE 
  CLI11::CLI11
  tomlplusplus::tomlplusplus
)

target_compile_definitions(http_server PRIVATE
  PROJECT_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
)


# Make src/ the include root — so #include "server/httpconfig.hpp" works
target_include_directories(http_server PRIVATE
    "${CMAKE_SOURCE_DIR}/src"
)
