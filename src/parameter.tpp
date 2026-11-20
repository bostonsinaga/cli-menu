#ifndef __CLI_MENU__TYPE_TPP__
#define __CLI_MENU__TYPE_TPP__

namespace cli_menu {

  template <typename T, typename U>
  Parameter<T, U>::Parameter(
    mt::CR_STR keyword_in,
    mt::CR_STR description_in,
    mt::CR<CODE_CALLBACK> calback_in
  ) : Command(keyword_in, description_in, calback_in) {
    if constexpr (PARAM_BOOL<T>) {
      hyphens = "--";
      stringifiedTypeIndex = STRINGIFIED_TYPE_INPUT_BOOLEAN;
    }
    else if constexpr (PARAM_NUMBER<T>) {
      hyphens = "-";
      stringifiedTypeIndex = STRINGIFIED_TYPE_INPUT_NUMBER;
    }
    else if constexpr (PARAM_TEXT<T>) {
      hyphens = "-";
      stringifiedTypeIndex = STRINGIFIED_TYPE_INPUT_TEXT;
    }
    else init();
  }

  template <typename T, typename U>
  void Parameter<T, U>::init() {
    hyphens = "-";
    stringifiedTypeIndex = STRINGIFIED_TYPE_INPUT_OBJECT;
  }

  template <typename T, typename U>
  void Parameter<T, U>::clipboardInputPaste(mt::CR_BOL sliced) {
    if constexpr (PARAM_BOOL<T> || PARAM_NUMBER<T> || PARAM_TEXT<T>) {
      strargv({Clipboard::pasteText()}, sliced);
    }
  }

  template <typename T, typename U>
  bool Parameter<T, U>::hasOutput() {
    if (output.plural.empty()) {
      Langu::ageMessage::printResponse(SENTENCE_EMPTY_OUTPUT_THIS);
      return false;
    }
    return true;
  }

  template <typename T, typename U>
  void Parameter<T, U>::clipboardOutputCopy() {
    if (hasOutput()) {
      if constexpr (PARAM_BOOL<U>) {
        if (BooleanAddon::OutputStringRepresentation::active) {

          // predefined boolean terms
          mt::ARR<mt::VEC_STR, 2> boolTerms = Langu::ageBooleanizer::getTerms();

          if (!boolTerms.empty()) {
            size_t termsIndex = BooleanAddon::OutputStringRepresentation::termsIndex;
            outputStringRepresentation = boolTerms[output.selected()][termsIndex];
          }
          else outputStringRepresentation = std::to_string(output.selected());
        }
        else outputStringRepresentation = std::to_string(output.selected());

        Clipboard::copyText(&outputStringRepresentation);
      }
      else if constexpr (PARAM_NUMBER<U>) {
        outputStringRepresentation = std::to_string(output.selected());
        Clipboard::copyText(&outputStringRepresentation);
      }
      else if constexpr (PARAM_CHAR<U>) {
        outputStringRepresentation = output.selected();
        Clipboard::copyText(&outputStringRepresentation);
      }
      else if constexpr (PARAM_STRING<U>) {
        Clipboard::copyText(&output.selected());
      }
    }
  }

  template <typename T, typename U>
  void Parameter<T, U>::selectOutputDown() {
    if (output.select(1)) {
      Langu::ageMessage::printTemplateResponse(
        SENTENCE_SELECT_OUTPUT_DOWN,
        {std::to_string(output.current())}
      );
    }
    else Langu::ageMessage::printResponse(SENTENCE_EMPTY_OUTPUT_THIS);
  }

  template <typename T, typename U>
  void Parameter<T, U>::selectOutputUp() {
    if (output.select(-1)) {
      Langu::ageMessage::printTemplateResponse(
        SENTENCE_SELECT_OUTPUT_UP,
        {std::to_string(output.current())}
      );
    }
    else Langu::ageMessage::printResponse(SENTENCE_EMPTY_OUTPUT_THIS);
  }

  template <typename T, typename U>
  void Parameter<T, U>::printOutput(mt::CR_BOL withDesignedSticked) {
    if (withDesignedSticked) {
      if (output.plural.empty()) {
        Langu::ageMessage::printResponse(SENTENCE_EMPTY_OUTPUT_THIS);
      }
      else output.print(Console::IndentSticked(), ConlorHighlightSticked);
    }
    else output.print(Console::IndentBranched(), ConlorHighlightBranched);
  }

  template <typename T, typename U>
  void Parameter<T, U>::resetRequiredFilled(mt::CR_BOL withMessage) {
    filled = false;
    required.first = required.second;

    if (withMessage) Langu::ageMessage::printResponse(
      SENTENCE_RESET_INPUT_THIS
    );
  }

  template <typename T, typename U>
  void Parameter<T, U>::selectInputDown() {
    if (input.select(1)) {
      Langu::ageMessage::printTemplateResponse(
        SENTENCE_SELECT_INPUT_DOWN,
        {std::to_string(input.current())}
      );
    }
    else Langu::ageMessage::printResponse(SENTENCE_EMPTY_INPUT_THIS);
  }

  template <typename T, typename U>
  void Parameter<T, U>::selectInputUp() {
    if (input.select(-1)) {
      Langu::ageMessage::printTemplateResponse(
        SENTENCE_SELECT_INPUT_UP,
        {std::to_string(input.current())}
      );
    }
    else Langu::ageMessage::printResponse(SENTENCE_EMPTY_INPUT_THIS);
  }

  template <typename T, typename U>
  void Parameter<T, U>::printInput(mt::CR_BOL withDesignedSticked) {
    if (withDesignedSticked) {
      if (input.plural.empty()) {
        Langu::ageMessage::printResponse(SENTENCE_EMPTY_INPUT_THIS);
      }
      else input.print(Console::IndentSticked(), ConlorHighlightSticked);
    }
    else input.print(Console::IndentBranched(), ConlorHighlightBranched);
  }

  template <typename T, typename U>
  void Parameter<T, U>::resetInput(mt::CR_BOL withMessage) {
    input.plural = {};
    resetRequiredFilled(withMessage);
  }

  template <typename T, typename U>
  void Parameter<T, U>::resetOutput(mt::CR_BOL withMessage) {
    output.plural = {};

    if (withMessage) Langu::ageMessage::printResponse(
      SENTENCE_RESET_OUTPUT_THIS
    );
  }

  template <typename T, typename U>
  void Parameter<T, U>::xstrargv(mt::CR_VEC<T> invec) {
    // save new arguments
    mt_uti::VecTool<T>::concatCopy(input.plural, invec);

    // set filled status
    filled = true;
    required.first = false;

    // print number of new arguments
    if (invec.size()) {
      Langu::ageMessage::printTemplateResponse(
        SENTENCE_ARGUMENT_ADDED,
        { std::to_string(invec.size()), keyword }
      );
    }
  }

  template <typename T, typename U>
  void Parameter<T, U>::strargv(
    mt::CR_VEC_STR rawstrs,
    mt::CR_BOL sliced
  ) {
    if constexpr (PARAM_BOOL<T>) {
      mt::VEC_STR vecstr;
      mt::VEC_BOL conditions;
      mt_uti::BOOLEANIZER_CODE bolcode;

      // strings slicing in vector
      for (mt::CR_STR str : rawstrs) {
        mt_uti::VecTool<std::string>::concatCopy(
          vecstr, sliced ?
          mt_uti::StrTool::whitespaceSliceExceptQuotes(str) : mt::VEC_STR(1, str)
        );
      }

      // parse only booleans
      for (mt::CR_STR str : vecstr) {
        bolcode = BooleanAddon::controllerTest(str);

        if (bolcode != mt_uti::BOOLEANIZER_OTHER) {
          conditions.push_back(bolcode);
        }
      }

      xstrargv(conditions);
    }
    else if constexpr (PARAM_NUMBER<T>) {
      mt::VEC<T> numbers[2];
      mt::VEC_STR vecstr;

      // strings slicing in vector
      for (mt::CR_STR str : rawstrs) {
        mt_uti::VecTool<std::string>::concatCopy(
          vecstr, sliced ?
          mt_uti::StrTool::whitespaceSliceExceptQuotes(str) : mt::VEC_STR(1, str)
        );
      }

      // parse only numbers
      for (mt::CR_STR str : vecstr) {
        numbers[0] = mt_uti::Scanner::parseNumbers<T>(str);

        if (numbers[0].empty()) {
          // forbidden controllers
          if (Control::stringIsController(str)) {
            Langu::ageMessage::printTemplateResponse(
              SENTENCE_FORBIDDEN_CONTROLLER, {str}
            );
          }
          // unknown value
          else Langu::ageMessage::printTemplateResponse(
            SENTENCE_UNKNOWN_VALUE, {Console::LimitedText::trim(str)}
          );
        }
        else mt_uti::VecTool<T>::concatCut(numbers[1], numbers[0]);
      }

      xstrargv(numbers[1]);
    }
    else if constexpr (PARAM_CHAR<T>) {
      mt::VEC<T> vecch;

      // chars slicing in vector
      for (mt::CR_STR str : rawstrs) {
        for (mt::CR_CH ch : str) {
          vecch.push_back(ch);
        }
      }

      xstrargv(vecch);
    }
    else if constexpr (PARAM_STRING<T>) {
      mt::VEC<T> vecstr;

      // strings slicing in vector
      for (mt::CR_STR str : rawstrs) {
        mt_uti::VecTool<T>::concatCopy(
          vecstr, sliced ?
          mt_uti::StrTool::whitespaceSliceExceptQuotes(str) : mt::VEC_STR(1, str)
        );
      }

      xstrargv(vecstr);
    }
  }

  template <typename T, typename U>
  void Parameter<T, U>::displayChildrenData(mt::CR_BOL inputOrOutput) {
    if (hasChildren()) {
      getChildren()->head()->forEach(
        [&](mt_ds::LinkedList *current)->bool {

          // only for ortho node
          if (!static_cast<Command*>(current)->isPseudo()) {
            std::cout << '\r';

            static_cast<Command*>(current)->printKeyword(
              CONLOR_TITLE, Console::IndentSticked()
            );

            // input or output selection
            if (inputOrOutput) static_cast<Parameter*>(current)->printInput(false);
            else static_cast<Parameter*>(current)->printOutput(false);
          }

          return true;
        }
      );

      // remove indentation
      std::cout << '\r';
    }
    else Langu::ageMessage::printResponse(SENTENCE_PARAMETER_AT_LEAF);
  }

  template <typename T, typename U>
  void Parameter<T, U>::cleanDescendantData(mt::CR_BOL inputOrOutput) {

    // reset children down to the leaves
    if (getChildren()) {
      getChildren()->traverse(
        [&](mt_ds::LinkedList *current)->bool {
          if (inputOrOutput) static_cast<Parameter*>(current)->resetInput(false);
          else static_cast<Parameter*>(current)->resetOutput(false);
          return true;
        }
      );
    }

    Langu::ageMessage::printResponse(
      inputOrOutput ? SENTENCE_RESET_INPUT_DESCENDANTS : SENTENCE_RESET_OUTPUT_DESCENDANTS
    );
  }

  template <typename T, typename U>
  void Parameter<T, U>::replaceExistingChildByKeyword(Command *newChild) {
    Command *willDestroyed = nullptr;

    // find existing keyword
    if (getChildren()) {
      willDestroyed = static_cast<Command*>(getChildren())
      ->findEach([&](Command *current)->bool {
        return newChild->getKeyword() == current->getKeyword();
      });
    }

    if (willDestroyed) willDestroyed->destroy();
    addChild(newChild);
  }

  template <typename T, typename U>
  template <typename V, typename W>
  Parameter<V, W> *Parameter<T, U>::add(
    mt::CR_STR keyword_in,
    mt::CR_STR description_in,
    mt::CR<CODE_CALLBACK> calback_in,
    mt::CR_BOL applyPresetHelpList
  ) {
    if (!sterilized) {
      Parameter<V, W> *param = new Parameter<V, W>(
        keyword_in, description_in, calback_in
      );

      replaceExistingChildByKeyword(param);

      // will contain '--help' and '--list'
      if (applyPresetHelpList) {
        param->setPresetHelpList();
      }

      return param;
    }

    return nullptr;
  }
}

#endif // __CLI_MENU__TYPE_TPP__