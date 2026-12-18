#ifndef __CLI_MENU__PRESET_TPP__
#define __CLI_MENU__PRESET_TPP__

namespace cli_menu {

  template <typename T, typename U>
  void Preset::applyHelp(Parameter<T, U> *owner) {
    if (!owner) return;

    Parameter<bool, std::string> *help = owner->template add<bool, std::string>(
      Langu::agePreset::getKeyword(PRESET_KEYWORD_HELP),
      Langu::agePreset::getDescription(PRESET_KEYWORD_HELP),
      [](Command *self)->COMMAND_CALLBACK_CODE {
        static_cast<Command*>(self->getParent())->printHelp();
        return COMMAND_CALLBACK_DONE;
      }, false
    );

    hide(help);
  }

  template <typename T, typename U>
  void Preset::applyList(Parameter<T, U> *owner) {
    if (!owner) return;

    Parameter<bool, std::string> *list = owner->template add<bool, std::string>(
      Langu::agePreset::getKeyword(PRESET_KEYWORD_LIST),
      Langu::agePreset::getDescription(PRESET_KEYWORD_LIST),
      [](Command *self)->COMMAND_CALLBACK_CODE {

        static_cast<Command*>(self->getParent())->printList(
          ConlorHighlightSticked, Console::IndentSticked(), true
        );

        return COMMAND_CALLBACK_DONE;
      }, false
    );

    hide(list);
  }

  template <typename T, typename U>
  void Parameter<T, U>::setPresetHelpList() {
    Preset::applyHelp<T, U>(this);
    Preset::applyList<T, U>(this);
  }

  template <typename T, typename U>
  void Preset::File::applyCustomIn(
    Parameter<T, U> *owner,
    mt::CR_BOL isRequired,
    mt::CR<CODE_CALLBACK> callback
  ) {
    if (!owner) return;

    /**
     * This is a parameter that accepts filename as its input.
     * But the file itself can be any type of data.
     */
    Parameter<std::string, std::string> *in = owner->template add<std::string, std::string>(
      Langu::agePreset::getKeyword(PRESET_KEYWORD_IN),
      Langu::agePreset::getDescription(PRESET_KEYWORD_IN),
      callback
    );

    if (in) {
      in->registerAsInput();
      if (isRequired) in->makeRequired();
    }
  }

  template <typename T>
  void Preset::File::applyTextIn(
    Parameter<std::string, T> *owner,
    mt::CR_BOL isRequired
  ) {
    applyCustomIn(
      owner, isRequired,
      [](Command *self)->COMMAND_CALLBACK_CODE {
        bool found = false;
        std::string filename;

        // complete paths inside the input
        completePathWildcards(static_cast<Parameter<std::string, std::string>*>(self));

        // read multiple files
        for (int i = 0; i < static_cast<Parameter<std::string, std::string>*>(self)->input.plural.size(); i++) {
          filename = static_cast<Parameter<std::string, std::string>*>(self)->input.plural[i];

          if (mt::FS::is_regular_file(filename)) {
            found = true;

            // read file content
            static_cast<Parameter<std::string, T>*>(self->getParent())->input.plural.push_back(
              mt_uti::Scanner::readFileString(filename)
            );

            // ..and put it into parent data
            Langu::ageMessage::printResponse(
              SENTENCE_FILE_READ_STORED_TO_PARENT_INPUT
            );
          }
          else Langu::ageMessage::printTemplateResponse(
            SENTENCE_FILE_READ_NOT_FOUND, {filename}
          );
        }

        if (found || static_cast<Parameter<std::string, std::string>*>(self)->input.plural.empty()) {
          return COMMAND_CALLBACK_DONE;
        }

        return COMMAND_CALLBACK_ERROR;
      }
    );
  }

  template <typename T>
  COMMAND_CALLBACK_CODE Preset::File::useTextOut(
    Parameter<T, std::string> *owner,
    std::string filename
  ) {
    if (!filename.empty()) {
      owner->output.willCroppedDisplay(false);
      std::string outputText = owner->output.textify();
      owner->output.flushCroppedDisplay();

      if (!outputText.empty()) {
        BOOLEAN_INSTANT_QUESTION_CODE
          booleanInstantQuestionCode = BOOLEAN_INSTANT_QUESTION_NO;

        // existing file require verification to be overwritten
        if (mt::FS::is_regular_file(filename)) {

          booleanInstantQuestionCode = BooleanAddon::instantQuestion(
            SENTENCE_FILE_OVERWRITE_QUESTION,
            filename
          );

          if (booleanInstantQuestionCode == BOOLEAN_INSTANT_QUESTION_NO) {
            int counter = 0;
            std::string prefix = filename, suffix, numname;

            // separate the name and extension from the filename
            for (int i = filename.length() - 1; i >= 0; i--) {
              if (filename[i] == '.') {
                prefix = filename.substr(0, i);
                suffix = filename.substr(i);
                break;
              }
            }

            // trying to make a unique name with numbers in brackets
            do {
              numname = prefix + Langu::agePreset::fileOutBracketsForNumbering.first
                + std::to_string(counter) + Langu::agePreset::fileOutBracketsForNumbering.second + suffix;
              counter++;
            } while (mt::FS::is_regular_file(numname));

            filename = numname;
          }
        }

        // canceled
        if (booleanInstantQuestionCode == BOOLEAN_INSTANT_QUESTION_CANCELED) {
          return COMMAND_CALLBACK_CANCELED;
        }
        // write string vector to text file (yes/no)
        else if (mt_uti::Printer::writeFileString(
          outputText, filename, false
        )) {
          Langu::ageMessage::printTemplateResponse(
            SENTENCE_FILE_WRITE_SUCCEED, {filename}
          );

          return COMMAND_CALLBACK_DONE;
        }
      }
      else Langu::ageMessage::printTemplateResponse(
        SENTENCE_EMPTY_OUTPUT_NAMED, {owner->getKeyword()}
      );
    }

    return COMMAND_CALLBACK_ERROR;
  }

  template <typename T, typename U>
  void Preset::File::applyCustomOut(
    Parameter<T, U> *owner,
    mt::CR_BOL isRequired,
    mt::CR<CODE_CALLBACK> callback
  ) {
    if (!owner) return;

    Parameter<std::string, std::string> *out = owner->template add<std::string, std::string>(
      Langu::agePreset::getKeyword(PRESET_KEYWORD_OUT),
      Langu::agePreset::getDescription(PRESET_KEYWORD_OUT),
      callback
    );

    if (out) {
      out->registerAsOutput();
      if (isRequired) out->makeRequired();
    }
  }

  template <typename T>
  void Preset::File::applyTextOutFallback(
    Parameter<T, std::string> *owner,
    mt::CR_BOL isRequired
  ) {
    applyCustomOut(
      owner, isRequired,
      [](Command *self)->COMMAND_CALLBACK_CODE {
        std::string filename = static_cast<Parameter<std::string, std::string>*>(self)->input.current;

        if (filename.empty()) {

          // set filename with file-in last argument
          self->forEach(
            [&](mt_ds::LinkedList *current)->bool {

              if (static_cast<Command*>(current)->getKeyword()
                == Langu::agePreset::getKeyword(PRESET_KEYWORD_IN)
              ) {
                filename = static_cast<Parameter<std::string, std::string>*>(current)->input.current;
                return false;
              }

              return true;
            }
          );

          // set filename with program keyword
          if (filename.empty()) {
            filename = static_cast<Command*>(self->getRoot())->getKeyword()
              + Langu::agePreset::fileOutDefaultExtension;
          }
        }

        // write to filename
        COMMAND_CALLBACK_CODE callbackCode = useTextOut(
          static_cast<Parameter<T, std::string>*>(self->getParent()),
          filename
        );

        // file write failed message
        if (callbackCode == COMMAND_CALLBACK_ERROR) {
          Langu::ageMessage::printTemplateResponse(
            SENTENCE_FILE_WRITE_FAILURE, {filename}
          );
        }

        return callbackCode;
      }
    );
  }

  template <typename T>
  void Preset::File::applyTextOutOptional(Parameter<T, std::string> *owner) {
    applyCustomOut(
      owner, false,
      [](Command *self)->COMMAND_CALLBACK_CODE {

        // write to filename of this recent input
        useTextOut(
          static_cast<Parameter<T, std::string>*>(self->getParent()),
          static_cast<Parameter<std::string, std::string>*>(self)->input.current
        );

        return COMMAND_CALLBACK_DONE;
      }
    );
  }

  template <typename T, typename U>
  void Preset::ColorSet::apply(Parameter<T, U> *owner) {
    if (!owner) return;

    Parameter<bool, std::string> *colorSet = owner->template add<bool, std::string>(
      Langu::agePreset::getKeyword(PRESET_KEYWORD_COLOR_SET),
      Langu::agePreset::getDescription(PRESET_KEYWORD_COLOR_SET),
      [](Command *self)->COMMAND_CALLBACK_CODE {
        ColorSet::print();
        return COMMAND_CALLBACK_DONE;
      }, false
    );

    hide(colorSet);
  }
}

#endif // __CLI_MENU__PRESET_TPP__