cmake_minimum_required(VERSION 3.16)

project(MusicPlayer VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Svg Multimedia)
find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    music_player.cpp
    music_player.h
)

# Compile resources properly (CRITICAL FIX)
qt_add_resources(APP_RESOURCES resources.qrc)

qt_add_executable(MusicPlayer
    ${PROJECT_SOURCES}
    ${APP_RESOURCES}
    imagewidget.h imagewidget.cpp
)

target_link_libraries(MusicPlayer PRIVATE
    Qt6::Widgets
    Qt6::Svg
    Qt6::Multimedia
)
target_link_libraries(MusicPlayer PRIVATE Qt6::Widgets)

set_target_properties(MusicPlayer PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

qt_finalize_executable(MusicPlayer)
