#include <graph/Vertex.hpp>

#include <new>

#include <common/ErrorHandling.hpp>

namespace baigraphs::graph {

std::expected<std::string, error::Error>
VertexName(const Vertex& vertex) try
{
    if (const auto* const number = std::get_if<VertexId>(&vertex))
    {
        return std::to_string(*number);
    }

    return std::get<BoundaryVertex>(vertex) == BoundaryVertex::Start ? "Start" : "End";
}
catch (const std::bad_alloc&)
{
    return error::ReportFailure(error::Error::OutOfMemory);
}

} // namespace baigraphs::graph
