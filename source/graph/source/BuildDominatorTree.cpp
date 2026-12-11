#include <graph/DirectedGraph.hpp>

#include <cstddef>
#include <map>
#include <new>
#include <optional>
#include <span>
#include <vector>

#include <common/ErrorHandling.hpp>

namespace baigraphs::graph {

namespace {

[[nodiscard]] std::size_t
Intersect(
    std::size_t first, std::size_t second, const std::span<const std::optional<std::size_t>> idom
) noexcept
{
    while (first != second)
    {
        if (first > second)
        {
            first = *idom[first];
        }
        else
        {
            second = *idom[second];
        }
    }

    return first;
}

} // namespace

std::expected<DirectedGraph, error::Error>
DirectedGraph::BuildDominatorTree() const
{
    return BuildDominatorsFrom(BoundaryVertex::Start);
}

std::expected<DirectedGraph, error::Error>
DirectedGraph::BuildPostDominatorTree() const
{
    BAIGRAPHS_ASSIGN_OR_RETURN(const auto reverse_graph, BuildReverseGraph());
    return reverse_graph.BuildDominatorsFrom(BoundaryVertex::End);
}

std::expected<DirectedGraph, error::Error>
DirectedGraph::BuildDominatorsFrom(const Vertex& root) const try
{
    BAIGRAPHS_ASSIGN_OR_RETURN(const auto order, RPOFrom(root));

    std::map<Vertex, std::size_t> indices;
    for (std::size_t index = 0; index < order.size(); ++index)
    {
        indices.try_emplace(order[index], index);
    }

    BAIGRAPHS_ASSIGN_OR_RETURN(const auto predecessors, BuildPredecessors());

    std::vector<std::optional<std::size_t>> idom(order.size());
    idom[0] = 0; // Root

    bool changed = false;
    do
    {
        changed = false;
        for (std::size_t index = 1; index < order.size(); ++index)
        {
            std::optional<std::size_t> candidate;
            for (const Vertex& predecessor : predecessors.at(order[index]))
            {
                const auto predecessor_index = indices.at(predecessor);
                if (!idom[predecessor_index].has_value())
                {
                    continue;
                }

                if (candidate.has_value())
                {
                    candidate = Intersect(*candidate, predecessor_index, idom);
                }
                else
                {
                    candidate = predecessor_index;
                }
            }

            if (idom[index] != candidate)
            {
                idom[index] = candidate;
                changed = true;
            }
        }
    } while (changed);

    DirectedGraph tree;
    for (const Vertex& vertex : order)
    {
        BAIGRAPHS_RETURN_IF_ERROR(tree.AddVertex(vertex));
    }

    for (std::size_t index = 1; index < order.size(); ++index)
    {
        const auto& dominator = order[*idom[index]];
        BAIGRAPHS_RETURN_IF_ERROR(tree.AddEdge(dominator, order[index]));
    }

    return tree;
}
catch (const std::bad_alloc&)
{
    return error::ReportFailure(error::Error::OutOfMemory);
}

} // namespace baigraphs::graph
