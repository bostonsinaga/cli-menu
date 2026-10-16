#ifndef __CLI_MENU__COLOR_CPP__
#define __CLI_MENU__COLOR_CPP__

#include "color.hpp"

namespace cli_menu {

  std::string Colorize::correctNewlines(
    std::string &text,
    mt::CR_STR escapeCode
  ) {
    if (text.empty()) return "";

    std::string newlines[2];
    bool anyNl = false;
    const int lastIndex = text.length() - 1;

    /** Forward Newlines */

    for (int i = 0; i < lastIndex; i++) {
      if (text[i] == '\r') {
        text.erase(text.begin());
        newlines[0] += '\r';
        anyNl = true;
        i--;
      }
      else if (text[i] == '\n') {
        text.erase(text.begin());
        newlines[0] += '\n';
        anyNl = true;
        i--;
      }
      else break;
    }

    if (!anyNl) newlines[0] = "";
    else anyNl = false;

    /** Reverse Newlines */

    for (int i = lastIndex; i > 0; i--) {
      if (text[i] == '\r') {
        text.pop_back();
        newlines[1] += '\r';
        anyNl = true;
      }
      else if (text[i] == '\n') {
        text.pop_back();
        newlines[1] += '\n';
        anyNl = true;
      }
      else break;
    }

    if (!anyNl) newlines[1] = "";
    mt::VEC_STR fractions;

    // inner newline detection
    for (int i = 0; i < text.length(); i++) {
      if (text[i] == '\n' || text[i] == '\r') {
        fractions.push_back(text.substr(0, i));
        text.erase(0, i+1);
        i = 0;
      }
      /**
       * Also an antidote correction.
       * Adding parameter codes around it.
       */
      else if (i+3 < text.length() &&
        text[i] == '\x1B' &&
        text[i+1] == '[' &&
        text[i+2] == '0' &&
        text[i+3] == 'm'
      ) {
        text = text.substr(0, i+4) + escapeCode + text.substr(i+4);
        i += 3 + escapeCode.length();
      }
    }

    /**
     * Reconnect 'fractions' to 'text'
     * with corrected ANSI escape code
     * by adding parameter codes around '\n'.
     */
    if (!fractions.empty()) {
      for (int i = fractions.size() - 1; i >= 0; i--) {
        text = fractions[i] + antidote + "\n"
          + escapeCode + text;
      }
    }

    return newlines[0] + escapeCode
      + text + antidote + newlines[1];
  }

  std::string Colorize::getEscapeCode(
    mt::CR_STR styleEscapeCode,
    mt::CR<Color> foreground,
    mt::CR_BOL mEnd
  ) {
    std::string code = styleEscapeCode;

    if (!foreground.isUnset()) {
      code += "\x1B[38;2;"
        + std::to_string(foreground.getR()) + ";"
        + std::to_string(foreground.getG()) + ";" 
        + std::to_string(foreground.getB());

      if (mEnd) code += "m";
    }

    return code;
  }

  std::string Colorize::getEscapeCode(
    mt::CR_STR styleEscapeCode,
    mt::CR<Color> foreground,
    mt::CR<Color> background
  ) {
    std::string code = getEscapeCode(
      styleEscapeCode, foreground, false
    );

    if (!background.isUnset()) {
      code += ";48;2;"
        + std::to_string(background.getR()) + ";"
        + std::to_string(background.getG()) + ";" 
        + std::to_string(background.getB()) + "m";
    }
    else code += "m";

    return code;
  }

  /** OPENED STRINGS */

  std::string Colorize::start(
    mt::CR<Color> foreground
  ) {
    return getEscapeCode("", foreground, true);
  }

  std::string Colorize::start(
    mt::CR<Color> foreground,
    mt::CR<Color> background
  ) {
    return getEscapeCode("", foreground, background);
  }

  std::string Colorize::startItalic(
    mt::CR<Color> foreground
  ) {
    return getEscapeCode(italic, foreground, true);
  }

  std::string Colorize::startItalic(
    mt::CR<Color> foreground,
    mt::CR<Color> background
  ) {
    return getEscapeCode(italic, foreground, background);
  }

  std::string Colorize::startUnderline(
    mt::CR<Color> foreground
  ) {
    return getEscapeCode(underline, foreground, true);
  }

  std::string Colorize::startUnderline(
    mt::CR<Color> foreground,
    mt::CR<Color> background
  ) {
    return getEscapeCode(underline, foreground, background);
  }

  /** CLOSED STRINGS */

  std::string Colorize::getString(
    std::string &text,
    mt::CR_STR styleEscapeCode,
    mt::CR<Color> foreground
  ) {
    return correctNewlines(
      text,
      getEscapeCode(styleEscapeCode, foreground, true)
    );
  }

  std::string Colorize::getString(
    std::string &text,
    mt::CR_STR styleEscapeCode,
    mt::CR<Color> foreground,
    mt::CR<Color> background
  ) {
    return correctNewlines(
      text,
      getEscapeCode(styleEscapeCode, foreground, background)
    );
  }

  std::string Colorize::getString(
    std::string text,
    mt::CR<Color> foreground
  ) {
    return getString(text, "", foreground);
  }

  std::string Colorize::getString(
    std::string text,
    mt::CR<Color> foreground,
    mt::CR<Color> background
  ) {
    return getString(text, "", foreground, background);
  }

  std::string Colorize::getItalicString(
    std::string text
  ) {
    return correctNewlines(text, italic);
  }

  std::string Colorize::getItalicString(
    std::string text,
    mt::CR<Color> foreground
  ) {
    return getString(text, italic, foreground);
  }

  std::string Colorize::getItalicString(
    std::string text,
    mt::CR<Color> foreground,
    mt::CR<Color> background
  ) {
    return getString(
      text, italic, foreground, background
    );
  }

  std::string Colorize::getUnderlineString(
    std::string text
  ) {
    return correctNewlines(text, underline);
  }

  std::string Colorize::getUnderlineString(
    std::string text,
    mt::CR<Color> foreground
  ) {
    return getString(text, underline, foreground);
  }

  std::string Colorize::getUnderlineString(
    std::string text,
    mt::CR<Color> foreground,
    mt::CR<Color> background
  ) {
    return getString(
      text, underline, foreground, background
    );
  }
}

#endif // __CLI_MENU__COLOR_CPP__