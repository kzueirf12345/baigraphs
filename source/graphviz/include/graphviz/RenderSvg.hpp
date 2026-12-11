#pragma once

#include <expected>
#include <filesystem>

#include <common/Error.hpp>

namespace baigraphs::graphviz {

[[nodiscard]] std::expected<void, error::Error>
RenderSvg(const std::filesystem::path& input_path, const std::filesystem::path& output_path);

} // namespace baigraphs::graphviz
