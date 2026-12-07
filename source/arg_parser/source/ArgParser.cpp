#include <arg_parser/ArgParser.hpp>

#include <format>
#include <new>
#include <ostream>
#include <stdexcept>
#include <string>
#include <string_view>

#include <common/ErrorHandling.hpp>

namespace baigraphs::cli {

namespace {

constexpr std::string_view HELP_MSG = "Usage: {} <graph-file>";

[[nodiscard]] std::expected<std::string, error::Error>
FormatHelp(const std::string_view program) try
{
    return std::format(HELP_MSG, program.empty() ? "./baigraphs" : program);
}
catch (const std::bad_alloc&)
{
    return error::ReportFailure(error::Error::OutOfMemory);
}
catch (const std::length_error&)
{
    return error::ReportFailure(error::Error::SizeLimitExceeded);
}

} // namespace

std::expected<ArgParser::Arguments, error::Error>
ArgParser::Parse(const int argc, const char* const argv[]) try
{
    if (argc != 2 || argv[1][0] == '\0')
    {
        const std::string_view program = argc > 0 ? argv[0] : "";
        BAIGRAPHS_ASSIGN_OR_RETURN(const auto help, FormatHelp(program));
        return error::ReportFailure(error::Error::InvalidArguments, help);
    }

    if (std::string_view(argv[1]) == "--help")
    {
        return Arguments{.graph_path = {}, .show_help = true};
    }

    return Arguments{.graph_path = std::filesystem::path(argv[1])};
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
ArgParser::PrintHelp(std::ostream& output, const std::string_view program) try
{
    BAIGRAPHS_ASSIGN_OR_RETURN(const auto help, FormatHelp(program));
    output << help << '\n' << std::flush;
    if (!output)
    {
        return error::ReportFailure(error::Error::ConsoleWriteFailed);
    }

    return {};
}
catch (const std::ios_base::failure& exception)
{
    return error::ReportFailure(error::Error::ConsoleWriteFailed, exception.what());
}
catch (const std::bad_alloc&)
{
    return error::ReportFailure(error::Error::OutOfMemory);
}

} // namespace baigraphs::cli
