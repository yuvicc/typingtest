cmake_minimum_required(VERSION 3.14)
project(typingtest
    VERSION 1.0.0
    DESCRIPTION "Terminal Typing Speed Test — C++ Edition"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Curses REQUIRED)

set(SOURCES
    src/main.cpp
    src/app.cpp
    src/config.cpp
    src/history.cpp
    src/snippets.cpp
    src/typing_test.cpp
    src/ui.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CURSES_INCLUDE_DIRS}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    ${CURSES_LIBRARIES}
)

target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall -Wextra -Wpedantic
    $<$<CONFIG:Release>:-O2>
    $<$<CONFIG:Debug>:-g -O0>
)

install(TARGETS ${PROJECT_NAME} DESTINATION bin)
