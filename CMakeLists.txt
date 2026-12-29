cmake_minimum_required(VERSION 3.19)
project(ResearchDataManagementGUI LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Sql LinguistTools)
find_package(SQLite3 REQUIRED)

qt_standard_project_setup()

qt_add_executable(ResearchDataManagementGUI
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

qt_add_translations(
    TARGETS ResearchDataManagementGUI
    TS_FILES ResearchDataManagementGUI_en_IO.ts
)

target_link_libraries(ResearchDataManagementGUI
    PRIVATE
    Qt::Core
    Qt::Widgets
    Qt::Sql
    SQLite::SQLite3
)

install(TARGETS ResearchDataManagementGUI
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET ResearchDataManagementGUI
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
