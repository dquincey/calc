#pragma once
#include <atomic>
#include <string>
namespace maths {
bool is_between(int low, int high, int val);
double evaluate_string(std::string str);
double evaluate_expression(std::string str);
int move_towards(int a, int b);
std::string format_double(double num, bool commas = true);
double add(double a, double b);
double root_backwards(double a, double b);
double root(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double a, double b);
uint64_t generate_id();
} // namespace maths
