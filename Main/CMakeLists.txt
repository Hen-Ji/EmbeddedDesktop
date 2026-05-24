cmake_minimum_required(VERSION 3.16)

project(Main VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.8)

set(CMAKE_AUTORCC ON) # 加载资源（如图片）需要加上这个,并加在main.cpp前

file(COPY images DESTINATION ${CMAKE_BINARY_DIR}/build) # 所需文件放入相应文件夹
file(COPY pluginConfig.json DESTINATION ${CMAKE_BINARY_DIR}/build/plugin)

qt_add_executable(EmbeddedDesktop
    main.cpp
)

qt_add_qml_module(EmbeddedDesktop
    URI Main
    VERSION 1.0
    QML_FILES
        Main.qml
        SOURCES pluginConfig.json
        SOURCES plugininterface.h
        SOURCES pluginmanager.h pluginmanager.cpp
        SOURCES pluginloader.h pluginloader.cpp
        QML_FILES pluginloader.qml

    OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build/qml # qml文件放入build/qml中
    RESOURCES images.qrc
    SOURCES pluginobject.h pluginobject.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(EmbeddedDesktop PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appMain
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE

    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build # exe文件放入build中
)

target_link_libraries(EmbeddedDesktop
    PRIVATE Qt6::Quick
)

include(GNUInstallDirs)
install(TARGETS EmbeddedDesktop
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
