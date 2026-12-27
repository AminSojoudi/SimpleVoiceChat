#pragma once

#include <cstdio>
#include <format>
#include <utility>

// Stands in for C++23 std::print. Writes the whole text in one call, so lines
// from the GNS thread and the main thread don't mix.
template<typename... Args>
void Print(std::format_string<Args...> format, Args&&... args) {
    std::fputs(std::format(format, std::forward<Args>(args)...).c_str(), stdout);
}
