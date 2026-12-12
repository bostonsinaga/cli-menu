#ifndef __CLI_MENU__CONSOLE_CPP__
#define __CLI_MENU__CONSOLE_CPP__

#include "console.hpp"

namespace cli_menu {

  Color Console::messageColors[Console::totalStatus] = {
    COLORS_SET[RED],      // CONLOR_ERROR
    COLORS_SET[YELLOW],   // CONLOR_WARNING
    COLORS_SET[CYAN],     // CONLOR_HINT
    COLORS_SET[CYAN],     // CONLOR_TITLE
    COLORS_SET[AZURE],    // CONLOR_DESCRIPTION
    COLORS_SET[SKY_BLUE], // CONLOR_LIST
    COLORS_SET[PINK],     // CONLOR_HIGHLIGHT
    COLORS_SET[GREEN],    // CONLOR_CORRECT
    COLORS_SET[ORANGE]    // CONLOR_CANCEL
  };

  Color Console::boundaryColors[2] = {
    COLORS_SET[WHITE], COLORS_SET[GRAY]
  };

  Color Console::boxColors[2][2] = {
    {COLORS_SET[WHITE], COLORS_SET[MINT]},
    {COLORS_SET[WHITE], COLORS_SET[TEAL]}
  };

  /** NORMAL */

  void Console::logString(
    mt::CR_STR text,
    mt::CR<Color> foreground
  ) {
    std::cout << Colorize::getString(
      text, foreground
    );
  }

  void Console::logString(
    mt::CR_STR text,
    mt::CR<Color> foreground,
    mt::CR<Color> background
  ) {
    std::cout << Colorize::getString(
      text, foreground, background
    );
  }

  /** ITALIC */

  void Console::logItalicString(mt::CR_STR text) {
    std::cout << Colorize::getItalicString(text);
  }

  void Console::logItalicString(
    mt::CR_STR text,
    mt::CR<Color> foreground
  ) {
    std::cout << Colorize::getItalicString(
      text, foreground
    );
  }

  void Console::logItalicString(
    mt::CR_STR text,
    mt::CR<Color> foreground,
    mt::CR<Color> background
  ) {
    std::cout << Colorize::getItalicString(
      text, foreground, background
    );
  }

  /** UNDERLINE */

  void Console::logUnderlineString(mt::CR_STR text) {
    std::cout << Colorize::getUnderlineString(text);
  }

  void Console::logUnderlineString(
    mt::CR_STR text,
    mt::CR<Color> foreground
  ) {
    std::cout << Colorize::getUnderlineString(
      text, foreground
    );
  }

  void Console::logUnderlineString(
    mt::CR_STR text,
    mt::CR<Color> foreground,
    mt::CR<Color> background
  ) {
    std::cout << Colorize::getUnderlineString(
      text, foreground, background
    );
  }

  /** SPECIALS */

  void Console::logBoundaryLine() {
    logString(
      std::string(boundaryLineLength, boundaryCharacter) + '\n',
      boundaryColors[modeColorIndex]
    );
  }

  void Console::logStylishHeader(mt::CR_STR title) {
    if (outlineStyle) {
      logBoundaryLine();
      logString(title + '\n', boundaryColors[modeColorIndex]);
      logBoundaryLine();
    }
    // filled style
    else {
      std::string fillerSpaces;

      if (title.length() < boundaryLineLength) {
        fillerSpaces = std::string(boundaryLineLength - title.length() - 1, ' ');
      }

      logString(
        ' ' + title + fillerSpaces + '\n',
        boxColors[modeColorIndex][0],
        boxColors[modeColorIndex][1]
      );
    }
  }

  void Console::logResponse(
    const CONLOR_CODE &code,
    mt::CR_STR reason
  ) {
    logString(
      listPointStyles[listPointStyleIndex] + ' ' + reason + '\n',
      messageColors[code]
    );
  }

  std::string Console::LimitedText::trim(
    mt::CR_STR text,
    mt::CR_BOL withTailDots,
    mt::CR_BOL withRemainingBrackets
  ) {
    int remainingLength = text.length() - maxCharacters;

    if (remainingLength > 0) {
      return text.substr(0, maxCharacters)
        + (withTailDots ? tailDots : "")
        + (withRemainingBrackets ? (remainingBrackets[0]
        + std::to_string(remainingLength)
        + remainingBrackets[1]) : "");
    }

    return text;
  }

  std::string Console::LimitedText::wrap(mt::CR_STR text) {

    if (wrapping) {
      mt::VEC_STR wrapped {""},
        sliced = mt_uti::StrTool::whitespaceSlice(text);

      for (mt::CR_STR str : sliced) {

        if (wrapped.back().length() + str.length() > maxCharacters) {
          wrapped.push_back("");
        }

        wrapped.back() += str + ' ';
      }

      return mt_uti::StrTool::joinVector(wrapped, "\n", false);
    }

    return text;
  }
}

#endif // __CLI_MENU__CONSOLE_CPP__