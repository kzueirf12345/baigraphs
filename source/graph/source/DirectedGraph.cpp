#include "DirectedGraphInternal.hpp"

#include <algorithm>
#include <new>
#include <stdexcept>

#include <common/ErrorHandling.hpp>

namespace baigraphs::graph {

std::expected<void, error::Error>
DirectedGraph::AddVertex(const Vertex vertex) try
{
    successors_.try_emplace(vertex);
    return {};
}
catch (const std::bad_alloc&)
{
    return error::ReportFailure(error::Error::OutOfMemory);
}

std::expected<void, error::Error>
DirectedGraph::AddEdge(const Vertex source, const Vertex successor) try
{
    const auto source_it = successors_.find(source);
    const bool source_missing = source_it == successors_.end();

    if (source_missing || !successors_.contains(successor))
    {
        const auto missing_vertex = source_missing ? source : successor;
        BAIGRAPHS_ASSIGN_OR_RETURN(const auto name, VertexName(missing_vertex));
        const auto detail = (source_missing ? "source " : "successor ") + name;

        return error::ReportFailure(error::Error::MissingEdgeVertex, detail);
    }

    source_it->second.push_back(successor);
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

std::expected<DirectedGraph, error::Error>
DirectedGraph::BuildReverseGraph() const try
{
    DirectedGraph reverse_graph;
    for (const auto& [vertex, successors] : successors_)
    {
        reverse_graph.successors_.try_emplace(vertex);
        for (const Vertex& successor : successors)
        {
            reverse_graph.successors_[successor].push_back(vertex);
        }
    }

    return reverse_graph;
}
catch (const std::bad_alloc&)
{
    return error::ReportFailure(error::Error::OutOfMemory);
}
catch (const std::length_error&)
{
    return error::ReportFailure(error::Error::SizeLimitExceeded);
}

std::expected<void, error::Error>
DirectedGraph::AddStartAndEnd() try
{
    const Vertex start = BoundaryVertex::Start;
    const Vertex end = BoundaryVertex::End;
    if (successors_.contains(start) || successors_.contains(end))
    {
        return error::ReportFailure(error::Error::BoundaryVerticesAlreadyPresent);
    }

    BAIGRAPHS_ASSIGN_OR_RETURN(auto components, BuildSCC());
    std::ranges::sort(components, {}, &Component::representative);

    auto& start_successors = successors_[start];
    successors_.try_emplace(end);

    if (components.empty())
    {
        start_successors.push_back(end);
    }

    for (const auto& component : components)
    {
        if (!component.has_incoming)
        {
            start_successors.push_back(component.representative);
        }
        if (!component.has_outgoing)
        {
            successors_.at(component.representative).push_back(end);
        }
    }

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

} // namespace baigraphs::graph
