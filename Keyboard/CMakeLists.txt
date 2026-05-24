cmake_minimum_required(VERSION 3.16)

set(PLUGIN_NAME Keyboard)

project(${PLUGIN_NAME} VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(QT_QML_OUTPUT_DIRECTORY  ${CMAKE_BINARY_DIR})

find_package(Qt6 6.2 COMPONENTS Quick REQUIRED)
find_package(Qt6 REQUIRED COMPONENTS VirtualKeyboard) #导入虚拟键盘

file(COPY config.json DESTINATION ${CMAKE_BINARY_DIR}/build/plugin/${PLUGIN_NAME}) # 所需文件放入相应文件夹
file(COPY icon.png DESTINATION ${CMAKE_BINARY_DIR}/build/plugin/${PLUGIN_NAME})
file(COPY images DESTINATION ${CMAKE_BINARY_DIR}/build/plugin/${PLUGIN_NAME})

qt_add_library(${PLUGIN_NAME} SHARED) # 使用 SHARED 来生成动态库或共享库
qt_add_qml_module(${PLUGIN_NAME}
    URI ${PLUGIN_NAME}
    VERSION 1.0
    QML_FILES main.qml
    SOURCES pluginData.json # 添加插件描述文件
    SOURCES ../Main/pluginobject.cpp ../Main/pluginobject.h # 添加PluginObject的文件
    SOURCES main.cpp main.h
    OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build/plugin/${PLUGIN_NAME}/qml # qml文件放入相应文件夹
)

set_target_properties(${PLUGIN_NAME} PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER my.example.com
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build/plugin/${PLUGIN_NAME} # dll文件放入相应文件夹
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build/plugin/${PLUGIN_NAME}
    OUTPUT_NAME "main" # 输出名字改为main(注意在linux下会变为libmain)
)

target_compile_definitions(${PLUGIN_NAME}
    PRIVATE $<$<OR:$<CONFIG:Debug>,$<CONFIG:RelWithDebInfo>>:QT_QML_DEBUG>)
target_link_libraries(${PLUGIN_NAME}
    PRIVATE Qt6::Quick)
target_link_libraries(${PLUGIN_NAME} PRIVATE Qt6::VirtualKeyboard) # 导入虚拟键盘

target_include_directories(${PLUGIN_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

