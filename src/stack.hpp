#pragma once
#include <functional>
#include <optional>
#include <string>
#include <vector>
namespace stack {
extern std::vector<int> number_stack;
extern double (*auto_operation)(double a, double b);
class Stack {
  private:
    int x1, y1, x2, y2;
    std::vector<double> number_stack = {};
    int focus;
    int select_origin;
    bool select_mode = false;
    bool edit_mode = false;

  public:
    const bool get_select_mode() const;
    void set_edit_mode(bool to);
    bool &get_edit_mode();
    double get_under_focus();
    void edit_current(double new_number);
    void to_selected(double (*func)(double a, double b));
    void clear_all();
    void delete_current();
    void clamp_focus();
    void delete_selected();
    void to_selected(std::function<void()> func);
    void to_selected(void (*func)(int index));
    void do_operation(double (*func)(double a, double b));
    Stack(int x1, int y1, int x2, int y2);
    void push_stack(double number);
    void push_stack(std::string number);
    void change_focus(int change);
    void toggle_select_mode();
    void render();
    void move(int change);
};
} // namespace stack
