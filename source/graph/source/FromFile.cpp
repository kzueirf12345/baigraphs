#include <graph/DirectedGraph.hpp>

#include <charconv>
#include <cstddef>
#include <format>
#include <fstream>
#include <new>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>

#include <common/ErrorHandling.hpp>

namespace baigraphs::graph {

namespace {

struct ParseLocation {
    const std::filesystem::path& path;
    std::size_t line_number;
    std::string line;
};

[[nodiscard]] std::string_view
TakeToken(std::string_view& line, const std::string_view separators) noexcept
{
    const auto begin = line.find_first_not_of(separators);
    if (begin == std::string_view::npos)
    {
        line = {};
        return {};
    }

    line.remove_prefix(begin);
    const auto token = line.substr(0, line.find_first_of(separators));
    line.remove_prefix(token.size());
    return token;
}

[[nodiscard]] std::expected<VertexId, error::Error>
ParseVertexId(const std::string_view token, const ParseLocation& location)
{
    VertexId vertex = 0;
    const auto* const end = token.data() + token.size();

    const auto [parsed_end, parse_error] = std::from_chars(token.data(), end, vertex);

    if (parse_error != std::errc{} || parsed_end != end)
    {
        const auto column = static_cast<std::size_t>(token.data() - location.line.data()) + 1;
        const auto detail = std::format(
            "{}:{}:{}: {}",
            location.path.string(), location.line_number, column, token
        );
        return error::ReportFailure(error::Error::InvalidVertexId, detail);
    }

    return vertex;
}

[[nodiscard]] static std::expected<void, error::Error>
ReadAdjacencyRow(const ParseLocation& location, const std::string_view separators, DirectedGraph& graph)
{
    std::string_view row = location.line;
    if (row.ends_with('\r'))
    {
        row.remove_suffix(1);
    }

    const auto source_token = TakeToken(row, separators);
    if (source_token.empty())
    {
        return {};
    }

    BAIGRAPHS_ASSIGN_OR_RETURN(const auto source, ParseVertexId(source_token, location));
    BAIGRAPHS_RETURN_IF_ERROR(graph.AddVertex(source));

    for (auto token = TakeToken(row, separators); !token.empty(); token = TakeToken(row, separators))
    {
        BAIGRAPHS_ASSIGN_OR_RETURN(const auto successor, ParseVertexId(token, location));
        BAIGRAPHS_RETURN_IF_ERROR(graph.AddVertex(successor));
        BAIGRAPHS_RETURN_IF_ERROR(graph.AddEdge(source, successor));
    }

    return {};
}

} // namespace

std::expected<DirectedGraph, error::Error>
DirectedGraph::FromFile(const std::filesystem::path& path, const std::string_view separators) try
{
    std::ifstream input(path);
    if (!input)
    {
        return error::ReportFailure(error::Error::FileOpenFailed, path.string());
    }

    DirectedGraph graph;

    for (ParseLocation location{.path = path, .line_number = 1, .line = {}};
         std::getline(input, location.line);
         ++location.line_number)
    {
        BAIGRAPHS_RETURN_IF_ERROR(ReadAdjacencyRow(location, separators, graph));
    }

    if (input.bad() || !input.eof())
    {
        return error::ReportFailure(error::Error::FileReadFailed, path.string());
    }

    return graph;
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
