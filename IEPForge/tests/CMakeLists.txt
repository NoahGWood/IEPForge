file(GLOB_RECURSE TEST_SOURCES
  *.cpp
)
message("BUILDING TEST FILES: ${TEST_SOURCES}")
add_executable(iepforge_tests ${TEST_SOURCES})
target_include_directories(iepforge_tests PRIVATE
  include
  ${CMAKE_SOURCE_DIR}/vendor/NTest/include
  ${CMAKE_SOURCE_DIR}/vendor/NTest/vendor/NCLI/include  
)
target_link_libraries(iepforge_tests PRIVATE IEPForge)
target_compile_definitions(iepforge_tests PRIVATE TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")
add_test(NAME iepforge_tests COMMAND iepforge_tests)