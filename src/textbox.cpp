#include "textbox.hpp"
#include "draw.hpp"
#include "stack.hpp"
#include "termbox2.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
namespace textbox {

void Textbox::render()
{
    if (stack::edit_mode) {
        title = "Edit";
    } else {
        title = "Insert";
    }
    if (!text.empty() or stack::edit_mode == true) {
        draw::make_square(x1 - 1, y1, x2 + 1, y2, title);
        tb_print(string_pos_x, string_pos_y, TB_DEFAULT, TB_DEFAULT, text.c_str());
        tb_set_cursor(string_pos_x + cursor_position, string_pos_y);
    } else {
        tb_hide_cursor();
    }
}
void Textbox::bind_to_middle()
{
    x1 = std::floor(tb_width() / 2 - base_length / 2);
    x2 = x1 + base_length;
    if (text.length() > x2 - x1) {
        x1 = static_cast<int>(tb_width() / 2 - text.length() / 2);
        x2 = x1 + text.length();
        string_pos_x = x1 + 1;
    }
    string_pos_x = static_cast<int>((x1 + x2) / 2) - static_cast<int>(text.length() / 2);
}
void Textbox::push_char(const char& character)
{
    text.insert(text.begin() + cursor_position, character);
    move_cursor(1);
}
Textbox::Textbox()
    : x1(9)
    , y1(9)
    , x2(18)
    , y2(19)
    , string_pos_x(x1 + 1)
    , string_pos_y(y1 + 1)
{
    render();
}

Textbox::Textbox(int X1, int Y1, int X2, int Y2)
    : x1(X1)
    , x2(X2)
    , y1(Y1)
    , y2(Y2)
    , string_pos_x(x1 + 1)
    , string_pos_y(y1 + 1)
{
    render();
}
Textbox::Textbox(int X1, int Y1, int X2, int Y2, std::string newtext)
    : x1(X1)
    , x2(X2)
    , y1(Y1)
    , y2(Y2)
    , string_pos_x(x1 + 1)
    , string_pos_y(y1 + 1)
    , text(newtext)
{
    render();
}

Textbox::Textbox(int X1, int Y1, int X2, int Y2, std::string newtext, std::string new_title)
    : x1(X1)
    , x2(X2)
    , y1(Y1)
    , y2(Y2)
    , string_pos_x(x1 + 1)
    , string_pos_y(y1 + 1)
    , text(newtext)
    , title(new_title)
{
    render();
}
void Textbox::backspace()
{
    if (!text.empty() && cursor_position - 1 >= 0) {
        text.erase(cursor_position - 1, 1);
        move_cursor(-1);
    }
}
void Textbox::move_cursor(int change)
{
    if (cursor_position + change >= 0 && cursor_position + change <= text.size()) {
        cursor_position += change;
    }
}
void Textbox::clear()
{
    text = "";
    cursor_position = 0;
}
const std::string& Textbox::get_text() const { return text; }

void Textbox::set_text(std::string str)
{
    text = str;
    cursor_position = text.size();
}
} // namespace textbox
