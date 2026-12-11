#include <cstdlib>
#include <exception>
#include <expected>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <new>
#include <stdexcept>
#include <string_view>
#include <vector>

#include <arg_parser/ArgParser.hpp>
#include <common/ErrorHandling.hpp>
#include <graph/DirectedGraph.hpp>

namespace {

[[nodiscard]] std::expected<void, baigraphs::error::Error>
Run(int argc, char* const argv[]);

} // namespace

int
main(const int argc, char** const argv)
{
    const auto result = Run(argc, argv);
    return result ? EXIT_SUCCESS : EXIT_FAILURE;
}

namespace {

[[nodiscard]] static std::expected<void, baigraphs::error::Error>
PrintOrder(const std::vector<baigraphs::graph::Vertex>& order)
{
    std::cout << "Order:";
    for (const baigraphs::graph::Vertex& vertex : order)
    {
        BAIGRAPHS_ASSIGN_OR_RETURN(const auto name, vertex.Name());
        std::cout << ' ' << name;
    }
    std::cout << std::endl;

    return {};
}

[[nodiscard]] static std::expected<std::vector<baigraphs::graph::Vertex>, baigraphs::error::Error>
GetOrder(const baigraphs::graph::DirectedGraph& graph)
{
    auto order = graph.TopologicalSort();
    if (order == std::unexpected(baigraphs::error::Error::GraphHasCycle))
    {
        std::cerr << "Warning: "
                  << baigraphs::error::ToString(baigraphs::error::Error::GraphHasCycle)
                  << ". Using DFS reverse postorder (RPO).\n";

        return graph.RPO();
    }

    return order;
}

[[nodiscard]] static std::filesystem::path
GetOutputFilename(const std::filesystem::path& input_path, const std::string_view suffix = {})
{
    auto filename = input_path.stem();
    filename += suffix;
    filename += ".dot";
    return filename;
}

[[nodiscard]] static std::expected<std::ofstream, baigraphs::error::Error>
GetStream(const std::filesystem::path& output_path)
{
    std::ofstream output(output_path);
    if (!output)
    {
        return baigraphs::error::ReportFailure(
            baigraphs::error::Error::FileOpenFailed, output_path.string()
        );
    }

    return output;
}

std::expected<void, baigraphs::error::Error>
Run(const int argc, char* const argv[]) try
{
    BAIGRAPHS_ASSIGN_OR_RETURN(const auto arguments, baigraphs::cli::ArgParser::Parse(argc, argv));

    BAIGRAPHS_ASSIGN_OR_RETURN(auto input_graph, baigraphs::graph::DirectedGraph::FromFile(arguments.graph_path));
    BAIGRAPHS_RETURN_IF_ERROR(input_graph.AddStartAndEnd());

    BAIGRAPHS_ASSIGN_OR_RETURN(const auto order, GetOrder(input_graph));

    const auto output_path = arguments.output_dir / GetOutputFilename(arguments.graph_path);
    BAIGRAPHS_ASSIGN_OR_RETURN(auto output, GetStream(output_path));
    BAIGRAPHS_RETURN_IF_ERROR(input_graph.Serialize(output, order));

    BAIGRAPHS_ASSIGN_OR_RETURN(const auto dominator_tree, input_graph.BuildDominatorTree());

    const auto dominator_path = arguments.output_dir / GetOutputFilename(arguments.graph_path, "_dominators");
    BAIGRAPHS_ASSIGN_OR_RETURN(auto dominator_output, GetStream(dominator_path));
    BAIGRAPHS_RETURN_IF_ERROR(dominator_tree.Serialize(dominator_output));

    BAIGRAPHS_ASSIGN_OR_RETURN(const auto post_dominator_tree, input_graph.BuildPostDominatorTree());

    const auto post_dominator_path =
        arguments.output_dir / GetOutputFilename(arguments.graph_path, "_postdominators");
    BAIGRAPHS_ASSIGN_OR_RETURN(auto post_dominator_output, GetStream(post_dominator_path));
    BAIGRAPHS_RETURN_IF_ERROR(post_dominator_tree.Serialize(post_dominator_output));

    return PrintOrder(order);
}
catch (const std::bad_alloc&)
{
    return baigraphs::error::ReportFailure(baigraphs::error::Error::OutOfMemory);
}
catch (const std::length_error&)
{
    return baigraphs::error::ReportFailure(baigraphs::error::Error::SizeLimitExceeded);
}
catch (const std::exception& exception)
{
    return baigraphs::error::ReportFailure(
        baigraphs::error::Error::UnexpectedFailure, exception.what()
    );
}

} // namespace
