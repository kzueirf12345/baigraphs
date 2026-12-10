#include "DirectedGraphInternal.hpp"

#include <new>
#include <stdexcept>

#include <common/ErrorHandling.hpp>

namespace baigraphs::graph {

std::expected<bool, error::Error>
DirectedGraph::DFS(const Vertex& root, IDfsVisitor& visitor, std::vector<DfsFrame>& stack) const try
{
    if (!visitor.TryVisit(root))
    {
        return false;
    }

    const auto& root_successors = successors_.at(root);
    stack.emplace_back(root, root_successors.begin(), root_successors.end());
    while (!stack.empty())
    {
        auto& frame = stack.back();
        if (frame.next_it == frame.end_it)
        {
            visitor.OnExit(frame.vertex);
            stack.pop_back();
            continue;
        }

        const auto& successor = *frame.next_it++;
        if (visitor.TryVisit(successor))
        {
            const auto& next_successors = successors_.at(successor);
            stack.push_back({successor, next_successors.begin(), next_successors.end()});
        }
    }

    return true;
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
