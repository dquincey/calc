#include "textbox.hpp"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
namespace maths {
bool is_between(int low, int high, int val) {
    if (low > high) {
        std::swap(low, high);
    }
    return (val >= low && val <= high);
}
std::string format_double(double num) {
    std::string str = std::to_string(num);
    str.erase(str.find_last_not_of('0') + 1, std::string::npos);
    str.erase(str.find_last_not_of('.') + 1, std::string::npos);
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
double evaluate_string(std::string str) {
    std::string first_block;
    std::vector<double> numbers = {};
    bool is_digit = true;
    if (std::isdigit(str[0])) {
    }
    auto get_number = [&](int start) -> std::string {
        auto is_viable = [&](char ch) -> bool {
            if (std::isdigit(ch) || ch == '.' || ch == '-') {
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

    if (is_digit == true) {
        for (int i = 0; i < static_cast<int>(str.length()); i++) {
            if (!(std::isdigit(str[i]) || str[i] == '-' || str[i] == '.')) {
                continue;
            }
            std::string current_number = get_number(i);
            numbers.emplace_back(stod(current_number));
            i += current_number.length();
        }
    }
    return numbers[0];
}
} // namespace maths
