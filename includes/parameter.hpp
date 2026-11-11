#ifndef __CLI_MENU__TYPE_HPP__
#define __CLI_MENU__TYPE_HPP__

#include "command.hpp"

namespace cli_menu {

  /** ANY PARAMETER */

  template <class T, class U>
  class Parameter : public Command {
  protected:
    Parameter(
      mt::CR_STR keyword_in,
      mt::CR_STR description_in,
      mt::CR<CODE_CALLBACK> calback_in
    );

    virtual void init();

    /** Input & Output Methods */

    void resetRequiredFilled(mt::CR_BOL withMessage);
    void clipboardInputPaste(mt::CR_BOL sliced) override;
    void clipboardOutputCopy() override;
    void selectInputDown() override;
    void selectInputUp() override;
    void selectOutputDown() override;
    void selectOutputUp() override;
    void printInput(mt::CR_BOL withDesignedSticked) override;
    void printOutput(mt::CR_BOL withDesignedSticked) override;
    void resetInput(mt::CR_BOL withMessage) override;
    void resetOutput(mt::CR_BOL withMessage) override;
    void xstrargv(mt::CR_VEC<T> invec);

    void strargv(
      mt::CR_VEC_STR rawstrs,
      mt::CR_BOL sliced
    ) override;

    void displayChildrenData(mt::CR_BOL inputOrOutput);
    void cleanDescendantData(mt::CR_BOL inputOrOutput);

    void printChildrenInputs() override {
      displayChildrenData(true);
    }

    void printChildrenOutputs() override {
      displayChildrenData(false);
    }

    void resetDescendantInputs() override {
      cleanDescendantData(true);
    }

    void resetDescendantOutputs() override {
      cleanDescendantData(false);
    }

    /**
     * Avoid keyword duplication (will destroy existing child
     * if the keyword is the same as the new child keyword).
     * 
     * If this is sterilized, the new child cannot replace
     * the same keyword or even be added as a child.
     */
    void replaceExistingChildByKeyword(Command *newChild);

    template <typename, typename>
    friend class Parameter;

  public:
    Data<T> input;
    Data<U> output;

    // add generated and returned parameter as this child
    template <typename V, typename W>
    Parameter<V, W> *add(
      mt::CR_STR keyword_in,
      mt::CR_STR description_in,
      mt::CR<CODE_CALLBACK> calback_in = Command::defaultCallback,
      mt::CR_BOL applyPresetHelpList = true
    );

    // will be defined in 'preset.cpp'
    void setPresetHelpList();
  };

  /** BOOLEAN ADD-ON */

  enum BOOLEAN_INSTANT_QUESTION_CODE {
    BOOLEAN_INSTANT_QUESTION_NO,
    BOOLEAN_INSTANT_QUESTION_YES,
    BOOLEAN_INSTANT_QUESTION_CANCELED
  };

  class BooleanAddon final {
  public:
    BooleanAddon() = delete;

    // extended booleanizer test with controllers accepted
    static mt_uti::BOOLEANIZER_CODE controllerTest(mt::CR_STR rawstr);

    // interface ask yes or no (cancelable)
    static BOOLEAN_INSTANT_QUESTION_CODE instantQuestion(
      const SENTENCE_CODE &responseCode,
      mt::CR_STR replacementText
    );
  };
}

#include "parameter.tpp"
#endif // __CLI_MENU__TYPE_HPP__