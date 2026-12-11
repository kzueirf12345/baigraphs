#pragma once

#include <compare>
#include <cstdint>
#include <expected>
#include <string>

#include <common/Error.hpp>

namespace baigraphs::graph {

using VertexId = std::uint64_t;

enum class BoundaryVertex {
    Start,
    End,
};

struct Vertex {
    constexpr Vertex() noexcept = default;

    constexpr Vertex(const VertexId id) noexcept : id_(id)
    {
    }

    constexpr Vertex(const BoundaryVertex boundary) noexcept
        : kind_(boundary == BoundaryVertex::Start ? Kind::Start : Kind::End)
    {
    }

    [[nodiscard]] constexpr std::strong_ordering
    operator<=>(const Vertex& other) const noexcept = default;

    [[nodiscard]] std::expected<std::string, error::Error>
    Name() const;

private:
    enum class Kind {
        Start,
        Number,
        End,
    };

    Kind kind_ = Kind::Number;
    VertexId id_ = 0;
};

} // namespace baigraphs::graph
