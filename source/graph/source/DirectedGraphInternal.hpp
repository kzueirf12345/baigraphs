#pragma once

#include <graph/DirectedGraph.hpp>

namespace baigraphs::graph {

struct DirectedGraph::Component {
    Vertex representative;
    bool has_incoming = false;
    bool has_outgoing = false;
};

struct DirectedGraph::DfsFrame {
    Vertex vertex;
    std::vector<Vertex>::const_iterator next_it;
    std::vector<Vertex>::const_iterator end_it;
};

class DirectedGraph::IDfsVisitor {
public:
    virtual ~IDfsVisitor() = default;

    [[nodiscard]] virtual bool
    TryVisit(const Vertex& vertex) = 0;

    virtual void
    OnExit(const Vertex& vertex) = 0;
};

} // namespace baigraphs::graph
