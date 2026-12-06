#pragma once
#include "stack.hpp"
#include <vector>
namespace history {
void add_to_history();
void redo();
void undo();

} // namespace history
