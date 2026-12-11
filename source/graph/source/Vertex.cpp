#include <graph/Vertex.hpp>

#include <new>

#include <common/ErrorHandling.hpp>

namespace baigraphs::graph {

std::expected<std::string, error::Error>
Vertex::Name() const try
{
    if (kind_ == Kind::Number)
    {
        return std::to_string(id_);
    }

    return kind_ == Kind::Start ? "Start" : "End";
}
catch (const std::bad_alloc&)
{
    return error::ReportFailure(error::Error::OutOfMemory);
}

} // namespace baigraphs::graph
