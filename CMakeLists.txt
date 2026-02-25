cmake_minimum_required(VERSION 3.16)
project(IEPForge LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
enable_language(C)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(IEPFORGE_BUILD_TESTS ON)

# IEPForge depends on TinyXML
add_subdirectory(vendor/tinyxml2)

# IEPForge depends on NXSD
add_subdirectory(vendor/NXSD/nxsd)

add_subdirectory(IEPForge)