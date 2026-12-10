#include "DirectedGraphInternal.hpp"

#include <algorithm>
#include <new>
#include <set>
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

    AdjacencyList boundaries;
    auto& start_successors = boundaries[start];
    boundaries.try_emplace(end);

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
            auto& successors = successors_.at(component.representative);
            successors.reserve(successors.size() + 1);
        }
    }

    successors_.merge(boundaries);
    for (const auto& component : components)
    {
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

std::expected<bool, error::Error>
DirectedGraph::IsAcyclic() const
{
    BAIGRAPHS_ASSIGN_OR_RETURN(const auto order, BuildTopologicalOrder());
    return order.size() == successors_.size();
}

std::expected<std::vector<Vertex>, error::Error>
DirectedGraph::TopologicalSort() const
{
    BAIGRAPHS_ASSIGN_OR_RETURN(auto order, BuildTopologicalOrder());
    if (order.size() != successors_.size())
    {
        return std::unexpected(error::Error::GraphHasCycle);
    }

    return order;
}

std::expected<std::vector<Vertex>, error::Error>
DirectedGraph::BuildTopologicalOrder() const try
{
    BAIGRAPHS_ASSIGN_OR_RETURN(auto in_degrees, CountInDegrees());
    std::vector<Vertex> order;
    order.reserve(in_degrees.size());

    for (const auto& [vertex, in_degree] : in_degrees)
    {
        if (in_degree == 0)
        {
            order.push_back(vertex);
        }
    }

    for (std::size_t next = 0; next < order.size(); ++next)
    {
        for (const Vertex& successor : successors_.at(order[next]))
        {
            auto& in_degree = in_degrees.at(successor);
            if (--in_degree == 0)
            {
                order.push_back(successor);
            }
        }
    }

    return order;
}
catch (const std::bad_alloc&)
{
    return error::ReportFailure(error::Error::OutOfMemory);
}
catch (const std::length_error&)
{
    return error::ReportFailure(error::Error::SizeLimitExceeded);
}

std::expected<std::vector<Vertex>, error::Error>
DirectedGraph::Postorder() const try
{
    struct Frame {
        Vertex vertex;
        std::vector<Vertex>::const_iterator next_it;
        std::vector<Vertex>::const_iterator end_it;
    };

    std::set<Vertex> visited;
    std::vector<Frame> stack;
    std::vector<Vertex> order;
    order.reserve(successors_.size());

    for (const auto& [vertex, successors] : successors_)
    {
        if (visited.insert(vertex).second)
        {
            stack.push_back({vertex, successors.begin(), successors.end()});
        }

        while (!stack.empty())
        {
            auto& frame = stack.back();
            if (frame.next_it != frame.end_it)
            {
                const auto& successor = *frame.next_it++;
                if (visited.insert(successor).second)
                {
                    const auto& next_successors = successors_.at(successor);
                    stack.push_back({successor, next_successors.begin(), next_successors.end()});
                }
            }
            else
            {
                order.push_back(frame.vertex);
                stack.pop_back();
            }
        }
    }

    return order;
}
catch (const std::bad_alloc&)
{
    return error::ReportFailure(error::Error::OutOfMemory);
}
catch (const std::length_error&)
{
    return error::ReportFailure(error::Error::SizeLimitExceeded);
}

std::expected<std::vector<Vertex>, error::Error>
DirectedGraph::RPO() const
{
    BAIGRAPHS_ASSIGN_OR_RETURN(auto order, Postorder());
    std::ranges::reverse(order);
    return order;
}

std::expected<DirectedGraph::InDegrees, error::Error>
DirectedGraph::CountInDegrees() const try
{
    InDegrees in_degrees;
    for (const auto& [vertex, successors] : successors_)
    {
        in_degrees.try_emplace(vertex, 0);
        for (const Vertex& successor : successors)
        {
            ++in_degrees[successor];
        }
    }

    return in_degrees;
}
catch (const std::bad_alloc&)
{
    return error::ReportFailure(error::Error::OutOfMemory);
}

} // namespace baigraphs::graph
