#pragma once

#include <expected>
#include <filesystem>
#include <string>

#include <common/Error.hpp>

namespace baigraphs::graphviz {

[[nodiscard]] std::expected<void, error::Error>
RenderSvg(const std::string& dot_source, const std::filesystem::path& output_path);

} // namespace baigraphs::graphviz
