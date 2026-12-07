add_library(graphviz STATIC
    source/RenderSvg.cpp
)

set_target_properties(graphviz PROPERTIES FOLDER "source")

target_include_directories(graphviz
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_link_libraries(graphviz
    PUBLIC
        common
)
