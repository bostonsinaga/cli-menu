#ifndef __CLI_MENU__PRESET_CPP__
#define __CLI_MENU__PRESET_CPP__

#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#endif

#include "preset.hpp"

namespace cli_menu {

  void Preset::hide(Command *command) {
    if (command) {
      command->makePseudo();
      command->makeSterilized();
    }
  }

  void Preset::File::completePathWildcards(Parameter<std::string, std::string> *param) {
    std::string pattern;
    WIN32_FIND_DATAA findFileData;
    HANDLE hFind;

    std::string::size_type lastSlashIndex;
    std::string basePath;

    for (int i = 0; i < param->input.plural.size(); i++) {
      pattern = param->input.plural[i];

      if (pattern.find('*') != std::string::npos ||
        pattern.find('?') != std::string::npos
      ) {
        hFind = FindFirstFileA(pattern.c_str(), &findFileData);

        // keep the pattern path
        lastSlashIndex = pattern.find_last_of("\\/");
        basePath = (lastSlashIndex == std::string::npos) ?
          "" : pattern.substr(0, lastSlashIndex + 1);

        // expand wildcard pattern to path with filename
        if (hFind != INVALID_HANDLE_VALUE) {
          param->input.plural.pop_back();
          i--;

          do {
            if (!(findFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
              param->input.plural.push_back(basePath + findFileData.cFileName);
              i++;
            }
          } while (FindNextFileA(hFind, &findFileData) != 0);

          FindClose(hFind);
        }
      }
    }
  }

  Color Preset::ColorSet::highlights[COLORS_TOTAL] = {
    COLORS_SET[WHITE], COLORS_SET[WHITE], COLORS_SET[WHITE], COLORS_SET[WHITE], COLORS_SET[GRAY],
    COLORS_SET[GRAY], COLORS_SET[WHITE], COLORS_SET[WHITE], COLORS_SET[GRAY], COLORS_SET[WHITE],
    COLORS_SET[WHITE], COLORS_SET[WHITE], COLORS_SET[WHITE], COLORS_SET[GRAY], COLORS_SET[GRAY],
    COLORS_SET[GRAY], COLORS_SET[WHITE], COLORS_SET[WHITE], COLORS_SET[WHITE], COLORS_SET[WHITE],
    COLORS_SET[WHITE], COLORS_SET[WHITE], COLORS_SET[GRAY], COLORS_SET[WHITE], COLORS_SET[WHITE],
    COLORS_SET[WHITE], COLORS_SET[WHITE], COLORS_SET[GRAY], COLORS_SET[GRAY], COLORS_SET[WHITE],
    COLORS_SET[GRAY], COLORS_SET[WHITE], COLORS_SET[GRAY], COLORS_SET[GRAY], COLORS_SET[GRAY]
  };

  mt::PAIR2<std::string, size_t> Preset::ColorSet::stringify(
    const COLOR_CODE &code,
    mt::CR<Color> foreground,
    mt::CR<Color> background
  ) {
    std::string str = getSpacing() + Langu::ageColorSet::getName(code) + getSpacing();
    str += std::to_string(foreground.getR()) + getSpacing();
    str += std::to_string(foreground.getG()) + getSpacing();
    str += std::to_string(foreground.getB()) + getSpacing();

    return {
      Colorize::getString(str, foreground, background),
      str.length()
    };
  }

  void Preset::ColorSet::print() {
    mt::PAIR2<std::string, size_t> rgbNames[COLORS_TOTAL];
    size_t longest = 0;

    // find longest name with its RGB value
    for (int i = 0; i < COLORS_TOTAL; i++) {
      rgbNames[i] = stringify(static_cast<COLOR_CODE>(i), COLORS_SET[i], highlights[i]);
      if (longest < rgbNames[i].second) longest = rgbNames[i].second;
    }

    // print title
    std::string title = getSpacing() + Langu::ageColorSet::getTitle() + ':' + getSpacing();

    Console::logUnderlineString(
      title, COLORS_SET[WHITE], COLORS_SET[GRAY]
    );

    Console::logUnderlineString(
      std::string(longest - title.length(), ' ') + '\n',
      COLORS_SET[WHITE], COLORS_SET[GRAY]
    );

    // print colored spaces with vertical alignment
    for (int i = 0; i < COLORS_TOTAL; i++) {
      std::cout << rgbNames[i].first;

      Console::logString(
        std::string(longest - rgbNames[i].second, ' '),
        COLORS_SET[i], highlights[i]
      );

      std::cout << std::endl;
    }
  }
}

#endif // __CLI_MENU__PRESET_CPP__