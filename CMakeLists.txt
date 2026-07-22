cmake_minimum_required(VERSION 3.16)
project(BreakoutGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SFML_DIR "${CMAKE_SOURCE_DIR}/SFML-3.0.2/lib/cmake/SFML")
find_package(SFML 3 COMPONENTS Graphics Audio Window System REQUIRED)

add_executable(BreakoutGame
    src/main.cpp
)

target_link_libraries(BreakoutGame PRIVATE SFML::Graphics SFML::Audio SFML::Window SFML::System)

add_custom_command(TARGET BreakoutGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:BreakoutGame>/assets
)

add_custom_command(TARGET BreakoutGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/SFML-3.0.2/bin
        $<TARGET_FILE_DIR:BreakoutGame>
)