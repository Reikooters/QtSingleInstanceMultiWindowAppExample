cmake_minimum_required(VERSION 4.2)
project(QtSingleInstanceMultiWindowAppExample)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt requires these for code generation (MOC, UI, Resources)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6 components
find_package(Qt6 REQUIRED COMPONENTS
        Widgets
        Network
)

add_executable(QtSingleInstanceMultiWindowAppExample
        main.cpp
        AppController.cpp
        AppController.h
        MainWindow.cpp
        MainWindow.h
        SingleInstanceServer.cpp
        SingleInstanceServer.h
)

target_link_libraries(QtSingleInstanceMultiWindowAppExample
        PRIVATE
        Qt6::Widgets
        Qt6::Network
)