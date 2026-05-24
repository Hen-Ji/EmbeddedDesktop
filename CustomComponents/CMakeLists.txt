cmake_minimum_required(VERSION 3.16)

project(CustomComponents VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(QT_QML_OUTPUT_DIRECTORY  ${CMAKE_BINARY_DIR})

find_package(Qt6 6.2 COMPONENTS Quick REQUIRED)

#qt_add_library(CustomComponents STATIC)
qt_add_qml_module(CustomComponents
    URI CustomComponents
    VERSION 1.0
    OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build/CustomComponents # qml文件放入相应文件夹
    #SOURCES customwindow.cpp customwindow.h #不要加cpp文件
    QML_FILES CustomWindow.qml
    QML_FILES CustomNotification.qml
)

set_target_properties(CustomComponents PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER my.example.com
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
    #RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build/CustomComponents # dll文件放入相应文件夹
    #LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build/CustomComponents
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build # 只能放在这里
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build #
)

target_compile_definitions(CustomComponents
    PRIVATE $<$<OR:$<CONFIG:Debug>,$<CONFIG:RelWithDebInfo>>:QT_QML_DEBUG>)
target_link_libraries(CustomComponents
    PRIVATE Qt6::Quick)

target_include_directories(CustomComponents PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

