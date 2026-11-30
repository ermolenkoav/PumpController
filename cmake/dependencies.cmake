find_package(Qt6 6.12 REQUIRED COMPONENTS Core Widgets SerialPort)
find_package(Poco REQUIRED COMPONENTS Foundation JSON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(EXTERNAL_LIBS
		Poco::Foundation
		Poco::JSON
		Qt6::Core
		Qt6::Widgets
		Qt6::SerialPort
)
