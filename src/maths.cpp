#include "stack.hpp"
#include "textbox.hpp"
#include <algorithm>
#include <atomic>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <math.h>
#include <optional>
#include <regex>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
namespace maths {
bool is_between(int low, int high, int val) {
    if (low > high) {
        std::swap(low, high);
    }
    return (val >= low && val <= high);
}
std::string format_double(double num, bool commas = true) {
    std::string str = std::to_string(num);
    str.erase(str.find_last_not_of('0') + 1, std::string::npos);
    str.erase(str.find_last_not_of('.') + 1, std::string::npos);
    if (commas == true) {
        int to;
        if (str.find(".") != std::string::npos) {
            to = str.find(".");
        } else {
            to = static_cast<int>(str.size());
        }

        for (int i = 0; i < to; i++) {

            if (i % 3 == 0 && i > 1 && str[to - 1 - i] != '-') {
                str.insert((to - i), ",");
            }
        }
    }
    return str;
}
int move_towards(int a, int b) {
    int direction = (b - a) / std::abs(b - a);
    auto [low, high] = std::minmax(a, b);
    return std::clamp(a + direction, low, high);
}

double add(double a, double b) { return a + b; }
double subtract(double a, double b) { return a - b; }
double multiply(double a, double b) { return a * b; }
double divide(double a, double b) { return a / b; }
double power(double a, double b) { return std::pow(a, b); }
double root_backwards(double a, double b) { return rootn(b, a); }
double root(double a, double b) { return rootn(a, b); }

double evaluate_expression(std::string str) {
    std::vector<double> numbers = {};
    std::vector<double (*)(double, double)> operations;
    auto get_number = [&](int start) -> std::string {
        auto is_viable = [&](char ch) -> bool {
            if (std::isdigit(ch) || ch == '.') {
                return true;
            } else {
                return false;
            }
        };
        int end;
        int i = start;
        while (i < static_cast<int>(str.size()) && is_viable(str[i])) {
            i++;
        }
        return str.substr(start, i - start);
    };
    auto is_neg = [&](int i) {
        if (!(i - 1 >= 0 && str[i - 1] == '-')) {
            return false;
        }
        if (i - 2 < 0) {
            return true;
        }
        if (std::isdigit(str[i - 2]) || str[i - 2] == '.') {
            return false;
        } else {
            return true;
        }
    };
    for (int i = 0; i < static_cast<int>(str.length()); i++) {
        if (!(std::isdigit(str[i]) || str[i] == '.')) {
            continue;
        }
        std::string current_number = get_number(i);
        if (is_neg(i)) {
            i += current_number.length();
            current_number.insert(current_number.begin(), '-');
        } else {
            i += current_number.length();
        }
        numbers.emplace_back(stod(current_number));
        if (i < static_cast<int>(str.length())) {
            switch (str[i]) {
            case '-':
                operations.emplace_back(subtract);
                break;
            case '+':
                operations.emplace_back(add);
                break;
            case '/':
                operations.emplace_back(divide);
                break;
            case '*':
                operations.emplace_back(multiply);
                break;
            case '^':
                operations.emplace_back(power);
                break;
            case 'R':
                operations.emplace_back(root_backwards);
                break;
            }
        }
    }
    auto calculate = [&]() -> double {
        if (numbers.size() <= 0) {
            return 0;
        }
        double return_value = 0;
        auto do_operation = [&](int i) {
            if (i + 1 < numbers.size()) {
                numbers[i] = operations[i](numbers[i], numbers[i + 1]);
                numbers.erase(numbers.begin() + i + 1);
            }
            operations.erase(operations.begin() + i);
        };
        for (int i = 0; i < static_cast<int>(operations.size());) {
            if (operations[i] == &power || operations[i] == &root_backwards) {
                do_operation(i);
            } else {
                i++;
            }
        }
        for (int i = 0; i < static_cast<int>(operations.size());) {
            if (operations[i] == &multiply || operations[i] == &divide) {
                do_operation(i);
            } else {
                i++;
            }
        }
        for (int i = 0; i < static_cast<int>(operations.size());) {
            if (operations[i] == &add || operations[i] == &subtract) {
                do_operation(i);
            } else {
                i++;
            }
        }

        return_value = numbers[0];
        return return_value;
    };
    return calculate();
}

double evaluate_string(std::string str) {
    struct pair {
        std::optional<int> open;
        std::optional<int> close;
        int level;
        pair(int new_open) { open = new_open; }
    };
    std::vector<pair> bracket_pairs;

    for (int i = 0; i < static_cast<int>(str.size()); i++) {
        if (str[i] == '(' && i - 1 >= 0 && (std::isdigit(str[i - 1]) || str[i - 1] == '.')) {
            str.insert(str.begin() + i, '*');
        }
    }
    std::vector<int> priority;
    int current_level = 0;
    int max_level = 0;
    for (int i = 0; i < static_cast<int>(str.length()); i++) {
        if (str[i] == '(') {
            current_level++;
            max_level++;
            bracket_pairs.emplace_back(pair{i});
            priority.emplace_back(static_cast<int>(bracket_pairs.size() - 1));
            bracket_pairs.back().level = current_level;
        } else if (str[i] == ')' && !bracket_pairs.empty()) {
            bracket_pairs[priority.back()].close = i;
            priority.pop_back();
            current_level--;
        }
    }
    for (int j = max_level; j > 0; j--) {
        for (pair i : bracket_pairs) {
            if (i.level == j && i.close.has_value()) {
                std::string bracketed_string = str.substr(i.open.value() + 1, i.close.value() - i.open.value() - 1);
                str.replace(i.open.value(), i.close.value() - i.open.value() + 1,
                            std::to_string(evaluate_expression(bracketed_string)));
            }
        }
    }
    switch (str.back()) {
    case '+':
        stack::auto_operation = add;
        break;
    case '-':
        stack::auto_operation = add;
        break;
    case '/':
        stack::auto_operation = divide;
        break;
    case '*':
        stack::auto_operation = multiply;
        break;
    case '^':
        stack::auto_operation = power;
        break;
    case 'R':
        stack::auto_operation = root;
        break;
    };
    return evaluate_expression(str);
}

uint64_t generate_id() {
    static std::atomic<uint64_t> counter{1};
    return counter.fetch_add(1, std::memory_order_relaxed);
}
} // namespace maths
