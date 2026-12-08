#ifndef __CLI_MENU__BOOL_ADDON_CPP__
#define __CLI_MENU__BOOL_ADDON_CPP__

#include "bool-addon.hpp"

namespace cli_menu {

  mt_uti::BOOLEANIZER_CODE BooleanAddon::controllerTest(mt::CR_STR rawstr) {

    // booleanizer test
    mt_uti::BOOLEANIZER_CODE code = Langu::ageBooleanizer::test(rawstr);

    if (code == mt_uti::BOOLEANIZER_OTHER) {
      // controllers as yes
      if (Control::childrenEnterTest(rawstr) ||
        Control::childrenExecuteTest(rawstr) ||
        Control::neighborNextTest(rawstr)
      ) {
        code = mt_uti::BOOLEANIZER_TRUE;
      }
      // controller as no
      else if (Control::neighborPreviousTest(rawstr)) {
        code = mt_uti::BOOLEANIZER_FALSE;
      }
      // forbidden controllers
      else if (Control::stringIsController(rawstr)) {
        Langu::ageMessage::printTemplateResponse(
          SENTENCE_FORBIDDEN_CONTROLLER, {rawstr}
        );
      }
      // unknown value
      else Langu::ageMessage::printTemplateResponse(
        SENTENCE_UNKNOWN_VALUE, {Console::LimitedText::trim(rawstr)}
      );
    }

    return code;
  }

  BOOLEAN_INSTANT_QUESTION_CODE BooleanAddon::instantQuestion(
    const SENTENCE_CODE &responseCode,
    mt::CR_STR replacementText
  ) {
    std::string rawstr;

    Langu::ageMessage::printTemplateResponse(
      responseCode, {replacementText}, true
    );

    while (Control::cinDialogInput(rawstr, true)) {
      // cancel
      if (Control::backToParentTest(rawstr) ||
        Control::backToRootTest(rawstr) ||
        Control::quitProgramTest(rawstr)
      ) {
        break;
      }
      // show help
      else if (Control::commandHelpTest(rawstr) ||
        Control::controllerListTest(rawstr)
      ) {
        Control::printBooleanAvailableValues(true, Console::IndentBranched());
      }
      // show list
      else if (Control::childrenListTest(rawstr)) {
        Control::printBooleanAvailableValues(false, Console::IndentSticked());
      }
      else {
        mt_uti::BOOLEANIZER_CODE code = BooleanAddon::controllerTest(rawstr);

        // no
        if (code == mt_uti::BOOLEANIZER_FALSE) {
          return BOOLEAN_INSTANT_QUESTION_NO;
        }
        // yes
        else if (code == mt_uti::BOOLEANIZER_TRUE) {
          return BOOLEAN_INSTANT_QUESTION_YES;
        }
      }
    }

    return BOOLEAN_INSTANT_QUESTION_CANCELED;
  }
}

#endif // __CLI_MENU__BOOL_ADDON_CPP__