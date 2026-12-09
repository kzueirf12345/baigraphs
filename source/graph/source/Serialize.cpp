#include <graph/DirectedGraph.hpp>

#include <new>
#include <ostream>
#include <stdexcept>

#include <common/ErrorHandling.hpp>

namespace baigraphs::graph {

std::expected<void, error::Error>
DirectedGraph::Serialize(std::ostream& output) const try
{
    output << "digraph {\n"
           << "    node [shape=record];\n";
    for (const auto& [vertex, successors] : successors_)
    {
        BAIGRAPHS_ASSIGN_OR_RETURN(const auto name, VertexName(vertex));
        output << "    " << name << ";\n";

        for (const Vertex& successor : successors)
        {
            BAIGRAPHS_ASSIGN_OR_RETURN(const auto successor_name, VertexName(successor));
            output << "    " << name << " -> " << successor_name << ";\n";
        }
    }
    output << "}\n";

    return {};
}
catch (const std::bad_alloc&)
{
    return error::ReportFailure(error::Error::OutOfMemory);
}
catch (const std::length_error&)
{
    return error::ReportFailure(error::Error::SizeLimitExceeded);
}
catch (...)
{
    return error::ReportFailure(error::Error::StreamWriteFailed);
}

} // namespace baigraphs::graph
