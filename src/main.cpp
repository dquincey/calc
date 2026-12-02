/*
TODO basically right.... here's the list of features
- brackets
- square root
- be able to put an operation on the end and it do that operation
- be able to edit things in the stack
- undo tree
- being able to keep things as expressions. (and fractions)
- being able to yank things
*/
#include <cctype>
#define TB_IMPL
#include "draw.hpp"
#include "maths.hpp"
#include "stack.hpp"
#include "termbox2.h"
#include "textbox.hpp"
#include <iostream>
#include <string>

int main() {
    maths::evaluate_string("hi(hello)");
    tb_init();
    tb_event ev;
    tb_clear();

    std::string display_string = "";
    stack::Stack number_stack{0, 0, tb_width() - 1, tb_height() - 4};
    textbox::Textbox text_box{0, tb_height() - 3, tb_width() - 1, tb_height() - 1, display_string};
    tb_present();

    while (true) {
        tb_poll_event(&ev);
        if (ev.ch == 'q' || ev.key == TB_KEY_ESC) {
            break;
        }
        if (ev.ch != 0) {
            if (ev.ch == '-' || ev.ch == '.' || std::isdigit(ev.ch) || ev.ch == '+' || ev.ch == '*' || ev.ch == '/' ||
                ev.ch == '(' || ev.ch == ')' || ev.ch == '^') {
                text_box.push_char(ev.ch);
            }
        }
        if (ev.key == TB_KEY_ENTER) {
            if (text_box.get_text() != "") {
                number_stack.push_stack(maths::evaluate_expression(text_box.get_text()));
                text_box.clear();
            }
        }
        if (ev.key == TB_KEY_BACKSPACE || ev.key == TB_KEY_BACKSPACE2) {
            if (!text_box.get_text().empty()) {
                text_box.backspace();
            } else {
                if (number_stack.get_select_mode() == true) {
                    number_stack.delete_selected();
                } else {
                    number_stack.delete_current();
                }
                number_stack.change_focus(-1);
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
        }
        if (ev.ch == 'K') {
            number_stack.move(-1);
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
        }
        if (ev.ch == 'm') {
            number_stack.do_operation(maths::multiply);
        }
        if (ev.ch == 'd') {
            number_stack.do_operation(maths::divide);
        }
        if (ev.ch == 's') {
            number_stack.do_operation(maths::subtract);
        }
        if (ev.ch == 'p') {
            number_stack.do_operation(maths::power);
        }
        if (ev.ch == 'D') {
            if (number_stack.get_select_mode() == true) {
                number_stack.delete_selected();
            } else {
                number_stack.delete_current();
            }
        }
        number_stack.clamp_focus();
        tb_clear();
        text_box.render();
        number_stack.render();
        tb_present();
    }

    tb_shutdown();
}
