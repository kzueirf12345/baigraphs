add_library(graph STATIC
    source/BuildDominatorTree.cpp
    source/BuildSCC.cpp
    source/DFS.cpp
    source/DirectedGraph.cpp
    source/FromFile.cpp
    source/Order.cpp
    source/Serialize.cpp
    source/Vertex.cpp
)

set_target_properties(graph PROPERTIES FOLDER "source")

target_include_directories(graph
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_link_libraries(graph PUBLIC common)
