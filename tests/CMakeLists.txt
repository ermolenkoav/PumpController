find_package(GTest CONFIG REQUIRED)
include(GoogleTest)

set(TARGET_NAME ${PROJECT_NAME}UnitTests)

add_subdirectory(unit)

add_executable(${TARGET_NAME} unit_tests.cpp ${TEST_SOURCE_FILES})

target_link_libraries(${TARGET_NAME} PRIVATE BUSINESS_LOGIC
                                             ${EXTERNAL_LIBS}
                                             GTest::gmock GTest::gtest
                     )

gtest_discover_tests(${TARGET_NAME})
