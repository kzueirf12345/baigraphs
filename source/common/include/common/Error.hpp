#pragma once

#include <string_view>

namespace baigraphs::error {

enum class Error {
    InvalidArguments,
    FileOpenFailed,
    FileReadFailed,
    FileWriteFailed,
    StreamWriteFailed,
    DirectoryCreateFailed,
    ConsoleWriteFailed,
    InvalidVertexId,
    MissingEdgeVertex,
    BoundaryVerticesAlreadyPresent,
    GraphHasCycle,
    GraphvizLaunchFailed,
    GraphvizRenderFailed,
    OutOfMemory,
    SizeLimitExceeded,
    UnexpectedFailure,
    NotImplemented,
};

[[nodiscard]] std::string_view
ToString(Error error) noexcept;

} // namespace baigraphs::error
