find_package(Qt6 6.12 REQUIRED COMPONENTS Core Widgets SerialPort)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(EXTERNAL_LIBS
		Qt6::Core
		Qt6::Widgets
		Qt6::SerialPort
)
