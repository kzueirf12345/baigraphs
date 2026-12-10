#include "DirectedGraphInternal.hpp"

#include <algorithm>
#include <new>
#include <stdexcept>

#include <common/ErrorHandling.hpp>

namespace baigraphs::graph {

std::expected<std::vector<DirectedGraph::Component>, error::Error>
DirectedGraph::BuildSCC() const try
{
    BAIGRAPHS_ASSIGN_OR_RETURN(const auto order, RPO());
    BAIGRAPHS_ASSIGN_OR_RETURN(const auto reverse_graph, BuildReverseGraph());

    std::vector<Component> components;
    std::map<Vertex, std::size_t> component_ids;
    std::vector<Vertex> stack;

    for (const Vertex& root : order)
    {
        const auto component_id = components.size();
        if (!component_ids.try_emplace(root, component_id).second)
        {
            continue;
        }

        auto& component = components.emplace_back(Component{root});
        stack.push_back(root);
        while (!stack.empty())
        {
            const auto vertex = stack.back();
            stack.pop_back();
            component.representative = std::min(component.representative, vertex);

            for (const Vertex& predecessor : reverse_graph.successors_.at(vertex))
            {
                if (component_ids.try_emplace(predecessor, component_id).second)
                {
                    stack.push_back(predecessor);
                }
            }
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
