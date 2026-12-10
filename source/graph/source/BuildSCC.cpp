#include "DirectedGraphInternal.hpp"

#include <algorithm>
#include <new>
#include <stdexcept>

#include <common/ErrorHandling.hpp>

namespace baigraphs::graph {

namespace {

template<typename VisitorInterface>
class ComponentVisitor final : public VisitorInterface {
public:
    ComponentVisitor(
        std::map<Vertex, std::size_t>& component_ids, const std::size_t component_id,
        Vertex& representative
    ) : component_ids_(component_ids), component_id_(component_id), representative_(representative)
    {
    }

    [[nodiscard]] bool
    TryVisit(const Vertex& vertex) override
    {
        return component_ids_.try_emplace(vertex, component_id_).second;
    }

    void
    OnExit(const Vertex& vertex) override
    {
        representative_ = std::min(representative_, vertex);
    }

private:
    std::map<Vertex, std::size_t>& component_ids_;
    std::size_t component_id_;
    Vertex& representative_;
};

} // namespace

std::expected<std::vector<DirectedGraph::Component>, error::Error>
DirectedGraph::BuildSCC() const try
{
    BAIGRAPHS_ASSIGN_OR_RETURN(const auto order, RPO());
    BAIGRAPHS_ASSIGN_OR_RETURN(const auto reverse_graph, BuildReverseGraph());

    std::vector<Component> components;
    std::map<Vertex, std::size_t> component_ids;
    std::vector<DfsFrame> stack;

    for (const Vertex& root : order)
    {
        Component component{root};
        ComponentVisitor<IDfsVisitor> visitor(component_ids, components.size(), component.representative);
        BAIGRAPHS_ASSIGN_OR_RETURN(const bool visited_root, reverse_graph.DFS(root, visitor, stack));
        if (visited_root)
        {
            components.push_back(component);
        }
    }

    for (const auto& [vertex, successors] : successors_)
    {
        const auto source_id = component_ids.at(vertex);
        for (const Vertex& successor : successors)
        {
            const auto target_id = component_ids.at(successor);
            if (source_id != target_id)
            {
                components[source_id].has_outgoing = true;
                components[target_id].has_incoming = true;
            }
        }
    }

    return components;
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
