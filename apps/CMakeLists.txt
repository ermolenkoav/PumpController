set(APP_ICON_RESOURCE_WINDOWS "${CMAKE_CURRENT_SOURCE_DIR}/resources.qrc")

qt_add_executable(${PROJECT_NAME} ${GUI_TYPE} main.cpp ${APP_ICON_RESOURCE_WINDOWS})

target_link_libraries(${PROJECT_NAME} PRIVATE BUSINESS_LOGIC ${EXTERNAL_LIBS})

set_target_properties(${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE ON
)

install(TARGETS ${PROJECT_NAME}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        BUNDLE DESTINATION .
)

if(COMMAND qt_generate_deploy_app_script)
    qt_generate_deploy_app_script(
            TARGET ${PROJECT_NAME}
            OUTPUT_SCRIPT DEPLOY_SCRIPT
            NO_UNSUPPORTED_PLATFORM_ERROR
    )
    install(SCRIPT ${DEPLOY_SCRIPT})
endif()