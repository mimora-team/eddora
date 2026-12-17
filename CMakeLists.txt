cmake_minimum_required(VERSION 3.21)

project(Markdower VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Quick QuickControls2 Svg)

qt_standard_project_setup(REQUIRES 6.5)

set(QML_DIR "${CMAKE_CURRENT_SOURCE_DIR}/qml")
set(QML_FILES
    "${QML_DIR}/Main.qml"
    "${QML_DIR}/Theme.qml"
    "${QML_DIR}/Icon.qml"
    "${QML_DIR}/IconButton.qml"
    "${QML_DIR}/WindowButton.qml"
    "${QML_DIR}/AppButton.qml"
    "${QML_DIR}/AppScrollBar.qml"
    "${QML_DIR}/Segmented.qml"
    "${QML_DIR}/EditorPane.qml"
    "${QML_DIR}/PreviewPane.qml"
    "${QML_DIR}/BlockView.qml"
    "${QML_DIR}/CodeBlock.qml"
    "${QML_DIR}/TableBlock.qml"
    "${QML_DIR}/MenuRow.qml"
)

foreach(qml_file IN LISTS QML_FILES)
    get_filename_component(qml_name "${qml_file}" NAME)
    set_source_files_properties("${qml_file}" PROPERTIES QT_RESOURCE_ALIAS "${qml_name}")
endforeach()
set_source_files_properties("${QML_DIR}/Theme.qml" PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_executable(markdower WIN32
    src/main.cpp
    src/appcontroller.h
    src/appcontroller.cpp
    src/documentcontroller.h
    src/documentcontroller.cpp
    src/markdownparser.h
    src/markdownparser.cpp
    src/markdownhighlighter.h
    src/markdownhighlighter.cpp
    src/editorbridge.h
    src/editorbridge.cpp
    resources.qrc
)

qt_add_qml_module(markdower
    URI Markdower
    VERSION 1.0
    QML_FILES ${QML_FILES}
)

target_link_libraries(markdower PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Svg
)

set_target_properties(markdower PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_BUNDLE_NAME "Markdower"
    MACOSX_BUNDLE_GUI_IDENTIFIER "app.markdower.editor"
)

include(GNUInstallDirs)
install(TARGETS markdower
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

include(CTest)
if(BUILD_TESTING)
    find_package(Qt6 6.5 REQUIRED COMPONENTS Test)
    qt_add_executable(tst_markdown
        tests/tst_markdown.cpp
        src/documentcontroller.h
        src/documentcontroller.cpp
        src/markdownparser.h
        src/markdownparser.cpp
        resources.qrc
    )
    target_include_directories(tst_markdown PRIVATE src)
    target_link_libraries(tst_markdown PRIVATE Qt6::Core Qt6::Gui Qt6::Test)
    add_test(NAME markdown COMMAND tst_markdown)
endif()
