#ifndef __CLI_MENU__DATA_TPP__
#define __CLI_MENU__DATA_TPP__

namespace cli_menu {

  template <typename T>
  mt::VEC_STR Data<T>::stringify() {
    mt::VEC_STR vecstr;

    if constexpr (std::is_same_v<T, std::string>) {
      for (int i = 0; i < plural.size(); i++) {

        // disable newline and carriage return escape characters
        vecstr.push_back(mt_uti::StrTool::deactivateNewlines(

          // trim string to limited length for console display
          Data<std::string>::displaying ?
            Console::LimitedText::trim(plural[i]) : plural[i]
        ));
      }
    }
    else if constexpr (std::is_same_v<T, double>) {
      std::string numstr;

      // trim string to limited length for console display
      for (int i = 0; i < plural.size(); i++) {

        // firstly convert the member to string
        numstr = std::to_string(plural[i]);

        vecstr.push_back(Data<double>::displaying ?
          Console::LimitedText::trim(numstr) : numstr
        );
      }
    }
    else if constexpr (std::is_same_v<T, bool>) {
      // predefined boolean terms
      mt::ARR<mt::VEC_STR, 2> boolTerms = Langu::ageBooleanizer::getTerms();
      size_t termsIndex = BooleanAddon::OutputStringRepresentation::termsIndex;
      std::string usedTerm[2] = {"0", "1"};

      if (BooleanAddon::OutputStringRepresentation::active) {
        for (int i = 0; i < 2; i++) {
          if (!boolTerms[i].empty()) {
            usedTerm[i] = boolTerms[i][termsIndex];
          }
        }
      }

      // select falsy or truthy
      for (int i = 0; i < plural.size(); i++) {
        vecstr.push_back(usedTerm[plural[i]]);
      }
    }

    return vecstr;
  }

  template <typename T>
  std::string Data<T>::textify() {
    return mt_uti::StrTool::joinVector(stringify(), separator);
  }

  template <typename T>
  std::string Data<T>::colorize(
    mt::CR_VEC_STR vecstr,
    mt::CR<ConlorHighlightCodeSet> conlorSet
  ) {
    std::string text;
    bool isSelected;

    for (size_t i = 0; i < vecstr.size(); i++) {
      isSelected = i == index;

      // combining the members into a string
      text += Colorize::getString(
        vecstr[i] + separator,
        Console::messageColors[conlorSet[isSelected]]
      );
    }

    return text;
  }

  template <typename T>
  bool Data<T>::select(mt::CR_INT direction) {

    // the vector cannot be empty, but the direction can be zero
    if (!plural.empty()) {
      index += direction;

      if (index >= plural.size()) {
        // negative
        if (direction < 0) {
          index = (plural.size() - 1) - ((SIZE_MAX - index) % plural.size());
        } // positive
        else index %= plural.size();
      }

      current = plural[index];
      return true;
    }

    return false;
  }

  template <typename T>
  void Data<T>::relimitIndex() {
    if (index >= plural.size()) {
      if (plural.empty()) index = 0;
      else index = plural.size() - 1;
    }
  }

  template <typename T>
  void Data<T>::willCroppedDisplay(mt::CR_BOL condition) {
    Data<T>::displayingStack.push(Data<T>::displaying);
    Data<T>::displaying = condition;
  }

  template <typename T>
  void Data<T>::flushCroppedDisplay() {
    if (!Data<T>::displayingStack.empty()) {
      Data<T>::displaying = Data<T>::displayingStack.top();
      Data<T>::displayingStack.pop();
    }
  }

  template <typename T>
  void Data<T>::changeSeparator(mt::CR_STR sign) {
    Data<T>::separatorStack.push(Data<T>::separator);
    Data<T>::separator = sign;
  }

  template <typename T>
  void Data<T>::flushSeparator() {
    if (!Data<T>::separatorStack.empty()) {
      Data<T>::separator = Data<T>::separatorStack.top();
      Data<T>::separatorStack.pop();
    }
  }

  template <typename T>
  void Data<T>::print(
    mt::CR<Console::Indent> indent,
    mt::CR<ConlorHighlightCodeSet> conlorSet
  ) {
    std::string text = indent.get();

    // data is empty
    if (plural.empty()) {
      text += Colorize::getString(
        "...\n", Console::messageColors[CONLOR_TITLE]
      );
    }
    else { // data is exist
      willCroppedDisplay(true);
      changeSeparator('\n' + indent.get());
      text += colorize(stringify(), conlorSet);
      flushSeparator();
      flushCroppedDisplay();
    }

    // print the stringified out
    std::cout << text;
  }
}

#endif // __CLI_MENU__DATA_TPP__