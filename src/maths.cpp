#include "textbox.hpp"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <regex>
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
    std::vector<double> numbers = {};
    std::vector<double (*)(double, double)> operations;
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
    auto is_neg = [&](int i) {
        if (!(i - 1 >= 0 && str[i - 1] == '-')) {
            std::cerr << "behind isn't -\n";
            return false;
        }
        if (i - 2 < 0) {
            std::cerr << "is a negative!" << std::endl;
            return true;
        }
        if (std::isdigit(str[i - 2])) {
            return false;
        } else {
            std::cerr << "is a negative!" << std::endl;
            return true;
        }
    };
    if (is_digit == true) {
        for (int i = 0; i < static_cast<int>(str.length()); i++) {
            if (!(std::isdigit(str[i]) || str[i] == '.')) {
                continue;
            }
            std::string current_number = get_number(i);
            if (is_neg(i)) {
                i += current_number.length() - 1;
                current_number.insert(current_number.begin(), '-');
            } else {
                i += current_number.length();
            }
            numbers.emplace_back(stod(current_number));
            std::cerr << stod(current_number) << std::endl;
            switch (str[i]) {
            case '-':
                operations.emplace_back(subtract);
                std::cerr << "subtraction detected\n";
                break;
            case '+':
                operations.emplace_back(add);
                std::cerr << "addition detected\n";
                break;
            case '/':
                operations.emplace_back(divide);
                break;
            case '*':
                operations.emplace_back(multiply);
                break;
            }
        }
    }
    for (int i = 0; i < numbers.size(); i++) {
        std::cerr << "numbers: " << std::endl;
        std::cerr << numbers[i] << std::endl;
    }
    auto calculate = [&]() -> double {
        double return_value = 0;
        for (int i = 0; i < static_cast<int>(operations.size());) {
            if (i + 1 < numbers.size()) {
                numbers[i] = operations[i](numbers[i], numbers[i + 1]);
                numbers.erase(numbers.begin() + i + 1);
                operations.erase(operations.begin() + i);
            } else {
                operations.erase(operations.begin() + i);
            }
        }

        return_value = numbers[0];
        return return_value;
    };
    return calculate();
}
} // namespace maths
