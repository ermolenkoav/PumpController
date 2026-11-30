get_property(IS_MULTI_CONFIG GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)

if(IS_MULTI_CONFIG OR "${CMAKE_BUILD_TYPE}" MATCHES "Debug")
    set(UNIT_TESTS_DEFAULT ON)
else()
    set(UNIT_TESTS_DEFAULT OFF)
endif()

option(ENABLE_CPACK              "CPack is enabled"                          ON)
option(USE_NSIS                  "Use NSIS generator to produce installer"   ${WIN32})
option(ENABLE_UNIT_TESTS         "Unit testing included"                     ${UNIT_TESTS_DEFAULT})
option(WARNINGS_AS_ERRORS        "Compiler warnings as errors"               OFF)
option(OPT_ASAN                  "Address Sanitizer"                         OFF)
