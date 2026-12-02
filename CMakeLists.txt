cmake_minimum_required(VERSION 3.24)
project(caramel_breeze VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Caramel CONFIG REQUIRED)

# Header-only library
add_library(caramel_breeze INTERFACE)
target_include_directories(caramel_breeze INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(caramel_breeze INTERFACE Caramel::caramel)
add_library(Caramel::breeze ALIAS caramel_breeze)

# Tests
include(CTest)
if(BUILD_TESTING)
    enable_testing()
    add_executable(breeze_unit tests/breeze.cpp)
    target_link_libraries(breeze_unit PRIVATE caramel_breeze)
    target_compile_options(breeze_unit PRIVATE -Wall -Wextra)
    add_test(NAME breeze_unit COMMAND breeze_unit)
endif()

# Install
install(TARGETS caramel_breeze EXPORT CaramelBreezeTargets)
install(DIRECTORY include/ DESTINATION include)
install(EXPORT CaramelBreezeTargets
    NAMESPACE Caramel::
    DESTINATION lib/cmake/CaramelBreeze)
