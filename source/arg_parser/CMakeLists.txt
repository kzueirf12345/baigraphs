add_library(arg_parser STATIC
    source/ArgParser.cpp
)

set_target_properties(arg_parser PROPERTIES FOLDER "source")
target_link_libraries(arg_parser PUBLIC common)

target_include_directories(arg_parser
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
