#pragma once

#include <string_view>

namespace baigraphs::error {

enum class Error {
    InvalidArguments,
    FileOpenFailed,
    FileReadFailed,
    FileWriteFailed,
    DirectoryCreateFailed,
    ConsoleWriteFailed,
    OutOfMemory,
    SizeLimitExceeded,
    NotImplemented,
};

[[nodiscard]] std::string_view
ToString(Error error) noexcept;

} // namespace baigraphs::error
