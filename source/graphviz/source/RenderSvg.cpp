#include <graphviz/RenderSvg.hpp>

#include <cerrno>
#include <new>
#include <stdexcept>
#include <string>
#include <system_error>

#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

#include <common/ErrorHandling.hpp>

namespace baigraphs::graphviz {

std::expected<void, error::Error>
RenderSvg(const std::filesystem::path& input_path, const std::filesystem::path& output_path) try
{
    const std::filesystem::path current_dir{"."};
    auto input = (current_dir / input_path).string();
    auto output = (current_dir / output_path).string();

    char executable[] = "dot";
    char format[] = "-Tsvg";
    char output_option[] = "-o";
    char* const arguments[] =
        {executable, format, output_option, output.data(), input.data(), nullptr};

    pid_t pid;
    const auto spawn_error =
        ::posix_spawnp(&pid, executable, nullptr, nullptr, arguments, ::environ);
    if (spawn_error != 0)
    {
        return error::ReportFailure(
            error::Error::GraphvizLaunchFailed,
            std::error_code(spawn_error, std::generic_category()).message()
        );
    }

    int status;
    while (::waitpid(pid, &status, 0) == -1)
    {
        const auto wait_error = errno;
        if (wait_error != EINTR)
        {
            return error::ReportFailure(
                error::Error::GraphvizRenderFailed,
                std::error_code(wait_error, std::generic_category()).message()
            );
        }
    }

    if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
    {
        return {};
    }

    const auto detail = WIFEXITED(status)
        ? "dot exited with code " + std::to_string(WEXITSTATUS(status))
        : "dot terminated by signal " + std::to_string(WTERMSIG(status));
    return error::ReportFailure(error::Error::GraphvizRenderFailed, detail);
}
catch (const std::bad_alloc&)
{
    return error::ReportFailure(error::Error::OutOfMemory);
}
catch (const std::length_error&)
{
    return error::ReportFailure(error::Error::SizeLimitExceeded);
}

} // namespace baigraphs::graphviz
