#pragma once
#include <optional>
#include <string>
namespace draw {
// void make_square(int x1, int y1, int x2, int y2);

void make_square(int x1, int y1, int x2, int y2, std::optional<std::string> title = std::nullopt);
} // namespace draw
