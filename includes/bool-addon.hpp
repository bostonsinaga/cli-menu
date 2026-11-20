#ifndef __CLI_MENU__BOOL_ADDON_HPP__
#define __CLI_MENU__BOOL_ADDON_HPP__

#include "control.hpp"

namespace cli_menu {

  enum BOOLEAN_INSTANT_QUESTION_CODE {
    BOOLEAN_INSTANT_QUESTION_NO,
    BOOLEAN_INSTANT_QUESTION_YES,
    BOOLEAN_INSTANT_QUESTION_CANCELED
  };

  class BooleanAddon final {
  public:
    BooleanAddon() = delete;

    struct OutputStringRepresentation {
      inline static bool active = true;
      inline static size_t termsIndex = 0;
    };

    // extended booleanizer test with controllers accepted
    static mt_uti::BOOLEANIZER_CODE controllerTest(mt::CR_STR rawstr);

    // interface ask yes or no (cancelable)
    static BOOLEAN_INSTANT_QUESTION_CODE instantQuestion(
      const SENTENCE_CODE &responseCode,
      mt::CR_STR replacementText
    );
  };
}

#endif // __CLI_MENU__BOOL_ADDON_HPP__