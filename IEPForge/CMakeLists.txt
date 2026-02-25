file(GLOB_RECURSE SOURCES src/*.cpp)
add_library(IEPForge
    ${SOURCES}
    # ${CMAKE_SOURCE_DIR}/vendor/
)
target_include_directories(IEPForge PUBLIC
    include/
    # ${CMAKE_SOURCE_DIR}/vendor/
)
target_link_libraries(IEPForge PUBLIC tinyxml2 nxsd)

if(IEPFORGE_BUILD_TESTS)
    add_subdirectory(tests)
endif()