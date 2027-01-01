cmake_minimum_required(VERSION 3.28)
project(Cpp-BST-Visualiser LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
include(FetchContent)
FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.1.0
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM
)
set(FT_DISABLE_HARFBUZZ ON CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS ON)
FetchContent_MakeAvailable(SFML)
add_executable(Cpp-BST-Visualiser
                src/main.cpp
                src/BST.cpp
                src/BST.h)
add_custom_command(TARGET Cpp-BST-Visualiser POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:Cpp-BST-Visualiser>/assets)
target_link_libraries(Cpp-BST-Visualiser PRIVATE SFML::Graphics)