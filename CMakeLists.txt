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

find_package(
    Qt6 6.5 REQUIRED
    COMPONENTS Core Concurrent Gui Qml Quick QuickControls2
)

qt_standard_project_setup(REQUIRES 6.5)
qt_policy(SET QTP0004 NEW)

add_library(greyroom_core STATIC
    src/core/edit_document.cpp
    src/core/edit_document.h
    src/core/edit_recipe.h
    src/core/image_engine.cpp
    src/core/image_engine.h
)

target_include_directories(greyroom_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(greyroom_core
    PUBLIC
        Qt6::Core
        Qt6::Gui
)

qt_add_executable(greyroom
    src/main.cpp
    src/app_controller.cpp
    src/app_controller.h
    src/preview_image_provider.cpp
    src/preview_image_provider.h
)

qt_add_qml_module(greyroom
    URI Greyroom
    VERSION 1.0
    QML_FILES
        src/qml/Main.qml
)

target_link_libraries(greyroom
    PRIVATE
        greyroom_core
        Qt6::Concurrent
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

if(BUILD_TESTING)
    find_package(Qt6 6.5 REQUIRED COMPONENTS Test)

    qt_add_executable(edit_document_test
        tests/edit_document_test.cpp
    )

    target_link_libraries(edit_document_test
        PRIVATE
            greyroom_core
            Qt6::Test
    )

    add_test(NAME edit_document COMMAND edit_document_test)

    qt_add_executable(image_engine_test
        tests/image_engine_test.cpp
    )

    target_link_libraries(image_engine_test
        PRIVATE
            greyroom_core
            Qt6::Test
    )

    add_test(NAME image_engine COMMAND image_engine_test)
endif()
