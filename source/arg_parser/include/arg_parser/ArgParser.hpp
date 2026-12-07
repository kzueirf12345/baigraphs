#pragma once

#include <expected>
#include <filesystem>
#include <iosfwd>
#include <string_view>

#include <common/Error.hpp>

namespace baigraphs::cli {

class ArgParser {
public:
    struct Arguments {
        std::filesystem::path graph_path;
        bool show_help = false;
    };

    [[nodiscard]] static std::expected<Arguments, error::Error>
    Parse(int argc, const char* const argv[]);

    [[nodiscard]] static std::expected<void, error::Error>
    PrintHelp(std::ostream& output, std::string_view program);
};

} // namespace baigraphs::cli
