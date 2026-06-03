cmake_minimum_required(VERSION 3.16)

project(WordLadderQt VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 COMPONENTS Widgets QUIET)
if (Qt6_FOUND)
    set(QT_PACKAGE Qt6)
else()
    find_package(Qt5 COMPONENTS Widgets REQUIRED)
    set(QT_PACKAGE Qt5)
endif()

add_executable(WordLadderQt
    src/main.cpp
    src/MainWindow.h
    src/MainWindow.cpp
    src/WordGraph.h
    src/WordGraph.cpp
    src/WordLadderSolver.h
    src/WordLadderSolver.cpp
)

target_link_libraries(WordLadderQt PRIVATE ${QT_PACKAGE}::Widgets)

# Copy dictionary folder next to the executable after build.
add_custom_command(TARGET WordLadderQt POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/data
    $<TARGET_FILE_DIR:WordLadderQt>/data
)
