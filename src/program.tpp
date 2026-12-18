#ifndef __CLI_MENU__PROGRAM_TPP__
#define __CLI_MENU__PROGRAM_TPP__

namespace cli_menu {

  template <typename T, typename U>
  Program<T, U> *Program<T, U>::create(
    mt::CR_STR keyword_in,
    const ProgramAbout &about_in,
    mt::CR<CODE_CALLBACK> callback_in
  ) {
    Program<T, U> *program = new Program<T, U>(
      keyword_in, about_in, callback_in
    );

    program->setPresetHelpList();
    return program;
  }

  template <typename T, typename U>
  void Program<T, U>::run(mt::CR_INT argc, char *argv[]) {

    // register signal handler for Ctrl+C (SIGINT)
    Control::registerInterruptedCtrlC();

    // in case this method is called more than once
    Command::raws.clear();

    // skip the first 'argv' which is unpredictable executable filename
    for (int i = argc - 1; i > 0; i--) {
      Command::raws.push_back(argv[i]);
    }

    // set all descendants children pointed at start node
    Command::traverse(
      [](mt_ds::LinkedList *ll_current)->bool {
        mt_ds::GeneralTree *gt_current = static_cast<mt_ds::GeneralTree*>(ll_current);

        // find first ortho child
        if (gt_current->resetPointer()) {

          // also applies to current as pseudo
          gt_current->setPointer(
            static_cast<Command*>(gt_current->getChildren())
            ->findEach([&](Command *current)->bool {
              return !current->isPseudo();
            })
          );
        }

        return true;
      }
    );

    /** Start Recursion */

    Command *lastNode = Command::match();
    CONLOR_CODE footnoteConlor;
    bool stopped = false;

    while (true) {
      if (lastNode->getStatusCode() == COMMAND_PSEUDO) {
        footnoteConlor = CONLOR_HINT;
        stopped = true;
      }
      else if (lastNode->getStatusCode() == COMMAND_TERMINATED) {
        Langu::ageMessage::printResponse(SENTENCE_PROGRAM_TERMINATED);
        footnoteConlor = CONLOR_CANCEL;
        stopped = true;
      }
      else if (lastNode->getStatusCode() == COMMAND_DONE) {
        printWelcome(lastNode);
        footnoteConlor = CONLOR_CORRECT;
        Langu::ageMessage::printResponse(SENTENCE_PROGRAM_DONE);
      }
      else if (lastNode->getStatusCode() == COMMAND_CANCELED) {
        footnoteConlor = CONLOR_CANCEL;
        Langu::ageMessage::printResponse(SENTENCE_PROGRAM_CANCELED);
      }
      else if (lastNode->getStatusCode() == COMMAND_ERROR) {
        printWelcome(lastNode);
        footnoteConlor = CONLOR_ERROR;
        Langu::ageMessage::printResponse(SENTENCE_PROGRAM_ERROR);
      }

      if (stopped) break;

      // print footnote
      if (Langu::ageMessage::hasFootnote()) {
        Console::logResponse(footnoteConlor, Langu::ageMessage::getFootnote());
      }

      // dialog continued to the last node
      if (lastNode->isDialogued()) lastNode = lastNode->dialog();
      // match only (no dialog)
      else break;
    }

    // delete this and its descendants
    this->destroy();
  }

  template <typename T, typename U>
  void Program<T, U>::printWelcome(Command *lastNode) {
    static bool displayed = false;

    if (!displayed && lastNode->isDialogued()) {
      displayed = true;
      Command *root = static_cast<Command*>(this->getRoot());

      // keyword
      Console::logString(
        Langu::ageMessage::getWelcomeToString() + ' ' +
        mt_uti::StrTool::copyStringToUppercase(root->getKeyword()) + '\n',
        Console::messageColors[CONLOR_TITLE]
      );

      // description
      Console::logItalicString(
        root->getDescription() + '\n',
        Console::messageColors[CONLOR_DESCRIPTION]
      );
    }
  }
}

#endif // __CLI_MENU__PROGRAM_TPP__