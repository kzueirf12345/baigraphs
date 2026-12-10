#pragma once

#include <expected>
#include <source_location>
#include <string_view>

#include <common/Error.hpp>

namespace baigraphs::error {

std::unexpected<Error>
ReportFailure(
    Error code,
    std::string_view detail = {},
    std::source_location location = std::source_location::current()
) noexcept;

} // namespace baigraphs::error

#define BAIGRAPHS_DETAIL_CHECK_RESULT(result, ...)                                                  \
    do                                                                                              \
    {                                                                                               \
        const auto& baigraphs_checked_result = (result);                                            \
        if (!baigraphs_checked_result)                                                              \
        {                                                                                           \
            const auto baigraphs_error = baigraphs_checked_result.error();                          \
            __VA_OPT__({ __VA_ARGS__ })                                                             \
            return std::unexpected(baigraphs_error);                                                \
        }                                                                                           \
    } while (false)

#define BAIGRAPHS_RETURN_IF_ERROR(expression, ...)                                                  \
    BAIGRAPHS_DETAIL_CHECK_RESULT((expression) __VA_OPT__(,) __VA_ARGS__)

#define BAIGRAPHS_DETAIL_JOIN_IMPL(first, second) first##second
#define BAIGRAPHS_DETAIL_JOIN(first, second) BAIGRAPHS_DETAIL_JOIN_IMPL(first, second)

#define BAIGRAPHS_DETAIL_ASSIGN_OR_RETURN(target, expression, result)                               \
    auto result = (expression);                                                                     \
    BAIGRAPHS_DETAIL_CHECK_RESULT(result);                                                          \
    target = *std::move(result)

#define BAIGRAPHS_ASSIGN_OR_RETURN(target, expression)                                              \
    BAIGRAPHS_DETAIL_ASSIGN_OR_RETURN(                                                              \
        target, (expression), BAIGRAPHS_DETAIL_JOIN(baigraphs_result_, __LINE__)                    \
    )
