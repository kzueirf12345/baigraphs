#include <arg_parser/ArgParser.hpp>

#include <new>
#include <stdexcept>
#include <string_view>

#include <common/ErrorHandling.hpp>

namespace baigraphs::cli {

#define BAIGRAPHS_FLAG_CASE_(letter)                                                                \
case #letter[0] + ('a' - 'A'):                                                                      \
    BAIGRAPHS_RETURN_IF_ERROR(Handle##letter(arguments, value));                                    \
    break

std::expected<ArgParser::Arguments, error::Error>
ArgParser::Parse(const int argc, const char* const argv[]) try
{
    Arguments arguments;

    for (int index = 1; index < argc; index += 2)
    {
        const std::string_view option = argv[index];
        if (option.size() != 2 || option.front() != '-' || index + 1 >= argc)
        {
            return error::ReportFailure(error::Error::InvalidArguments, option);
        }

        const std::string_view value = argv[index + 1];
        if (value.empty())
        {
            return error::ReportFailure(error::Error::InvalidArguments, option);
        }

        switch (option[1])
        {
            BAIGRAPHS_FLAG_CASE_(I);
            BAIGRAPHS_FLAG_CASE_(O);
            default:
                return error::ReportFailure(error::Error::InvalidArguments, option);
        }

    }

    return arguments;
}
catch (const std::bad_alloc&)
{
    return error::ReportFailure(error::Error::OutOfMemory);
}
catch (const std::length_error&)
{
    return error::ReportFailure(error::Error::SizeLimitExceeded);
}
#undef BAIGRAPHS_FLAG_CASE_

std::expected<void, error::Error>
ArgParser::HandleI(Arguments& arguments, const std::string_view value)
{
    arguments.graph_path = value;
    return {};
}

std::expected<void, error::Error>
ArgParser::HandleO(Arguments& arguments, const std::string_view value)
{
    arguments.output_dir = value;
    return {};
}

} // namespace baigraphs::cli
