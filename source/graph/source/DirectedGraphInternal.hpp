#pragma once

#include <graph/DirectedGraph.hpp>

namespace baigraphs::graph {

struct DirectedGraph::Component {
    Vertex representative;
    bool has_incoming = false;
    bool has_outgoing = false;
};

} // namespace baigraphs::graph
