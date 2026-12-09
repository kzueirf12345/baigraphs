#pragma once

#include <cstdint>
#include <expected>
#include <string>
#include <variant>

#include <common/Error.hpp>

namespace baigraphs::graph {

using VertexId = std::uint64_t;

enum class BoundaryVertex {
    Start,
    End,
};

using Vertex = std::variant<VertexId, BoundaryVertex>;

[[nodiscard]] std::expected<std::string, error::Error>
VertexName(const Vertex& vertex);

} // namespace baigraphs::graph
