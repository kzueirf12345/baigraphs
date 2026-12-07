#include <common/ErrorHandling.hpp>

#include <iostream>

namespace baigraphs::error {

std::string_view
ToString(const Error error) noexcept
{
    switch (error)
    {
    case Error::FileOpenFailed:
        return "Could not open the file";
    case Error::FileReadFailed:
        return "Could not read the file";
    case Error::FileWriteFailed:
        return "Could not write the file";
    case Error::DirectoryCreateFailed:
        return "Could not create the directory";
    case Error::NotImplemented:
        return "Smth is not implemented";
    }

    return "Unknown error";
}

std::unexpected<Error>
ReportFailure(
    const std::string_view operation, const Error code, const std::string_view detail
) noexcept
{
    try
    {
        std::cerr << "Can't " << operation << ". Error: " << ToString(code);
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
