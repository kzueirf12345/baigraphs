#include "DirectedGraphInternal.hpp"

#include <algorithm>
#include <new>
#include <set>
#include <stdexcept>

#include <common/ErrorHandling.hpp>

namespace baigraphs::graph {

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

namespace {

template<typename VisitorInterface>
class PostorderVisitor final : public VisitorInterface {
public:
    explicit PostorderVisitor(std::vector<Vertex>& order) : order_(order)
    {
    }

    [[nodiscard]] bool
    TryVisit(const Vertex& vertex) override
    {
        return visited_.insert(vertex).second;
    }

    void
    OnExit(const Vertex& vertex) override
    {
        order_.push_back(vertex);
    }

private:
    std::set<Vertex> visited_;
    std::vector<Vertex>& order_;
};

} // namespace

std::expected<std::vector<Vertex>, error::Error>
DirectedGraph::Postorder() const try
{
    std::vector<Vertex> order;
    order.reserve(successors_.size());

    PostorderVisitor<IDfsVisitor> visitor(order);
    std::vector<DfsFrame> stack;
    for (const auto& [vertex, successors] : successors_)
    {
        BAIGRAPHS_RETURN_IF_ERROR(DFS(vertex, visitor, stack));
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
DirectedGraph::PostorderFrom(const Vertex& root) const try
{
    std::vector<Vertex> order;
    order.reserve(successors_.size());

    PostorderVisitor<IDfsVisitor> visitor(order);
    std::vector<DfsFrame> stack;
    BAIGRAPHS_RETURN_IF_ERROR(DFS(root, visitor, stack));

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

std::expected<std::vector<Vertex>, error::Error>
DirectedGraph::RPOFrom(const Vertex& root) const
{
    BAIGRAPHS_ASSIGN_OR_RETURN(auto order, PostorderFrom(root));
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
