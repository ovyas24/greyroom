cmake_minimum_required(VERSION 3.21)

project(
    Greyroom
    VERSION 0.1.0
    DESCRIPTION "A local-first, non-destructive photo editor for Linux"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2)

qt_standard_project_setup(REQUIRES 6.5)
qt_policy(SET QTP0004 NEW)

qt_add_executable(greyroom
    src/main.cpp
    src/app_controller.cpp
    src/app_controller.h
)

qt_add_qml_module(greyroom
    URI Greyroom
    VERSION 1.0
    QML_FILES
        src/qml/Main.qml
)

target_link_libraries(greyroom
    PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Qml
        Qt6::Quick
        Qt6::QuickControls2
)

target_compile_definitions(greyroom
    PRIVATE
        GREYROOM_VERSION="${PROJECT_VERSION}"
)

install(TARGETS greyroom
    RUNTIME DESTINATION bin
)

include(CTest)
