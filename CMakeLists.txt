cmake_minimum_required(VERSION 3.16)

project(COP1 VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# --- CLEANED SOURCE LIST ---
# Ensure every filename here matches the capitalization of your files on disk exactly!
set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    canvasview.h
    canvasview.cpp
    GraphicsObject.h
    Diagram.h
    Rectangle.h
    Rectangle.cpp
    Circle.h
    Circle.cpp
    Hexagon.h
    Hexagon.cpp
    Line.h
    Line.cpp
    Polyline.h
    Polyline.cpp
    Text.h
    Text.cpp
    ShapeParsers.h
    ShapeParsers.cpp
    SVGParser.h
    SVGParser.cpp
    SVGUtils.h
    SVGUtils.cpp
    SVGWriter.h
    SVGWriter.cpp
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(COP1
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        mainwindow_mouse.cpp
        mainwindow_actions.cpp
        mainwindow_file.cpp
        mainwindow_tool.cpp
    )
else()
    add_executable(COP1 ${PROJECT_SOURCES})
endif()

target_link_libraries(COP1 PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_include_directories(COP1
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Bundle properties for macOS/Windows
set_target_properties(COP1 PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(COP1)
endif()
