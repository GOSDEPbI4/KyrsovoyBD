cmake_minimum_required(VERSION 3.16)

project(RentalApp VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Если у вас установлен Qt5, замените Qt6 на Qt5 в этой и следующей командах
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Sql)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.h
    mainwindow.cpp
    loginwindow.h
    loginwindow.cpp
    mainwindow.ui

)

add_executable(RentalApp ${PROJECT_SOURCES}
    loginwindow.ui)

target_link_libraries(RentalApp PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
)

# Копируем config.ini в папку сборки
configure_file(config.ini config.ini COPYONLY)
