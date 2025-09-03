cmake_minimum_required(VERSION 3.16)
project(project_cpp_2 VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    connection.cpp
    connection.h
    Client.cpp
    Client.h
    Livreur.cpp
    Livreur.h






)

qt_add_executable(project_cpp_2
    ${PROJECT_SOURCES}


    clienttab.h clienttab.cpp clienttab.ui
    livreurtab.h livreurtab.cpp livreurtab.ui


)

target_link_libraries(project_cpp_2 PRIVATE Qt6::Widgets Qt6::Sql)

set_target_properties(project_cpp_2 PROPERTIES
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS project_cpp_2
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_finalize_executable(project_cpp_2)
