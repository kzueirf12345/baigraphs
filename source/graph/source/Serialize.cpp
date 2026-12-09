#include <graph/DirectedGraph.hpp>

#include <new>
#include <ostream>
#include <stdexcept>
#include <string>

#include <common/ErrorHandling.hpp>

namespace baigraphs::graph {

std::expected<void, error::Error>
DirectedGraph::Serialize(std::ostream& output, const std::span<const Vertex> order) const try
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

    for (std::size_t index = 0; index < order.size(); ++index)
    {
        const auto& vertex = order[index];
        BAIGRAPHS_ASSIGN_OR_RETURN(const auto name, VertexName(vertex));

        const auto position = index + 1;
        output << "    " << name << " [label=\"num: " << name
               << " | order: " << std::to_string(position) << "\"];\n";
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
