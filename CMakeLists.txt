cmake_minimum_required(VERSION 3.21)

project(baigraphs LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

add_subdirectory(source/common)
add_subdirectory(source/arg_parser)
add_subdirectory(source/graphviz)

add_executable(${PROJECT_NAME}
    source/main.cpp
)

target_compile_definitions(${PROJECT_NAME}
    PRIVATE
        BAIGRAPHS_ASSETS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets"
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        arg_parser
        common
)
