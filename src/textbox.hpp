#pragma once
#include <string>
namespace textbox {

const int base_length = 30;
class Textbox {

  private:
    int cursor_position = 0;
    int x1, x2, y1, y2;
    std::string text = "";
    int string_pos_x, string_pos_y;
    std::string title = "";

  public:
    void render();
    void push_char(const char &character);
    void set_text(std::string str);
    void bind_to_middle();
    void move_cursor(int change);
    void clear();
    void backspace();

    Textbox();
    Textbox(int X1, int Y1, int X2, int Y2);
    Textbox(int X1, int Y1, int X2, int Y2, std::string newtext);
    Textbox(int X1, int Y1, int X2, int Y2, std::string newtext, std::string new_title);

    const std::string &get_text() const;
};
} // namespace textbox
