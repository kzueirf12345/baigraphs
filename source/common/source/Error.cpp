#include <common/ErrorHandling.hpp>

#include <iostream>

namespace baigraphs::error {

std::string_view
ToString(const Error error) noexcept
{
    switch (error)
    {
    case Error::InvalidArguments:
        return "Expected [-i <graph-file>] [-o <output-directory>]";
    case Error::FileOpenFailed:
        return "Could not open the file";
    case Error::FileReadFailed:
        return "Could not read the file";
    case Error::FileWriteFailed:
        return "Could not write the file";
    case Error::StreamWriteFailed:
        return "Could not write to the stream";
    case Error::DirectoryCreateFailed:
        return "Could not create the directory";
    case Error::ConsoleWriteFailed:
        return "Could not write to standard output";
    case Error::InvalidVertexId:
        return "Expected an unsigned 64-bit vertex number";
    case Error::MissingEdgeVertex:
        return "Edge endpoint is missing from the graph";
    case Error::BoundaryVerticesAlreadyPresent:
        return "The graph already contains Start or End";
    case Error::GraphHasCycle:
        return "The graph contains a cycle";
    case Error::GraphvizLaunchFailed:
        return "Could not launch dot";
    case Error::GraphvizRenderFailed:
        return "Could not render SVG with dot";
    case Error::OutOfMemory:
        return "Out of memory";
    case Error::SizeLimitExceeded:
        return "Size limit exceeded";
    case Error::UnexpectedFailure:
        return "Unexpected failure";
    case Error::NotImplemented:
        return "Smth is not implemented";
    }

    return "Unknown error";
}

std::unexpected<Error>
ReportFailure(
    const Error code, const std::string_view detail, const std::source_location location
) noexcept
{
    try
    {
        std::cerr << location.file_name() << ':' << location.line() << ": error: " << ToString(code);
        if (!detail.empty())
        {
            std::cerr << ": " << detail;
        }
        std::cerr << '\n';
    }
    catch (...)
    {
        // A failed diagnostic must still allow cleanup and error propagation.
    }

    return std::unexpected(code);
}

} // namespace baigraphs::error
