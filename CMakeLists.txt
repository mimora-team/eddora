cmake_minimum_required(VERSION 3.21)

project(Eddora VERSION 1.7.0 LANGUAGES CXX)

if(APPLE)
    enable_language(OBJCXX)
    set(SPELL_BACKEND_SOURCES src/spellbackend.h src/spellbackend_mac.mm)
else()
    set(SPELL_BACKEND_SOURCES src/spellbackend.h src/spellbackend.cpp)
endif()

if(WIN32)
    enable_language(RC)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Network Qml Quick QuickControls2 Svg)

qt_standard_project_setup(REQUIRES 6.5)

# Keep executables at the build root for both single- and multi-config generators,
# so build/eddora.exe and build/tst_markdown.exe are stable paths for scripts.
function(eddora_set_output_dir target)
    set_target_properties(${target} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    )
    foreach(config Debug Release RelWithDebInfo MinSizeRel)
        string(TOUPPER "${config}" CONFIG)
        set_target_properties(${target} PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY_${CONFIG} "${CMAKE_BINARY_DIR}"
        )
    endforeach()
endfunction()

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
    "${QML_DIR}/MermaidBlock.qml"
    "${QML_DIR}/TableBlock.qml"
    "${QML_DIR}/MenuRow.qml"
    "${QML_DIR}/HistoryDialog.qml"
    "${QML_DIR}/AppToolTip.qml"
    "${QML_DIR}/NordicRule.qml"
    "${QML_DIR}/DocumentTabs.qml"
)

foreach(qml_file IN LISTS QML_FILES)
    get_filename_component(qml_name "${qml_file}" NAME)
    set_source_files_properties("${qml_file}" PROPERTIES QT_RESOURCE_ALIAS "${qml_name}")
endforeach()
set_source_files_properties("${QML_DIR}/Theme.qml" PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_executable(eddora WIN32
    src/main.cpp
    src/appcontroller.h
    src/appcontroller.cpp
    src/documentcontroller.h
    src/documentcontroller.cpp
    src/documentexporter.h
    src/documentexporter.cpp
    src/markdownediting.h
    src/markdownediting.cpp
    src/markdownparser.h
    src/markdownparser.cpp
    src/mermaidrenderer.h
    src/mermaidrenderer.cpp
    src/previewmodel.h
    src/previewmodel.cpp
    src/markdownhighlighter.h
    src/markdownhighlighter.cpp
    src/editorbridge.h
    src/editorbridge.cpp
    src/spellchecker.h
    src/spellchecker.cpp
    ${SPELL_BACKEND_SOURCES}
    resources.qrc
)

qt_add_qml_module(eddora
    URI Eddora
    VERSION 1.0
    QML_FILES ${QML_FILES}
)

target_link_libraries(eddora PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Network
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Svg
)

if(WIN32)
    # Embeds the application icon and Mimora Team VERSIONINFO into eddora.exe.
    target_sources(eddora PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/eddora.rc")
    target_link_libraries(eddora PRIVATE ole32)
endif()

if(APPLE)
    set(EDDORA_MACOS_ICON "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/eddora.icns")
    set_source_files_properties("${EDDORA_MACOS_ICON}" PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
    target_sources(eddora PRIVATE "${EDDORA_MACOS_ICON}")
endif()

set_target_properties(eddora PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_BUNDLE_NAME "Eddora"
    MACOSX_BUNDLE_GUI_IDENTIFIER "dev.mimora.eddora"
    MACOSX_BUNDLE_ICON_FILE "eddora.icns"
    MACOSX_BUNDLE_COPYRIGHT "Copyright © 2026 Mimora Team (https://mimora.dev)"
)
if(APPLE)
    # Produces Eddora.app with an internal executable matching the case.
    set_target_properties(eddora PROPERTIES OUTPUT_NAME "Eddora")
endif()
eddora_set_output_dir(eddora)

include(GNUInstallDirs)
install(TARGETS eddora
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(DIRECTORY resources/samples/
    DESTINATION ${CMAKE_INSTALL_BINDIR}/examples
    FILES_MATCHING PATTERN "*.md"
)
if(UNIX AND NOT APPLE)
    # Flatpak packaging installs into /app; regular distro installs also pick
    # these up via CMAKE_INSTALL_PREFIX.
    install(FILES packaging/linux/dev.mimora.eddora.desktop
        DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
    install(FILES packaging/flatpak/dev.mimora.eddora.metainfo.xml
        DESTINATION ${CMAKE_INSTALL_DATADIR}/metainfo)
    install(FILES resources/icons/eddora-128.png
        DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/128x128/apps
        RENAME dev.mimora.eddora.png)
    install(FILES resources/icons/eddora-256.png
        DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/256x256/apps
        RENAME dev.mimora.eddora.png)
    install(FILES resources/icons/eddora-512.png
        DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/512x512/apps
        RENAME dev.mimora.eddora.png)
    install(FILES LICENSE
        DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/dev.mimora.eddora
        RENAME LICENSE)
endif()

include(CTest)
if(BUILD_TESTING)
    find_package(Qt6 6.5 REQUIRED COMPONENTS Test)
    qt_add_executable(tst_markdown
        tests/tst_markdown.cpp
        src/appcontroller.h
        src/appcontroller.cpp
        src/documentcontroller.h
        src/documentcontroller.cpp
        src/documentexporter.h
        src/documentexporter.cpp
        src/markdownediting.h
        src/markdownediting.cpp
        src/markdownparser.h
        src/markdownparser.cpp
        src/mermaidrenderer.h
        src/mermaidrenderer.cpp
        src/previewmodel.h
        src/previewmodel.cpp
        src/markdownhighlighter.h
        src/markdownhighlighter.cpp
        src/spellchecker.h
        src/spellchecker.cpp
        ${SPELL_BACKEND_SOURCES}
        resources.qrc
    )
    target_include_directories(tst_markdown PRIVATE src)
    target_compile_definitions(tst_markdown PRIVATE
        EDDORA_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(tst_markdown PRIVATE Qt6::Core Qt6::Gui Qt6::Network Qt6::Qml Qt6::Test Qt6::Svg)
    if(WIN32)
        target_link_libraries(tst_markdown PRIVATE ole32)
    endif()
    eddora_set_output_dir(tst_markdown)
    add_test(NAME markdown COMMAND tst_markdown)
endif()
