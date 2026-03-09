cmake_minimum_required(VERSION 3.16)

project(WebcamServer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network)

add_executable(WebcamServer
    main.cpp
    sistem_tray.cpp
    sistem_tray.h
    jendela_pengaturan.cpp
    jendela_pengaturan.h
    pengelola_siaran.cpp
    pengelola_siaran.h
    penyiar_kamera.cpp
    penyiar_kamera.h
)

target_link_libraries(WebcamServer PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Network
)

# Optional: Set app icon
# set_target_properties(WebcamServer PROPERTIES WIN32_EXECUTABLE ON)
