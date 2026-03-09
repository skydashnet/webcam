cmake_minimum_required(VERSION 3.16)

project(WebcamReceiver VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network)

add_executable(WebcamReceiver
    main.cpp
    sistem_tray.cpp
    sistem_tray.h
    jendela_pengaturan.cpp
    jendela_pengaturan.h
    pengelola_streaming.cpp
    pengelola_streaming.h
    penemu_kamera.cpp
    penemu_kamera.h
)

target_link_libraries(WebcamReceiver PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Network
)

# Optional: Set app icon
# set_target_properties(WebcamReceiver PROPERTIES WIN32_EXECUTABLE ON)
