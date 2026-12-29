#include "quickmenu.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace quickmenu {
namespace {

// The font: 5 x 8 pixels per letter, printable ASCII (32 to 126), drawn for this project (no font file, no licence to carry). One letter a
// line, its 8 rows from the top separated by spaces, '#' a lit pixel. Capitals and digits use rows 0 to 6; row 7 is for the tails of
// g, j, p, q, y and the comma.
constexpr const char *kFont[95] = {
    "..... ..... ..... ..... ..... ..... ..... .....",  // space
    "..#.. ..#.. ..#.. ..#.. ..#.. ..... ..#.. .....",  // !
    ".#.#. .#.#. ..... ..... ..... ..... ..... .....",  // "
    ".#.#. .#.#. ##### .#.#. ##### .#.#. .#.#. .....",  // #
    "..#.. .#### #.#.. .###. ..#.# ####. ..#.. .....",  // $
    "##... ##..# ...#. ..#.. .#... #..## ...## .....",  // %
    ".##.. #..#. #.#.. .#... #.#.# #..#. .##.# .....",  // &
    "..#.. ..#.. ..... ..... ..... ..... ..... .....",  // '
    "...#. ..#.. .#... .#... .#... ..#.. ...#. .....",  // (
    ".#... ..#.. ...#. ...#. ...#. ..#.. .#... .....",  // )
    "..... ..#.. #.#.# .###. #.#.# ..#.. ..... .....",  // *
    "..... ..#.. ..#.. ##### ..#.. ..#.. ..... .....",  // +
    "..... ..... ..... ..... ..... .##.. ..#.. .#...",  // ,
    "..... ..... ..... ##### ..... ..... ..... .....",  // -
    "..... ..... ..... ..... ..... .##.. .##.. .....",  // .
    "..... ....# ...#. ..#.. .#... #.... ..... .....",  // /
    ".###. #...# #..## #.#.# ##..# #...# .###. .....",  // 0
    "..#.. .##.. ..#.. ..#.. ..#.. ..#.. .###. .....",  // 1
    ".###. #...# ....# ...#. ..#.. .#... ##### .....",  // 2
    "##### ...#. ..#.. ...#. ....# #...# .###. .....",  // 3
    "...#. ..##. .#.#. #..#. ##### ...#. ...#. .....",  // 4
    "##### #.... ####. ....# ....# #...# .###. .....",  // 5
    "..##. .#... #.... ####. #...# #...# .###. .....",  // 6
    "##### ....# ...#. ..#.. .#... .#... .#... .....",  // 7
    ".###. #...# #...# .###. #...# #...# .###. .....",  // 8
    ".###. #...# #...# .#### ....# ...#. .##.. .....",  // 9
    "..... .##.. .##.. ..... .##.. .##.. ..... .....",  // :
    "..... .##.. .##.. ..... .##.. ..#.. .#... .....",  // ;
    "...#. ..#.. .#... #.... .#... ..#.. ...#. .....",  // <
    "..... ..... ##### ..... ##### ..... ..... .....",  // =
    ".#... ..#.. ...#. ....# ...#. ..#.. .#... .....",  // >
    ".###. #...# ....# ...#. ..#.. ..... ..#.. .....",  // ?
    ".###. #...# ....# .##.# #.#.# #.#.# .###. .....",  // @
    ".###. #...# #...# ##### #...# #...# #...# .....",  // A
    "####. #...# #...# ####. #...# #...# ####. .....",  // B
    ".###. #...# #.... #.... #.... #...# .###. .....",  // C
    "####. #...# #...# #...# #...# #...# ####. .....",  // D
    "##### #.... #.... ####. #.... #.... ##### .....",  // E
    "##### #.... #.... ####. #.... #.... #.... .....",  // F
    ".###. #...# #.... #.### #...# #...# .#### .....",  // G
    "#...# #...# #...# ##### #...# #...# #...# .....",  // H
    ".###. ..#.. ..#.. ..#.. ..#.. ..#.. .###. .....",  // I
    "..### ...#. ...#. ...#. ...#. #..#. .##.. .....",  // J
    "#...# #..#. #.#.. ##... #.#.. #..#. #...# .....",  // K
    "#.... #.... #.... #.... #.... #.... ##### .....",  // L
    "#...# ##.## #.#.# #.#.# #...# #...# #...# .....",  // M
    "#...# #...# ##..# #.#.# #..## #...# #...# .....",  // N
    ".###. #...# #...# #...# #...# #...# .###. .....",  // O
    "####. #...# #...# ####. #.... #.... #.... .....",  // P
    ".###. #...# #...# #...# #.#.# #..#. .##.# .....",  // Q
    "####. #...# #...# ####. #.#.. #..#. #...# .....",  // R
    ".#### #.... #.... .###. ....# ....# ####. .....",  // S
    "##### ..#.. ..#.. ..#.. ..#.. ..#.. ..#.. .....",  // T
    "#...# #...# #...# #...# #...# #...# .###. .....",  // U
    "#...# #...# #...# #...# #...# .#.#. ..#.. .....",  // V
    "#...# #...# #...# #.#.# #.#.# #.#.# .#.#. .....",  // W
    "#...# #...# .#.#. ..#.. .#.#. #...# #...# .....",  // X
    "#...# #...# .#.#. ..#.. ..#.. ..#.. ..#.. .....",  // Y
    "##### ....# ...#. ..#.. .#... #.... ##### .....",  // Z
    ".###. .#... .#... .#... .#... .#... .###. .....",  // [
    "..... #.... .#... ..#.. ...#. ....# ..... .....",  // backslash
    ".###. ...#. ...#. ...#. ...#. ...#. .###. .....",  // ]
    "..#.. .#.#. #...# ..... ..... ..... ..... .....",  // ^
    "..... ..... ..... ..... ..... ..... ##### .....",  // _
    ".#... ..#.. ..... ..... ..... ..... ..... .....",  // `
    "..... ..... .###. ....# .#### #...# .#### .....",  // a
    "#.... #.... #.##. ##..# #...# #...# ####. .....",  // b
    "..... ..... .###. #.... #.... #...# .###. .....",  // c
    "....# ....# .##.# #..## #...# #...# .#### .....",  // d
    "..... ..... .###. #...# ##### #.... .###. .....",  // e
    "..##. .#..# .#... ###.. .#... .#... .#... .....",  // f
    "..... ..... .#### #...# #...# .#### ....# .###.",  // g
    "#.... #.... #.##. ##..# #...# #...# #...# .....",  // h
    "..#.. ..... .##.. ..#.. ..#.. ..#.. .###. .....",  // i
    "...#. ..... ..##. ...#. ...#. ...#. #..#. .##..",  // j
    "#.... #.... #..#. #.#.. ##... #.#.. #..#. .....",  // k
    ".##.. ..#.. ..#.. ..#.. ..#.. ..#.. .###. .....",  // l
    "..... ..... ##.#. #.#.# #.#.# #.#.# #.#.# .....",  // m
    "..... ..... #.##. ##..# #...# #...# #...# .....",  // n
    "..... ..... .###. #...# #...# #...# .###. .....",  // o
    "..... ..... ####. #...# #...# ####. #.... #....",  // p
    "..... ..... .#### #...# #...# .#### ....# ....#",  // q
    "..... ..... #.##. ##..# #.... #.... #.... .....",  // r
    "..... ..... .###. #.... .###. ....# ####. .....",  // s
    ".#... .#... ###.. .#... .#... .#..# ..##. .....",  // t
    "..... ..... #...# #...# #...# #..## .##.# .....",  // u
    "..... ..... #...# #...# #...# .#.#. ..#.. .....",  // v
    "..... ..... #...# #...# #.#.# #.#.# .#.#. .....",  // w
    "..... ..... #...# .#.#. ..#.. .#.#. #...# .....",  // x
    "..... ..... #...# #...# #...# .#### ....# .###.",  // y
    "..... ..... ##### ...#. ..#.. .#... ##### .....",  // z
    "...#. ..#.. ..#.. .#... ..#.. ..#.. ...#. .....",  // {
    "..#.. ..#.. ..#.. ..#.. ..#.. ..#.. ..#.. .....",  // |
    ".#... ..#.. ..#.. ...#. ..#.. ..#.. .#... .....",  // }
    "..... ..... .#... #.#.# ...#. ..... ..... .....",  // ~
};

// Guardian of the Globe: a minimal menu. The other commands (look, scale, sharp_2d, keys, change_keys) still exist in the code
// but are not listed, so the window never gets them from the menu. Keys: edit keys.ini.
constexpr int kEntries = 10;
constexpr Command kCommands[kEntries] = {Command::resume, Command::save, Command::load, Command::look, Command::scale, Command::sharp_2d, Command::fullscreen, Command::volume, Command::change_keys, Command::quit};
// the program's key for the same thing, shown dim at the right end of the entry
constexpr const char *kKeys[kEntries] = {"F1", "F5", "F8", "F2", "", "", "F11", "F3/F4", "", ""};
constexpr int kVisibleRows = 11;  // lines of the keys page shown at once; the page scrolls
constexpr int kKeysPageChars = 58;

constexpr std::uint32_t rgba(int r, int g, int b, int a) {
    return static_cast<std::uint32_t>(r) | static_cast<std::uint32_t>(g) << 8 | static_cast<std::uint32_t>(b) << 16 | static_cast<std::uint32_t>(a) << 24;
}
// black and green, like the app
constexpr std::uint32_t kPanel = rgba(5, 11, 7, 225), kFrame = rgba(60, 170, 70, 255), kTitle = rgba(120, 235, 50, 255),
                        kText = rgba(222, 245, 216, 255), kBar = rgba(120, 235, 50, 245), kBarText = rgba(5, 16, 6, 255),
                        kDim = rgba(118, 160, 120, 255), kBarDim = rgba(28, 82, 26, 255);

struct Canvas {
    Picture &p;
    void fill(int x, int y, int w, int h, std::uint32_t color) {
        const int x0 = std::max(0, x), y0 = std::max(0, y), x1 = std::min(p.width, x + w), y1 = std::min(p.height, y + h);
        for (int j = y0; j < y1; ++j) std::fill(p.rgba.begin() + j * p.width + x0, p.rgba.begin() + j * p.width + x1, color);
    }
    // one letter is 5 x 8 pixels of the font, each `s` x `s` screen pixels; a letter is 6 font pixels wide with its gap
    void text(int x, int y, int s, const std::string &line, std::uint32_t color) {
        for (unsigned char c : line) {
            const char *glyph = kFont[(c >= 32 && c <= 126 ? c : '?') - 32];
            for (int row = 0; row < 8; ++row)
                for (int col = 0; col < 5; ++col)
                    if (glyph[row * 6 + col] == '#') fill(x + col * s, y + row * s, s, s, color);
            x += 6 * s;
        }
    }
};

std::string entry_text(int i, const Values &v, bool quit_armed) {
    switch (kCommands[i]) {
    case Command::resume: return "Resume";
    case Command::save: return "Quick save";
    case Command::load: return "Quick load";
    case Command::look: return v.scale_now >= 3 ? std::string("Picture Look: Not Available") : "Picture look:  < " + v.look + " >";
    case Command::scale: {
        const char *label = v.scale_next == 1 ? "1x (480p)" : v.scale_next == 2 ? "2x (720p)" : v.scale_next == 3 ? "3x (1080p)" : "4x (4K)";
        return std::string("Resolution:  < ") + label + " >";
    }
    case Command::sharp_2d: {
        static const char *const kNames[] = {"soft", "sharp", "sharpest"};
        const auto name = [](int n) { return kNames[n >= 0 && n <= 2 ? n : 1]; };
        if (v.sharp_locked) return std::string("Text and menus: ") + name(v.sharp_now) + " (set by PS2_SHARP_2D)";
        return std::string("Text and menus:  < ") + name(v.sharp_next) + " >" + (v.sharp_next != v.sharp_now ? "  at the next start" : "");
    }
    case Command::fullscreen: return std::string("Full screen: ") + (v.fullscreen ? "on" : "off");
    case Command::volume: return v.muted ? std::string("Volume:  < muted >") : "Volume:  < " + std::to_string(v.volume) + "% >";
    case Command::keys: return "Show keys";
    case Command::change_keys: return "Change keys";
    case Command::quit: return "Back to Menu";
    default: return "";
    }
}

}  // namespace

int Menu::count() const { return page_ == Page::keys ? key_rows_ + 2 : page_ == Page::pick ? 3 : page_ == Page::pause ? 4 : kEntries; }

void Menu::fit() {
    const int shown = std::min(key_rows_, kVisibleRows);
    if (selected_ < key_rows_) {
        if (selected_ < top_) top_ = selected_;
        if (selected_ >= top_ + shown) top_ = selected_ - shown + 1;
    }
    top_ = std::clamp(top_, 0, std::max(0, key_rows_ - shown));
}

bool Menu::back() {
    if (page_ == Page::confirm) {
        page_ = Page::pause;
        selected_ = 2;
        return true;
    }
    if (page_ == Page::pick) {
        page_ = Page::main;
        selected_ = main_selected_;
        return true;
    }
    if (page_ == Page::main) {
        page_ = Page::pause;
        selected_ = 3;
        quit_armed_ = false;
        return true;
    }
    if (page_ != Page::keys) return false;
    page_ = Page::pick;
    selected_ = pad_ ? 1 : 0;
    capturing_ = false;
    defaults_armed_ = false;
    return true;
}

void Menu::open() {
    open_ = true;
    pad_ = false;
    quit_armed_ = false;
    page_ = Page::pause;
    capturing_ = false;
    defaults_armed_ = false;
    top_ = 0;
    selected_ = 0;  // always starts on Resume, so a second press of the key that opened it gives the game back
}

void Menu::move(int delta) {
    if (page_ == Page::confirm || page_ == Page::loading) return;
    quit_armed_ = false;
    defaults_armed_ = false;
    const int n = count();
    selected_ = (selected_ + delta % n + n) % n;
    if (page_ == Page::keys) fit();
}

Command Menu::choose() {
    if (page_ == Page::loading) return Command::none;
    if (page_ == Page::confirm) {
        if (selected_ == 3) {
            back();
            return Command::none;
        }
        to_map_ = true;
        page_ = Page::loading;
        return Command::return_to_map;
    }
    if (page_ == Page::pause) {
        if (selected_ == 0) return Command::keep_playing;
        if (selected_ == 1) {
            to_map_ = false;
            page_ = Page::loading;
            return Command::combo_list;
        }
        if (selected_ == 2) {
            page_ = Page::confirm;
            selected_ = 4;  // Enter / Cross: Yes
            return Command::none;
        }
        page_ = Page::main;  // Options: our options page
        selected_ = 0;
        top_ = 0;
        return Command::open_options;
    }
    if (page_ == Page::pick) {
        if (selected_ == 2) {
            back();
            return Command::none;
        }
        pad_ = selected_ == 1;
        page_ = Page::keys;
        selected_ = 0;
        top_ = 0;
        capturing_ = false;
        defaults_armed_ = false;
        return Command::change_keys;
    }
    if (page_ == Page::keys) {
        if (selected_ < key_rows_) {
            capturing_ = true;
            return Command::key_edit;
        }
        if (selected_ == key_rows_) {
            if (!defaults_armed_) {
                defaults_armed_ = true;  // asks once
                return Command::none;
            }
            defaults_armed_ = false;
            return Command::key_defaults;
        }
        back();
        return Command::none;
    }
    const Command c = kCommands[selected_];
    if (c == Command::change_keys) {
        main_selected_ = selected_;
        page_ = Page::pick;
        selected_ = 0;
        top_ = 0;
        capturing_ = false;
        defaults_armed_ = false;
        return c;
    }
    if (c == Command::quit) {  // "Back to Menu": back to the Game Paused page
        page_ = Page::pause;
        selected_ = 3;
        quit_armed_ = false;
        return Command::none;
    }
    if (c != Command::quit) return c;
    if (quit_armed_) return c;
    quit_armed_ = true;  // asks once
    return Command::none;
}

Command Menu::side() const {
    if (page_ == Page::pause) return Command::none;
    if (page_ == Page::keys) return capturing_ ? Command::none : Command::key_tab;
    const Command c = kCommands[selected_];
    return c == Command::look || c == Command::scale || c == Command::sharp_2d || c == Command::fullscreen || c == Command::volume ? c : Command::none;
}

bool Menu::select_at(int x, int y) {
    if (page_ == Page::keys) {
        if (capturing_ || entry_h_ <= 0 || x < entry_x_ || x >= entry_x_ + entry_w_) return false;
        int now = -1;
        if (y >= rows_y_ && y < rows_y_ + keys_shown_ * entry_h_) now = top_ + (y - rows_y_) / entry_h_;
        else if (y >= footer_y_ && y < footer_y_ + 2 * entry_h_) now = key_rows_ + (y - footer_y_) / entry_h_;
        if (now < 0) return false;
        if (now != selected_) defaults_armed_ = false;
        selected_ = now;
        return true;
    }
    if (page_ == Page::loading) return false;
    if (back_gap_ > 0 && y >= back_from_) {
        if (y < back_from_ + back_gap_) return false;
        y -= back_gap_;
    }
    if (page_ == Page::confirm && (entry_h_ <= 0 || y < entry_y_ + 3 * entry_h_)) return false;
    const int lim = page_ == Page::confirm ? 5 : page_ == Page::pick ? 3 : page_ == Page::pause ? 4 : kEntries;
    if (entry_h_ <= 0 || x < entry_x_ || x >= entry_x_ + entry_w_ || y < entry_y_ || y >= entry_y_ + lim * entry_h_) return false;
    const int now = (y - entry_y_) / entry_h_;
    if (now != selected_) quit_armed_ = false;
    selected_ = now;
    return true;
}

void Menu::draw_keys(int window_width, int window_height, const Values &values, Picture &out) {
    const std::string kTitleText = pad_ ? std::string("Controller - the game waits  (Left/Right: keyboard)") : std::string("Keyboard - the game waits  (Left/Right: controller)"), kHint = pad_ ? std::string("Enter: change, then press a pad button   Esc: back") : std::string("Enter / click: change a key     Esc / Circle: back"), kHintUnused = "Enter / click: change a key     Esc / Circle: back",
                             kFixed = "Not usable: F1-F6 F8 F9 F11 (the program's)", kCapture = "Press a key or mouse button... (Esc: cancel)";
    key_rows_ = static_cast<int>(values.key_rows.size());
    fit();
    const int n = key_rows_, shown = std::min(n, kVisibleRows);
    keys_shown_ = shown;
    const int pad = 8, bar_h = 12, bar_pad = 5, label_chars = 18, keys_chars = 30;
    const int units_w = 2 * pad + 2 * bar_pad + kKeysPageChars * 6;
    const int units_h = pad + 8 + 12 + shown * bar_h + 3 + 2 * bar_h + 11 + 12 + 12 + 8 + pad;
    const int s = std::clamp(std::min(window_height * 4 / 5 / units_h, window_width * 23 / 25 / units_w), 1, 6);
    out.width = units_w * s;
    out.height = units_h * s;
    out.x = std::max(0, (window_width - out.width) / 2);
    out.y = std::max(0, (window_height - out.height) / 2);
    out.rgba.assign(static_cast<std::size_t>(out.width) * out.height, kPanel);
    Canvas c{out};
    const int frame = std::max(1, s / 2);
    c.fill(0, 0, out.width, frame, kFrame);
    c.fill(0, out.height - frame, out.width, frame, kFrame);
    c.fill(0, 0, frame, out.height, kFrame);
    c.fill(out.width - frame, 0, frame, out.height, kFrame);
    const auto fit_text = [](const std::string &t, std::size_t max) { return t.size() <= max ? t : t.substr(0, max - 3) + "..."; };
    const int text_x = (pad + bar_pad) * s, inner_w = out.width - 2 * pad * s;
    int y = pad * s;
    c.text(text_x, y, s, kTitleText, kTitle);
    if (n > shown) {
        const std::string where = std::to_string(top_ + 1) + "-" + std::to_string(top_ + shown) + " of " + std::to_string(n);
        c.text(out.width - text_x - static_cast<int>(where.size()) * 6 * s + s, y, s, where, kDim);
    }
    y += 8 * s + 6 * s;
    c.fill(pad * s, y, inner_w, std::max(1, s / 2), kFrame);
    y += 6 * s;
    entry_x_ = out.x + pad * s;
    entry_w_ = inner_w;
    entry_h_ = bar_h * s;
    rows_y_ = out.y + y;
    const auto line = [&](int index, const std::string &left, const std::string &right) {
        const bool lit = index == selected_;
        if (lit) c.fill(pad * s, y, inner_w, bar_h * s, kBar);
        const std::uint32_t color = lit ? kBarText : kText;
        c.text(text_x, y + 2 * s, s, left, color);
        if (!right.empty()) c.text(text_x + (label_chars + 1) * 6 * s, y + 2 * s, s, fit_text(right, keys_chars), color);
        y += bar_h * s;
    };
    for (int r = 0; r < shown; ++r) {
        const int index = top_ + r;
        const Values::KeyRow &row = values.key_rows[index];
        if (index == selected_ && capturing_) line(index, pad_ ? std::string("Press a pad button for ") + row.label + "... (Esc: cancel)" : kCapture, "");
        else line(index, row.label, row.keys);
    }
    y += 3 * s;
    footer_y_ = out.y + y;
    line(n, defaults_armed_ ? "Really put back the default keys?  Enter / Cross again" : "Put back the default keys", "");
    line(n + 1, "Back", "");
    y += 5 * s;
    c.fill(pad * s, y, inner_w, std::max(1, s / 2), kFrame);
    y += 6 * s;
    c.text(text_x, y, s, fit_text(values.key_note, kKeysPageChars), kTitle);
    y += 12 * s;
    c.text(text_x, y, s, kHint, kDim);
    y += 12 * s;
    c.text(text_x, y, s, pad_ ? std::string("Usable: A B X Y LB RB (sticks stay L3 / R3)") : kFixed, kDim);
}

void Menu::draw_pick(int window_width, int window_height, Picture &out) {
    static const char *const kRows[3] = {"Keyboard and mouse", "Controller (gamepad)", "Back"};
    static const std::string kTitleText = "Change buttons - the game waits", kHint = "Enter: open     Esc / Circle: back";
    const int pad = 8, bar_h = 14, bar_pad = 5, chars = 34;
    const int units_w = 2 * pad + 2 * bar_pad + chars * 6;
    const int units_h = pad + 8 + 12 + 3 * bar_h + 11 + 8 + pad;
    const int s = std::clamp(std::min(window_height * 4 / 5 / units_h, window_width * 23 / 25 / units_w), 1, 6);
    out.width = units_w * s;
    out.height = units_h * s;
    out.x = std::max(0, (window_width - out.width) / 2);
    out.y = std::max(0, (window_height - out.height) / 2);
    out.rgba.assign(static_cast<std::size_t>(out.width) * out.height, kPanel);
    Canvas c{out};
    const int frame = std::max(1, s / 2);
    c.fill(0, 0, out.width, frame, kFrame);
    c.fill(0, out.height - frame, out.width, frame, kFrame);
    c.fill(0, 0, frame, out.height, kFrame);
    c.fill(out.width - frame, 0, frame, out.height, kFrame);
    int y = pad * s;
    c.text((pad + bar_pad) * s, y, s, kTitleText, kTitle);
    y += 8 * s + 6 * s;
    c.fill(pad * s, y, out.width - 2 * pad * s, std::max(1, s / 2), kFrame);
    y += 6 * s;
    entry_x_ = out.x + pad * s;
    entry_y_ = out.y + y;
    entry_w_ = out.width - 2 * pad * s;
    entry_h_ = bar_h * s;
    for (int i = 0; i < 3; ++i) {
        const bool lit = i == selected_;
        if (lit) c.fill(pad * s, y, out.width - 2 * pad * s, bar_h * s, kBar);
        c.text((pad + bar_pad) * s, y + 3 * s, s, kRows[i], lit ? kBarText : kText);
        y += bar_h * s;
    }
    y += 5 * s;
    c.fill(pad * s, y, out.width - 2 * pad * s, std::max(1, s / 2), kFrame);
    y += 6 * s;
    c.text((pad + bar_pad) * s, y, s, kHint, kDim);
}

// Guardian of the Globe: our pause menu and options page drawn like the game's pause menu (v18). The pause page opens and closes like the native
// one: the frame slides in from the left as a thin strip, unwraps vertically, then the rows appear and the title fades in (1.5 s).
// The frame follows the native one: double-line edges, at each corner a wide diagonal plate, black slots, a thin inner line, a notch.
// Text uses a fractional scale of our pixel font, so sizes can be tuned in small steps.
void Menu::draw_main(int window_width, int window_height, const Values &values, Picture &out) {
    // the loading page keeps the box of the page that asked for it
    const bool pause_page = page_ == Page::pause || (page_ == Page::loading && !to_map_);
    static const std::string kSelectText = "Select", kBackText = "Back";
    static const char *const kPauseRows[4] = {"Keep Playing", "Combo List", "Return to Map", "Options"};
    const bool keys_page = page_ == Page::keys, pick_page = page_ == Page::pick;
    if (keys_page) {
        key_rows_ = static_cast<int>(values.key_rows.size());
        fit();
    }
    const int shown = keys_page ? std::min(key_rows_, kVisibleRows) : 0;
    const bool loading = page_ == Page::loading, confirm = page_ == Page::confirm || (loading && to_map_);
    const std::string title_text = confirm ? "Return to Map" : pause_page ? "Game Paused" : pick_page ? "Change Keys" : keys_page ? (pad_ ? "Controller Keys" : "Keyboard Keys") : "Options";
    constexpr std::uint32_t kYellow = rgba(255, 232, 40, 255), kWhite = rgba(250, 250, 250, 255), kBlack = rgba(0, 0, 0, 255),
                            kShade = rgba(0, 0, 0, 125), kGreen = rgba(80, 215, 40, 255), kLime = rgba(205, 240, 50, 255),
                            kPlate = rgba(120, 235, 40, 255), kBlue = rgba(66, 78, 118, 255), kBlueLight = rgba(170, 190, 255, 255),
                            kRedLetter = rgba(235, 60, 60, 255);
    const int ms = values.open_ms;
    const bool outro = pause_page && values.close_ms >= 0;  // closing: the frame wraps (0-350 ms) and slides out to the left (350-700 ms)
    const bool intro = pause_page && ms < 700 && !outro;  // opening: the frame slides in (0-350 ms) and unwraps (350-700 ms)
    const float title_fade = pause_page ? std::clamp((ms - 700) / 1500.0f, 0.0f, 1.0f) : 1.0f;
    const int fade = static_cast<int>(title_fade * 255.0f);
    const std::uint32_t kTitleWhite = rgba(250, 250, 250, fade), kTitleBlack = rgba(0, 0, 0, fade);
    const int n = pause_page ? 4 : confirm ? 5 : loading ? 3 : pick_page ? 3 : keys_page ? shown + 2 : kEntries;
    std::vector<std::string> lines(static_cast<std::size_t>(n));
    std::size_t chars = title_text.size();
    for (int i = 0; i < n; ++i) {
        static const char *const kAsk[5] = {"Are you SURE you want to return to the", "map and lose your progress in the", "level?", "No", "Yes"};
        if (confirm) lines[i] = kAsk[i];
        else if (pause_page) lines[i] = kPauseRows[i];
        else if (pick_page) lines[i] = i == 0 ? "Keyboard and Mouse" : i == 1 ? "Controller" : "Back";
        else if (!keys_page) lines[i] = entry_text(i, values, quit_armed_);
        else if (i == shown) lines[i] = defaults_armed_ ? "Really put back defaults?" : "Put Back Defaults";
        else if (i > shown) lines[i] = "Back";
        else {
            const Values::KeyRow &row = values.key_rows[static_cast<std::size_t>(top_ + i)];
            lines[i] = capturing_ && top_ + i == selected_ ? "Press for " + row.label + "..." : row.label + ":  " + row.keys;
            if (lines[i].size() > 36) lines[i] = lines[i].substr(0, 33) + "...";
        }
        chars = std::max(chars, lines[i].size() + 2);
    }
    const int rows_u = pause_page ? 22 : keys_page ? 11 : 19, head_u = pause_page ? 20 : 16, foot_u = pause_page ? 6 : keys_page ? 16 : 10, top_u = 6;
    const int frame_u = head_u + n * rows_u + foot_u;
    // the small pages keep the options page's size, so their rows are as close as its rows
    const int units_h = top_u + (pause_page || keys_page ? frame_u : head_u + std::max(n, static_cast<int>(kEntries)) * rows_u + foot_u) + 20;
    int s = std::clamp(window_height * (pause_page ? 64 : 92) / 100 / units_h, 1, 6);
    float tf = 1.0f, shrink = 1.0f;
    int needed = 0;
    for (;; --s, shrink *= 0.92f) {
        // the pause page's text is sized by the window height (twice what v8 had); the options page by the frame unit
        tf = std::max(1.0f, (static_cast<float>(window_height) * 0.0056f - 1.0f) * shrink);  // the same text size on every screen
        if (keys_page) tf = std::max(1.0f, std::min(tf, static_cast<float>(rows_u * s) * 0.68f / 8.0f));
        needed = static_cast<int>(static_cast<float>(chars) * 6.0f * tf * (page_ == Page::confirm || (page_ == Page::loading && to_map_) ? 1.0f : 1.2f)) + 28 * s;
        if (needed <= window_width * 95 / 100 || s <= 1) break;
    }
    const float title_f = tf * 1.25f, sel_f = tf * 1.15f;
    const int u = std::max(1, static_cast<int>(static_cast<float>(window_height) * 0.0034f + 0.5f));  // the same border on both pages
    const int cut = 3 * u, reach = cut + 16 * u, R = 10 * u;  // R: the radius of the shadow around the box
    const int full_w = std::min(window_width * 95 / 100, std::max(needed, window_width * 76 / 100)) - 20;  // 20 px narrower
    // half of the former gap between two lines, and half of the former gap between the title and the first row
    const int gu = std::max(1, u * 3 / 2), band = 2 * u + 3 * gu;
    const int th = static_cast<int>(8.0f * tf);
    const int old_pitch = rows_u * s, old_head = head_u * s;
    // the pause page's lines are closer together (half of the former gap); the box keeps its size and the freed space is its bottom margin
    const int row_px = pause_page ? th + std::max(th / 4, (old_pitch - th) / 2) : old_pitch;
    const int title_bottom = band / 2 + static_cast<int>(4.0f * title_f);
    const int head_px = title_bottom + std::max(th / 4, (old_head - title_bottom) / 2) + (confirm ? row_px / 2 : 0);  // the first row is closer to the title
    const int back_row = confirm ? 3 : pause_page ? -1 : pick_page ? 2 : n - 1;
    const int back_gap = back_row < 0 ? 0 : std::max(row_px - th, row_px / 3) + (confirm ? 0 : 3);
    const bool slow_note = !pause_page && !confirm && !loading && !pick_page && !keys_page && values.scale_next > 1;
    const float note_f = std::max(1.0f, tf * 0.7f);
    const int note_px = slow_note ? static_cast<int>(8.0f * note_f) + 4 * u + 5 : 0;
    const int box_h = note_px + old_head + n * old_pitch + foot_u * s + back_gap - (pause_page ? 5 : 0) + (confirm ? row_px : pick_page ? 6 : keys_page ? (pad_ ? -10 : -5) : 0);  // 5 px lower
    const int foot_px = box_h - head_px - n * row_px;
    const int fy = std::max(top_u * s, R + 2), fh = box_h;
    int fw = full_w, fx = R, fyA = fy, fhA = fh;
    if (intro || outro) {
        const auto ease = [](float t) {
            t = std::clamp(t, 0.0f, 1.0f);
            return t * t * (3.0f - 2.0f * t);
        };
        const int compact_h = std::max(2 * reach + 8 * u, fh * 28 / 100);
        const int rest_x = window_width / 2 - fw / 2;
        const int cm = outro ? values.close_ms : 0;
        const float wrap = outro ? 1.0f - ease(cm / 350.0f) : ease((ms - 350) / 350.0f);
        fhA = compact_h + static_cast<int>(static_cast<float>(fh - compact_h) * wrap);
        fyA = fy + fh / 2 - fhA / 2;
        if (outro) fx = cm < 350 ? rest_x : rest_x - static_cast<int>(static_cast<float>(rest_x + fw) * ease((cm - 350) / 350.0f));
        else fx = ms < 350 ? -fw + static_cast<int>(static_cast<float>(rest_x + fw) * ease(ms / 350.0f)) : rest_x;
        out.width = window_width;
        out.x = 0;
    } else {
        out.width = full_w + 2 * R;  // room for the shadow all around the box
        out.x = (window_width - full_w) / 2 - R;
    }
    out.height = fy + fh + static_cast<int>(static_cast<float>(window_height) * 0.14f);
    out.y = pause_page ? window_height * 44 / 100 - (fy + fh / 2) : (window_height - out.height) / 2;
    out.y = std::max(0, std::min(out.y, window_height - out.height));
    out.rgba.assign(static_cast<std::size_t>(out.width) * out.height, 0u);
    Canvas c{out};
    const auto put = [&](int x, int y, std::uint32_t color) {
        if (x >= 0 && y >= 0 && x < out.width && y < out.height) out.rgba[static_cast<std::size_t>(y) * out.width + x] = color;
    };
    const int mid = fx + fw / 2;
    // a soft shadow all around the box (no offset): its alpha falls off smoothly with the distance from the rounded box
    const auto shadow_a = [&](int px, int py) -> int {
        const float cr = static_cast<float>(cut + 2 * u);
        const float hx = static_cast<float>(fw) * 0.5f - cr, hy = static_cast<float>(fhA) * 0.5f - cr;
        const float qx = std::max(std::fabs(static_cast<float>(px) + 0.5f - (static_cast<float>(fx) + static_cast<float>(fw) * 0.5f)) - hx, 0.0f);
        const float qy = std::max(std::fabs(static_cast<float>(py) + 0.5f - (static_cast<float>(fyA) + static_cast<float>(fhA) * 0.5f)) - hy, 0.0f);
        const float dist = std::sqrt(qx * qx + qy * qy) - cr;
        if (dist >= static_cast<float>(R)) return 0;
        const float t = 1.0f - std::max(dist, 0.0f) / static_cast<float>(R);
        return static_cast<int>(150.0f * t * t);
    };
    for (int py = fyA - R; py < fyA + fhA + R; ++py) {
        for (int px = fx - R; px < fx + fw + R; ++px) {
            if (px >= fx && px < fx + fw && py >= fyA && py < fyA + fhA) continue;
            const int a = shadow_a(px, py);
            if (a > 0) put(px, py, rgba(0, 0, 0, a));
        }
    }
    c.fill(fx, fyA, fw, fhA, values.cover ? rgba(8, 14, 10, 255) : kShade);  // opaque while the game drives its own menu behind us
    const auto ring = [&](int inset, int thick, std::uint32_t color) {
        c.fill(fx + inset, fyA + inset, fw - 2 * inset, thick, color);
        c.fill(fx + inset, fyA + fhA - inset - thick, fw - 2 * inset, thick, color);
        c.fill(fx + inset, fyA + inset, thick, fhA - 2 * inset, color);
        c.fill(fx + fw - inset - thick, fyA + inset, thick, fhA - 2 * inset, color);
    };
    const int o = u, g = std::max(1, u * 3 / 2), k = std::max(1, u * 3 / 2);
    ring(0, o, kBlack);
    ring(o, g, kGreen);
    ring(o + g, k, kBlack);
    ring(o + g + k, g, kGreen);
    ring(o + 2 * g + k, o, kBlack);
    const auto corner = [&](int sx, int sy) {
        const int cx0 = sx > 0 ? fx : fx + fw - 1, cy0 = sy > 0 ? fyA : fyA + fhA - 1;
        // the plate's bands along the diagonal; false: beyond the plate (the pixel keeps what is there)
        const auto band = [&](float e, int sh, std::uint32_t &color) -> bool {
            const float fu = static_cast<float>(u);
            if (e < 0.0f) color = rgba(0, 0, 0, sh);  // outside the cut corner: the shadow
            else if (e < fu) color = kBlack;
            else if (e < 2.0f * fu) color = kLime;
            else if (e < 4.0f * fu) color = kBlack;
            else if (e < 10.0f * fu) color = kPlate;
            else if (e < 11.0f * fu) color = kBlack;
            else if (e < 12.5f * fu) color = kGreen;
            else if (e < 13.5f * fu) color = kBlack;
            else return false;
            return true;
        };
        for (int dy = 0; dy < reach; ++dy) {
            for (int dx = 0; dx < reach; ++dx) {
                const int px = cx0 + sx * dx, py = cy0 + sy * dy;
                if (px < 0 || py < 0 || px >= out.width || py >= out.height) continue;
                const std::size_t at = static_cast<std::size_t>(py) * out.width + px;
                const std::uint32_t under = out.rgba[at];
                const int sh = shadow_a(px, py);
                float sr = 0.0f, sg = 0.0f, sb = 0.0f, sa = 0.0f;
                bool any = false;
                for (int sj = 0; sj < 3; ++sj) {  // 3 x 3 sub-samples per pixel: smooth diagonal edges
                    for (int si = 0; si < 3; ++si) {
                        const float e = static_cast<float>(dx) + (static_cast<float>(si) + 0.5f) / 3.0f + static_cast<float>(dy) + (static_cast<float>(sj) + 0.5f) / 3.0f - static_cast<float>(cut);
                        std::uint32_t col = 0u;
                        if (band(e, sh, col)) any = true;
                        else col = under;
                        const float al = static_cast<float>(col >> 24);
                        sr += static_cast<float>(col & 255u) * al;
                        sg += static_cast<float>((col >> 8) & 255u) * al;
                        sb += static_cast<float>((col >> 16) & 255u) * al;
                        sa += al;
                    }
                }
                if (!any) continue;
                if (sa <= 0.0f) out.rgba[at] = 0u;
                else out.rgba[at] = rgba(static_cast<int>(sr / sa + 0.5f), static_cast<int>(sg / sa + 0.5f), static_cast<int>(sb / sa + 0.5f), static_cast<int>(sa / 9.0f + 0.5f));
            }
        }
        for (int a = 2 * u; a < 6 * u; ++a) {
            for (int b = cut + 5 * u; b < cut + 13 * u; ++b) {
                put(cx0 + sx * a, cy0 + sy * b, kBlack);
                put(cx0 + sx * b, cy0 + sy * a, kBlack);
            }
        }
    };
    corner(1, 1);
    corner(-1, 1);
    corner(1, -1);
    corner(-1, -1);
    entry_x_ = out.x + fx + 12 * s;
    entry_w_ = fw - 24 * s;
    entry_y_ = out.y + fy + head_px;
    entry_h_ = row_px;
    back_gap_ = back_gap;
    back_from_ = entry_y_ + back_row * row_px;
    if (keys_page) {
        keys_shown_ = shown;
        rows_y_ = entry_y_;
        footer_y_ = entry_y_ + shown * entry_h_;
    }
    if (intro || outro) return;  // the rows and the title come after the frame has unwrapped (and are gone while it closes)
    const auto ftext = [&](int x, int y, float f, const std::string &t, std::uint32_t color) {
        for (unsigned char ch : t) {
            const char *glyph = kFont[(ch >= 32 && ch <= 126 ? ch : '?') - 32];
            for (int row = 0; row < 8; ++row) {
                const int y0 = y + static_cast<int>(static_cast<float>(row) * f), y1 = y + static_cast<int>(static_cast<float>(row + 1) * f);
                for (int col = 0; col < 5; ++col) {
                    if (glyph[row * 6 + col] != '#') continue;
                    const int x0 = x + static_cast<int>(static_cast<float>(col) * f), x1 = x + static_cast<int>(static_cast<float>(col + 1) * f);
                    c.fill(x0, y0, std::max(1, x1 - x0), std::max(1, y1 - y0), color);
                }
            }
            x += static_cast<int>(6.0f * f);
        }
    };
    const auto text_w = [](const std::string &t, float f) { return static_cast<int>(t.size()) * static_cast<int>(6.0f * f) - static_cast<int>(f); };
    const auto ink = [&](int x, int y, float f, const std::string &t, std::uint32_t color, bool bold, std::uint32_t outline) {
        const int d = std::max(keys_page ? 2 : 1, static_cast<int>(f / 2.0f + 0.5f));  // the key pages' smaller text keeps the full outline
        // the drop shadow: well to the right and a little down (beyond the outline), with a one-pixel soft edge
        const int sx = d + std::max(3, static_cast<int>(f * 0.7f)), sy = d + std::max(2, static_cast<int>(f * 0.4f));
        const std::uint32_t soft = (outline & 0x00FFFFFFu) | (((outline >> 24) * 80u / 255u) << 24);
        const std::uint32_t shadow = (outline & 0x00FFFFFFu) | (((outline >> 24) * 215u / 255u) << 24);
        for (int by = -1; by <= 1; ++by) {
            for (int bx = -1; bx <= 1; ++bx) {
                if (!bx && !by) continue;
                ftext(x + sx + bx, y + sy + by, f, t, soft);
                if (bold) ftext(x + sx + bx + d, y + sy + by, f, t, soft);
            }
        }
        ftext(x + sx, y + sy, f, t, shadow);
        if (bold) ftext(x + sx + d, y + sy, f, t, shadow);
        const std::uint32_t halo = (outline & 0x00FFFFFFu) | (((outline >> 24) * 70u / 255u) << 24);  // the tiny blur
        for (int oy = -1; oy <= 1; ++oy) {
            for (int ox = -1; ox <= 1; ++ox) {
                if (!ox && !oy) continue;
                ftext(x + ox * (d + 1), y + oy * (d + 1), f, t, halo);
                if (bold) ftext(x + ox * (d + 1) + d, y + oy * (d + 1), f, t, halo);
            }
        }
        for (int oy = -1; oy <= 1; ++oy) {
            for (int ox = -1; ox <= 1; ++ox) {
                if (!ox && !oy) continue;
                ftext(x + ox * d, y + oy * d, f, t, outline);
                if (bold) ftext(x + ox * d + d, y + oy * d, f, t, outline);
            }
        }
        ftext(x, y, f, t, color);
        if (bold) ftext(x + d, y, f, t, color);
    };
    if (slow_note && kCommands[selected_] == Command::scale) {
        const std::string note = "Above Native may run slow";
        ink(mid - text_w(note, note_f) / 2, fy + fh - static_cast<int>(8.0f * note_f) - 6 * u - 5, note_f, note, rgba(120, 235, 50, 255), false, rgba(0, 0, 0, 255));
    }
    ink(mid - text_w(title_text, title_f) / 2, fy + (2 * o + 2 * g + k) / 2 - static_cast<int>(4.0f * title_f), title_f, title_text, kTitleWhite, true, kTitleBlack);
    if (confirm || loading) {
        const auto dot = [&](int cx, int cy, int rad, std::uint32_t color) {
            for (int yy = -rad; yy <= rad; ++yy)
                for (int xx = -rad; xx <= rad; ++xx)
                    if (xx * xx + yy * yy <= rad * rad) put(cx + xx, cy + yy, color);
        };
        if (loading) {  // eight dots running round
            const int cy = fy + fh / 2 + row_px / 4, ring = std::min(row_px, fh / 5), lead = (ms / 90) % 8;
            static const int kX[8] = {0, 7, 10, 7, 0, -7, -10, -7}, kY[8] = {-10, -7, 0, 7, 10, 7, 0, -7};
            for (int i = 0; i < 8; ++i) {
                const int age = (lead - i + 8) % 8;
                dot(mid + kX[i] * ring / 10, cy + kY[i] * ring / 10, std::max(2, row_px / 7), rgba(120, 235, 50, 255 - age * 30));
            }
            return;
        }
        for (int i = 0; i < 3; ++i)
            ink(mid - text_w(lines[i], tf) / 2, fy + head_px + i * row_px, tf, lines[i], kWhite, false, kBlack);
        const int r = std::max(6, row_px / 3), line_t = std::max(1, r / 6);
        for (int i = 3; i < 5; ++i) {
            const int cy = fy + head_px + i * row_px + back_gap + row_px / 2, cx = mid - 3 * r;
            dot(cx, cy, r + 2, kBlack);
            dot(cx, cy, r, kBlue);
            if (i == 4) {  // Cross
                for (int t = -r / 2; t <= r / 2; ++t) {
                    c.fill(cx + t - line_t / 2, cy + t - line_t / 2, line_t, line_t, kBlueLight);
                    c.fill(cx + t - line_t / 2, cy - t - line_t / 2, line_t, line_t, kBlueLight);
                }
            } else {  // a green triangle
                const int top = cy - r * 6 / 10, bottom = cy + r * 4 / 10, half = r * 55 / 100;
                for (int t = 0; t <= bottom - top; ++t) {
                    const int dx = half * t / std::max(1, bottom - top);
                    c.fill(cx - dx, top + t, line_t, line_t, kGreen);
                    c.fill(cx + dx, top + t, line_t, line_t, kGreen);
                }
                c.fill(cx - half, bottom, 2 * half + line_t, line_t, kGreen);
            }
            ink(cx + 2 * r, cy - static_cast<int>(4.0f * tf), tf, lines[i], kWhite, true, kBlack);
        }
        return;
    }
    arrow_lo_ = arrow_mid_ = 0;
    for (int i = 0; i < n; ++i) {
        const bool lit = keys_page ? (i < shown ? top_ + i == selected_ : i - shown == selected_ - key_rows_) : i == selected_;
        float f = tf;
        if (lit && text_w(lines[i], sel_f) <= fw - 28 * s) f = sel_f;
        const int ry = fy + head_px + i * row_px + (back_row >= 0 && i >= back_row ? back_gap : 0);
        const std::size_t open = lines[i].find('<'), close = lines[i].rfind('>');
        if (lit && !keys_page && open != std::string::npos && close != std::string::npos) {
            const int cell = static_cast<int>(6.0f * f), left = out.x + mid - text_w(lines[i], f) / 2;
            arrow_lo_ = left + (static_cast<int>(open) - 2) * cell;
            arrow_mid_ = left + static_cast<int>(open + close + 1) * cell / 2;
        }
        ink(mid - text_w(lines[i], f) / 2, ry + (row_px - static_cast<int>(8.0f * f)) / 2, f, lines[i], lit ? kYellow : kWhite, lit, kBlack);
    }
    // under the frame: the Cross button with "Select" (and, on the options page, the Circle button with "Back"); the same size on both pages
    const int r = static_cast<int>(static_cast<float>(window_height) * 0.0233f), gap = 2 * r;
    const int ol = std::max(1, r / 10), line_t = std::max(1, r / 7);
    const int item1 = 2 * r + r / 2 + text_w(kSelectText, title_f), item2 = 2 * r + r / 2 + text_w(kBackText, title_f);
    const int cy = fy + fh + static_cast<int>(static_cast<float>(window_height) * 0.045f) + (pause_page ? 10 : 0) + r;
    int x = mid - (pause_page ? item1 : item1 + gap + item2) / 2;
    const auto disc = [&](int cx, int cyy, int rad, std::uint32_t color) {
        for (int yy = -rad; yy <= rad; ++yy)
            for (int xx = -rad; xx <= rad; ++xx)
                if (xx * xx + yy * yy <= rad * rad) put(cx + xx, cyy + yy, color);
    };
    disc(x + r, cy, r + ol, kBlack);
    disc(x + r, cy, r, kBlue);
    for (int t = -r * 5 / 10; t <= r * 5 / 10; ++t) {
        c.fill(x + r + t - line_t / 2, cy + t - line_t / 2, line_t, line_t, kBlueLight);
        c.fill(x + r + t - line_t / 2, cy - t - line_t / 2, line_t, line_t, kBlueLight);
    }
    ink(x + 2 * r + r / 2, cy - static_cast<int>(4.0f * title_f), title_f, kSelectText, kWhite, true, kBlack);
    if (!pause_page) {
        x += item1 + gap;
        disc(x + r, cy, r + ol, kBlack);
        disc(x + r, cy, r, kBlue);
        disc(x + r, cy, r * 6 / 10, kRedLetter);
        disc(x + r, cy, r * 6 / 10 - line_t, kBlue);
        ink(x + 2 * r + r / 2, cy - static_cast<int>(4.0f * title_f), title_f, kBackText, kWhite, true, kBlack);
    }
    if (pause_page) {
        // a small credit near the lower-right corner: a green bullet that breathes slowly and steady soft green letters;
        // a thin black outline that fades outwards keeps it readable on any scene
        const float tsec = static_cast<float>(ms) / 1000.0f;
        const float cf = std::max(1.0f, tf * 0.36f);
        const std::string credit = "by EliasM108";
        const int cw = text_w(credit, cf), chh = static_cast<int>(8.0f * cf);
        const int br = std::max(2, static_cast<int>(cf * 1.1f));
        const int tx = fx + fw - 12 * u - cw, ty = fy + fh - 7 * u - chh - 3;
        const int step = static_cast<int>(6.0f * cf);
        const float pulse = 0.5f + 0.5f * std::sin(tsec * 2.0f);
        const int ba = static_cast<int>(90.0f + 140.0f * pulse);
        const int bcx = tx - 2 * br - 2, bcy = ty + chh / 2 - 1;
        disc(bcx, bcy, br + 1, rgba(0, 0, 0, ba / 3));
        disc(bcx, bcy, br, rgba(120, 235, 50, ba));
        // the outline: a faint outer ring first, then a stronger inner ring (the fade)
        for (int ring = 2; ring >= 1; --ring) {
            const int oa = ring == 1 ? 200 : 70;
            for (std::size_t i = 0; i < credit.size(); ++i) {
                const std::string one(1, credit[i]);
                for (int oy = -1; oy <= 1; ++oy)
                    for (int ox = -1; ox <= 1; ++ox)
                        if (ox || oy) ftext(tx + static_cast<int>(i) * step + ox * ring, ty + oy * ring, cf, one, rgba(0, 0, 0, oa));
            }
        }
        // the letters: a steady soft green (shown together with the rows, no fade-in)
        for (std::size_t i = 0; i < credit.size(); ++i)
            ftext(tx + static_cast<int>(i) * step, ty, cf, std::string(1, credit[i]), rgba(125, 215, 105, 240));
    }
}

void Menu::draw(int window_width, int window_height, const Values &values, Picture &out) {
    draw_main(window_width, window_height, values, out);
    return;
    static const std::string kTitleText = "GUARDIAN OF THE GLOBE - paused", kHint = "Enter: OK  Esc: back  F3/F4/F6: sound";
    std::string lines[kEntries];
    std::size_t chars = std::max(kTitleText.size(), kHint.size());
    for (int i = 0; i < kEntries; ++i) {
        lines[i] = entry_text(i, values, quit_armed_);
        chars = std::max(chars, lines[i].size() + 5);  // room for the dim key at the right end
    }
    // everything in font pixels first; one font pixel is `s` window pixels, as big as fits in about 80 % of the window
    const int pad = 8, bar_h = 14, bar_pad = 5;
    const int units_w = 2 * pad + 2 * bar_pad + static_cast<int>(chars) * 6;
    const int units_h = pad + 8 + 12 + kEntries * bar_h + 11 + 8 + pad;
    const int s = std::clamp(std::min(window_height * 4 / 5 / units_h, window_width * 23 / 25 / units_w), 1, 6);
    out.width = units_w * s;
    out.height = units_h * s;
    out.x = std::max(0, (window_width - out.width) / 2);
    out.y = std::max(0, (window_height - out.height) / 2);
    out.rgba.assign(static_cast<std::size_t>(out.width) * out.height, kPanel);
    Canvas c{out};
    const int frame = std::max(1, s / 2);
    c.fill(0, 0, out.width, frame, kFrame);
    c.fill(0, out.height - frame, out.width, frame, kFrame);
    c.fill(0, 0, frame, out.height, kFrame);
    c.fill(out.width - frame, 0, frame, out.height, kFrame);
    int y = pad * s;
    c.text((pad + bar_pad) * s, y, s, kTitleText, kTitle);
    y += 8 * s + 6 * s;
    c.fill(pad * s, y, out.width - 2 * pad * s, std::max(1, s / 2), kFrame);
    y += 6 * s;
    entry_x_ = out.x + pad * s;
    entry_y_ = out.y + y;
    entry_w_ = out.width - 2 * pad * s;
    entry_h_ = bar_h * s;
    for (int i = 0; i < kEntries; ++i) {
        const bool lit = i == selected_;
        if (lit) c.fill(pad * s, y, out.width - 2 * pad * s, bar_h * s, kBar);
        c.text((pad + bar_pad) * s, y + 3 * s, s, lines[i], lit ? kBarText : kText);
        const std::string key = kKeys[i];
        c.text(out.width - (pad + bar_pad) * s - static_cast<int>(key.size()) * 6 * s + s, y + 3 * s, s, key, lit ? kBarDim : kDim);
        y += bar_h * s;
    }
    y += 5 * s;
    c.fill(pad * s, y, out.width - 2 * pad * s, std::max(1, s / 2), kFrame);
    y += 6 * s;
    c.text((pad + bar_pad) * s, y, s, kHint, kDim);
}

void Menu::draw_note(int window_width, int window_height, const std::string &text, Picture &out) {
    const int pad = 5;
    const int units_w = 2 * pad + static_cast<int>(text.size()) * 6, units_h = 2 * pad + 8;
    const int s = std::clamp(std::min(window_height / 240, window_width * 9 / 10 / units_w), 1, 6);
    out.width = units_w * s;
    out.height = units_h * s;
    out.x = std::max(0, (window_width - out.width) / 2);
    out.y = std::max(0, window_height / 20);
    out.rgba.assign(static_cast<std::size_t>(out.width) * out.height, kPanel);
    Canvas c{out};
    const int frame = std::max(1, s / 2);
    c.fill(0, 0, out.width, frame, kFrame);
    c.fill(0, out.height - frame, out.width, frame, kFrame);
    c.fill(0, 0, frame, out.height, kFrame);
    c.fill(out.width - frame, 0, frame, out.height, kFrame);
    c.text(pad * s, pad * s, s, text, kTitle);
}

}  // namespace quickmenu
