#pragma once

#include <string_view>

namespace baigraphs::error {

enum class Error {
    FileOpenFailed,
    FileReadFailed,
};

[[nodiscard]] std::string_view
ToString(Error error) noexcept;

} // namespace baigraphs::error
