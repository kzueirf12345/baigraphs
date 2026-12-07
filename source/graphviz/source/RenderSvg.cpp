#include <graphviz/RenderSvg.hpp>

#include <common/ErrorHandling.hpp>

namespace baigraphs::graphviz {

std::expected<void, error::Error>
RenderSvg(const std::string&, const std::filesystem::path&)
{
    // TODO
    return error::ReportFailure("render SVG", error::Error::NotImplemented);
}

} // namespace baigraphs::graphviz
