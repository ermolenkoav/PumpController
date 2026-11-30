set(GENERATED_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)

configure_file(version.h.in ${GENERATED_DIR}/version.h)

add_custom_target(BUILD_COUNTER
        BYPRODUCTS ${GENERATED_DIR}/buildNumber.h
        COMMAND ${CMAKE_COMMAND}
        -DOUTPUT_DIR:PATH=${GENERATED_DIR}
        -DSEED_FILE:FILEPATH=${PROJECT_SOURCE_DIR}/cmake/BuildNumberCache.txt
        -DBUILD_CONFIG=$<CONFIG>
        -P ${PROJECT_SOURCE_DIR}/cmake/buildCounter.cmake
        VERBATIM
)

set(BUSINESS_LOGIC_SOURCE_CODE
        mainwindow.h
        mainwindow.cpp
        controller.h
        controller.cpp
        settings.h
        settings.cpp
        model.h
        model.cpp
        ${GENERATED_DIR}/version.h
        pch.h
        csvLog.h
        csvLog.cpp
    )

add_library(BUSINESS_LOGIC STATIC ${BUSINESS_LOGIC_SOURCE_CODE})

add_dependencies(BUSINESS_LOGIC BUILD_COUNTER)

target_include_directories(BUSINESS_LOGIC PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${GENERATED_DIR})

target_link_libraries(BUSINESS_LOGIC PUBLIC ${EXTERNAL_LIBS})
