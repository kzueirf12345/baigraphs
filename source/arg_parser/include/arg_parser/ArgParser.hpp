#pragma once

#include <expected>
#include <filesystem>
#include <string_view>

#include <common/Error.hpp>

namespace baigraphs::cli {

class ArgParser {
public:
    struct Arguments {
        std::filesystem::path graph_path = "input.txt";
        std::filesystem::path output_dir = "assets";
    };

    [[nodiscard]] static std::expected<Arguments, error::Error>
    Parse(int argc, const char* const argv[]);

private:
    [[nodiscard]] static std::expected<void, error::Error>
    HandleI(Arguments& arguments, std::string_view value);

    [[nodiscard]] static std::expected<void, error::Error>
    HandleO(Arguments& arguments, std::string_view value);
};

} // namespace baigraphs::cli
