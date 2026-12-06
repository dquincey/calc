/*
TODO basically right.... here's the list of features
- standard form
- be able to put an operation on the end and it do that operation
- undo tree
- being able to yank things
- being able to keep things as expressions. (and fractions)
*/
#include <cctype>
#define TB_IMPL
#include "draw.hpp"
#include "history.hpp"
#include "maths.hpp"
#include "stack.hpp"
#include "termbox2.h"
#include "textbox.hpp"
#include <iostream>
#include <string>

int main() {
    tb_init();
    tb_event ev;
    tb_clear();

    std::string display_string = "";
    stack::Stack number_stack{0, 0, tb_width() - 1, tb_height() - 1};
    textbox::Textbox text_box{tb_width() / 2 - 2, tb_height() / 2 - 1, tb_width() / 2 + 2, tb_height() / 2 + 1,
                              display_string};
    history::add_to_history();
    tb_present();

    while (true) {
        tb_poll_event(&ev);
        if (ev.ch == 'q') {
            break;
        }
        if (ev.key == TB_KEY_ESC) {
            text_box.clear();
            stack::edit_mode = false;
            if (number_stack.get_select_mode()) {
                number_stack.toggle_select_mode();
            }
        }
        if (ev.ch != 0) {
            if (ev.ch == '-' || ev.ch == '.' || std::isdigit(ev.ch) || ev.ch == '+' || ev.ch == '*' || ev.ch == '/' ||
                ev.ch == '(' || ev.ch == ')' || ev.ch == '^' || ev.ch == 'R') {
                text_box.push_char(ev.ch);
            }
        }
        if (ev.key == TB_KEY_ENTER && !text_box.get_text().empty()) {
            if (stack::edit_mode == true) {
                if (number_stack.get_select_mode() == true) {
                    number_stack.edit_selected(maths::evaluate_string(text_box.get_text()));
                } else {
                    number_stack.edit_current(maths::evaluate_string(text_box.get_text()));
                }

                text_box.clear();
                stack::edit_mode = false;
            } else {
                number_stack.push_stack(maths::evaluate_string(text_box.get_text()));
                text_box.clear();
            }
            history::add_to_history();
        }
        if (ev.key == TB_KEY_BACKSPACE || ev.key == TB_KEY_BACKSPACE2) {

            if (!text_box.get_text().empty()) {
                text_box.backspace();
            } else if (stack::edit_mode == true) {
                stack::edit_mode = false;
            } else {
                if (number_stack.get_select_mode() == true) {
                    number_stack.delete_selected();
                } else {
                    number_stack.delete_current();
                }
                number_stack.change_focus(-1);
                history::add_to_history();
            }
        }
        if (ev.ch == 'j' || ev.key == TB_KEY_ARROW_DOWN) {
            number_stack.change_focus(1);
        }
        if (ev.ch == 'k' || ev.key == TB_KEY_ARROW_UP) {
            number_stack.change_focus(-1);
        }

        if (ev.ch == 'J') {
            number_stack.move(1);
            history::add_to_history();
        }
        if (ev.ch == 'K') {
            number_stack.move(-1);
            history::add_to_history();
        }
        if (ev.ch == 'v' || ev.ch == 'V') {
            number_stack.toggle_select_mode();
        }
        if (ev.key == TB_KEY_ARROW_LEFT) {
            text_box.move_cursor(-1);
        }
        if (ev.key == TB_KEY_ARROW_RIGHT) {
            text_box.move_cursor(1);
        }
        if (ev.ch == 'a') {
            number_stack.do_operation(maths::add);
            history::add_to_history();
        }
        if (ev.ch == 'm') {
            number_stack.do_operation(maths::multiply);
            history::add_to_history();
        }
        if (ev.ch == 'd') {
            number_stack.do_operation(maths::divide);
            history::add_to_history();
        }
        if (ev.ch == 's') {
            number_stack.do_operation(maths::subtract);
            history::add_to_history();
        }
        if (ev.ch == 'p') {
            number_stack.do_operation(maths::power);
            history::add_to_history();
        }
        if (ev.ch == 'r') {
            number_stack.do_operation(maths::root);
            history::add_to_history();
        }
        if (ev.ch == 'D') {
            if (number_stack.get_select_mode() == true) {
                number_stack.delete_selected();
            } else {
                number_stack.delete_current();
            }
            history::add_to_history();
        }
        if (ev.ch == 'c') {
            number_stack.clear_all();
            history::add_to_history();
        }
        if (ev.ch == 'e') {
            stack::edit_mode = true;
            text_box.set_text(maths::format_double(number_stack.get_under_focus(), false));
        }

        if (ev.ch == 'E') {
            stack::edit_mode = true;
        }
        if (ev.ch == 'u') {
            history::undo();
        }

        if (ev.ch == 'U') {
            history::redo();
        }
        number_stack.clamp_focus();
        tb_clear();
        text_box.bind_to_middle();
        text_box.render();
        number_stack.render();
        tb_present();
    }

    tb_shutdown();
}
