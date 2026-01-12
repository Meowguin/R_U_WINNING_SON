cmake_minimum_required(VERSION 3.16)

project(R_U_Winning_Son VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add include directories
set(CMAKE_INCLUDE_CURRENT_DIR ON)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Find Qt6 components
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Sql)

# UI files
set(UI_FILES
    ui/mainwindow.ui
    ui/took.ui
)

# Resource files
set(RESOURCE_FILES
    resources/resourse.qrc
)

# Source files
set(PROJECT_SOURCES
    src/main.cpp
    src/mainwindow.cpp
    include/mainwindow.h
    src/functions.cpp
    include/functions.h
    src/took.cpp
    include/took.h
    include/json.hpp
    ${UI_FILES}
    ${RESOURCE_FILES}
)

# Create executable
add_executable(R_U_Winning_Son
    ${PROJECT_SOURCES}
)

# Link Qt6 libraries
target_link_libraries(R_U_Winning_Son PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
)

# Set target properties
set_target_properties(R_U_Winning_Son PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_GUI_IDENTIFIER "com.example.R_U_Winning_Son"
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
)

# Installation rules
include(GNUInstallDirs)
install(TARGETS R_U_Winning_Son
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
