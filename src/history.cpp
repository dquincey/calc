#include "history.hpp"
#include "iostream"
#include "stack.hpp"
#include <tuple>
#include <vector>
namespace history {
struct history_inst {
    std::vector<double> stack_inst;
    int focus_inst;
    history_inst(std::vector<double> s, int f) {
        stack_inst = s;
        focus_inst = f;
    }
};
std::vector<history_inst> history;
int current = 0;
void add_to_history() {
    if (current < static_cast<int>(history.size() - 1)) {
        history.erase(history.begin() + current + 1, history.end());
    }
    history.emplace_back(history_inst(stack::number_stack, stack::focus));

    current = history.size() - 1;
}
void undo() {
    if (current - 1 >= 0) {
        current--;
        stack::number_stack = history[current].stack_inst;
        stack::focus = history[current].focus_inst;
    }
}
void redo() {
    if (current + 1 < history.size()) {
        current++;
        stack::number_stack = history[current].stack_inst;
        stack::focus = history[current].focus_inst;
    }
}

} // namespace history
