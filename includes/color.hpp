#ifndef __CLI_MENU__COLOR_HPP__
#define __CLI_MENU__COLOR_HPP__

#include "mini-tools.hpp"

namespace cli_menu {

  class Color {
  private:
    size_t r = 0, g = 0, b = 0;
    bool unset = true;

  public:
    Color() {}

    Color(
      mt::CR_SZ r_in,
      mt::CR_SZ g_in,
      mt::CR_SZ b_in
    ) {
      unset = false;
      r = r_in % 256;
      g = g_in % 256;
      b = b_in % 256;
    }

    bool operator=(mt::CR<Color> comparison) const {
      return (this == &comparison || (
        unset == comparison.unset &&
        r == comparison.r &&
        g == comparison.g &&
        b == comparison.b
      ));
    }

    const bool isUnset() const { return unset; }

    void setUnset() {
      r = 0; g = 0; b = 0;
      unset = true;
    }

    inline size_t getR() const { return r; }
    inline size_t getG() const { return g; }
    inline size_t getB() const { return b; }
  };

  enum COLOR_CODE {
    AZURE, BLACK, BLUE, BROWN, CANARY,
    CHARTREUSE, CHOCOLATE, CRIMSON, CYAN, FOREST_GREEN,
    GOLD, GRAY, GREEN, LIGHT_BLUE, LIGHT_GREEN,
    LIME, MAGENTA, MAROON, MINT, NAVY_BLUE,
    OLIVE, ORANGE, PINK, PURPLE, RED,
    ROYAL_BLUE, SALMON, SILVER, SKY_BLUE, TEAL,
    VIOLET, WENGE, WHEAT, WHITE, YELLOW
  };

  constexpr int COLORS_TOTAL = 35;

  const Color COLORS_SET[COLORS_TOTAL] {
    Color(0, 127, 255),    // AZURE
    Color(0, 0, 0),        // BLACK
    Color(0, 0, 255),      // BLUE
    Color(165, 42, 42),    // BROWN
    Color(255, 255, 153),  // CANARY
    Color(127, 255, 0),    // CHARTREUSE
    Color(210, 105, 30),   // CHOCOLATE
    Color(220, 20, 60),    // CRIMSON
    Color(0, 255, 255),    // CYAN
    Color(34, 139, 34),    // FOREST_GREEN
    Color(255, 215, 0),    // GOLD
    Color(128, 128, 128),  // GRAY
    Color(0, 255, 0),      // GREEN
    Color(173, 216, 230),  // LIGHT_BLUE
    Color(144, 238, 144),  // LIGHT_GREEN
    Color(191, 255, 0),    // LIME
    Color(255, 0, 255),    // MAGENTA
    Color(128, 0, 0),      // MAROON
    Color(62, 180, 137),   // MINT
    Color(0, 0, 128),      // NAVY_BLUE
    Color(128, 128, 0),    // OLIVE
    Color(255, 165, 0),    // ORANGE
    Color(255, 192, 203),  // PINK
    Color(128, 0, 128),    // PURPLE
    Color(255, 0, 0),      // RED
    Color(0, 95, 223),     // ROYAL_BLUE
    Color(255, 140, 105),  // SALMON
    Color(192, 192, 192),  // SILVER
    Color(135, 206, 235),  // SKY_BLUE
    Color(0, 128, 128),    // TEAL
    Color(238, 130, 238),  // VIOLET
    Color(100, 84, 82),    // WENGE
    Color(245, 222, 179),  // WHEAT
    Color(255, 255, 255),  // WHITE
    Color(255, 255, 0)     // YELLOW
  };

  class Colorize final {
  private:
    static constexpr std::string
      antidote = "\x1b[0m",
      italic = "\x1b[3m",
      underline = "\x1b[4m";

    static std::string correctNewlines(
      std::string &text,
      mt::CR_STR escapeCode
    );

    static std::string getEscapeCode(
      mt::CR_STR styleEscapeCode,
      mt::CR<Color> foreground,
      mt::CR_BOL mEnd
    );

    static std::string getEscapeCode(
      mt::CR_STR styleEscapeCode,
      mt::CR<Color> foreground,
      mt::CR<Color> background
    );

    static std::string getString(
      std::string &text,
      mt::CR_STR styleEscapeCode,
      mt::CR<Color> foreground
    );

    static std::string getString(
      std::string &text,
      mt::CR_STR styleEscapeCode,
      mt::CR<Color> foreground,
      mt::CR<Color> background
    );

  public:
    /** OPENED STRINGS */

    static std::string start(
      mt::CR<Color> foreground
    );

    static std::string start(
      mt::CR<Color> foreground,
      mt::CR<Color> background
    );

    static std::string startItalic(
      mt::CR<Color> foreground
    );

    static std::string startItalic(
      mt::CR<Color> foreground,
      mt::CR<Color> background
    );

    static std::string startUnderline(
      mt::CR<Color> foreground
    );

    static std::string startUnderline(
      mt::CR<Color> foreground,
      mt::CR<Color> background
    );

    static std::string end() { return antidote; }

    /** CLOSED STRINGS */

    static std::string getString(
      std::string text,
      mt::CR<Color> foreground
    );

    static std::string getString(
      std::string text,
      mt::CR<Color> foreground,
      mt::CR<Color> background
    );

    static std::string getItalicString(
      std::string text
    );

    static std::string getItalicString(
      std::string text,
      mt::CR<Color> foreground
    );

    static std::string getItalicString(
      std::string text,
      mt::CR<Color> foreground,
      mt::CR<Color> background
    );

    static std::string getUnderlineString(
      std::string text
    );

    static std::string getUnderlineString(
      std::string text,
      mt::CR<Color> foreground
    );

    static std::string getUnderlineString(
      std::string text,
      mt::CR<Color> foreground,
      mt::CR<Color> background
    );
  };
}

#endif // __CLI_MENU__COLOR_HPP__