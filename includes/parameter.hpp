#ifndef __CLI_MENU__TYPE_HPP__
#define __CLI_MENU__TYPE_HPP__

#include "command.hpp"

namespace cli_menu {

  template <typename T>
  concept PARAM_NUMBER =
    std::is_same_v<T, int> || std::is_same_v<T, short> ||
    std::is_same_v<T, long> || std::is_same_v<T, long long> ||
    std::is_same_v<T, unsigned int> || std::is_same_v<T, unsigned short> ||
    std::is_same_v<T, unsigned long> || std::is_same_v<T, unsigned long long> ||
    std::is_same_v<T, float> || std::is_same_v<T, double> || std::is_same_v<T, long double>;

  template <typename T>
  concept PARAM_BOOL = std::is_same_v<T, bool>;

  template <typename T>
  concept PARAM_CHAR = std::is_same_v<T, char> || std::is_same_v<T, unsigned char>;

  template <typename T>
  concept PARAM_STRING = std::is_same_v<T, std::string>;

  template <typename T>
  concept PARAM_TEXT = PARAM_CHAR<T> || PARAM_STRING<T>;

  /** ANY PARAMETER */

  template <class T, class U>
  class Parameter : public Command {
  protected:
    /**
     * Usable for clipboard copy of non-string
     * type into string version of it.
     */
    std::string outputStringRepresentation;

    Parameter(
      mt::CR_STR keyword_in,
      mt::CR_STR description_in,
      mt::CR<CODE_CALLBACK> calback_in
    );

    virtual void init();

    /** Input & Output Methods */

    bool hasOutput();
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
}

#include "parameter.tpp"
#endif // __CLI_MENU__TYPE_HPP__