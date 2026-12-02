#ifndef __CLI_MENU__COMMAND_HPP__
#define __CLI_MENU__COMMAND_HPP__

#include "clipboard.hpp"
#include "control.hpp"
#include "data.hpp"

namespace cli_menu {

  // callback status codes
  enum COMMAND_CODE {
    COMMAND_ERROR,
    COMMAND_DONE,
    COMMAND_CANCELED,
    COMMAND_TERMINATED,
    COMMAND_PSEUDO,
    COMMAND_ONGOING
  };

  // parsing phase codes
  enum COMMAND_PHASE_CODE {
    COMMAND_PHASE_MATCH,
    COMMAND_PHASE_DIALOG,
    COMMAND_PHASE_MATCH_IN_DIALOG
  };

  // callback return codes
  enum COMMAND_CALLBACK_CODE {
    COMMAND_CALLBACK_ERROR,
    COMMAND_CALLBACK_DONE,
    COMMAND_CALLBACK_CANCELED
  };

  class Command;

  typedef std::function<COMMAND_CALLBACK_CODE(Command*)> CODE_CALLBACK;
  typedef std::function<void(Command*)> VOID_CALLBACK;
  typedef std::function<bool(Command*)> BOOL_CALLBACK;

  class Command : public mt_ds::GeneralTree {
  protected:
    inline static CODE_CALLBACK defaultCallback = [](Command *self)
    ->COMMAND_CALLBACK_CODE {
      return COMMAND_CALLBACK_DONE;
    };

  private:
    int pseudosCount = 0;
    inline static constexpr int totalCommandCodes = 6;

    bool editing = true,
      pseudo = false,
      strict = false,
      dialogued = true,
      propagation = true,
      asInput = false,
      asOutput = false;

    // current parsing phase code
    inline static COMMAND_PHASE_CODE phaseCode = COMMAND_PHASE_MATCH;

    // this code always set before moving to another command
    COMMAND_CODE statusCode = COMMAND_ONGOING;

    // return false to stop the program
    CODE_CALLBACK callback = Command::defaultCallback;

    // prohibit controllers after match
    inline static bool interruptionDialogued = false;

    // on first time call dialog
    inline static bool onceDialogued = false;

    /**
     * Invoke input or output callbacks.
     * Will return 'COMMAND_CALLBACK_DONE' by default
     * if there is no 'asInput' or 'asOutput' condition from the children.
     */
    COMMAND_CALLBACK_CODE forEachInOutCallbacks(
      mt::CR<BOOL_CALLBACK> asWhatCallback
    );

    /**
     * Invoke input-process-output callbacks.
     * Will return 'COMMAND_CALLBACK_DONE' by default
     * if this has no callback and no children with 'asInput' and 'asOutput' conditions.
     */
    COMMAND_CALLBACK_CODE triggerCallbacks();

    // return this command with its status set
    Command *setStatus(mt::CR<COMMAND_CODE> code);

    // after dialog interactions
    Command *igniteCallbacks();
    Command *backTo(mt_ds::GeneralTree *topCommand);
    Command *enter();
    Command *execute();
    Command *goDown(mt::CR_STR raw);
    Command *goToNeighbor(mt::CR<DIRECTION> direction);

    /**
     * Check whether strict parent has incomplete required child.
     * If so, print error and return the first found.
     */
    Command *strictParentHasRequired();

    // an error message in dialog when switching mode / moving position
    void printInterruptionDialoguedResponse();

    // raw is expected as e.g. '--foo' or '-goo'
    bool testHyphens(mt::CR_STR raw) {
      return hyphens + keyword == raw;
    }

    /** Undo & Redo */

    enum UNREDO_DIRECTION { UNREDO_BACKWARD, UNREDO_FORWARD };
    inline static mt::STK<Command*> unredos[2];

    void remember() { Command::unredos[UNREDO_BACKWARD].push(this); }
    Command *unredo(mt::CR<UNREDO_DIRECTION> dir);

  protected:
    // changeable and initial reference of input status
    mt::PAIR_BOL required = {false, false};
    bool filled = false;

    bool sterilized = false;
    std::string hyphens, keyword, description;
    STRINGIFIED_TYPE_COMMAND_CODE stringifiedTypeIndex;

    /**
     * Reversed string vector.
     * Accessed from behind and immediately 'pop_back()'.
     */
    inline static mt::VEC_STR raws = {};

    // only constructable via 'Parameter' inheritors
    Command(
      mt::CR_STR keyword_in,
      mt::CR_STR description_in,
      mt::CR<CODE_CALLBACK> callback_in
    );

    /**
     * The number of children is reduced by the
     * number of pseudo-commands to ignoring them.
     */
    bool hasChildren() {
      return numberOfChildren() - pseudosCount > 0;
    }

    /** End user generated data */

    virtual void clipboardInputPaste(mt::CR_BOL sliced) {}
    virtual void clipboardOutputCopy() {}
    virtual void selectInputDown() {}
    virtual void selectInputUp() {}
    virtual void selectOutputDown() {}
    virtual void selectOutputUp() {}
    virtual void printInput(mt::CR_BOL withDesignedSticked) {}
    virtual void printOutput(mt::CR_BOL withDesignedSticked) {}
    virtual void printChildrenInputs() {}
    virtual void printChildrenOutputs() {}
    virtual void resetInput(mt::CR_BOL withMessage) {}
    virtual void resetOutput(mt::CR_BOL withMessage) {}
    virtual void resetDescendantInputs() {}
    virtual void resetDescendantOutputs() {}
    virtual void strargv(mt::CR_VEC_STR rawstrs, mt::CR_BOL sliced) {}

  public:
    Command() = delete;

    /**
     * Displayed at the tail of keyword for data status.
     * Empty data will not display it.
     */
    inline static std::string
      requiredIndicator = "*",
      filledIndicator = "+";

    // stringified type inside the brackets
    inline static char stringifiedTypeBrackets[2] = {'[', ']'};

    /**
     * Entry point to dialog interactions.
     * The 'raws' only expected as keywords or arguments.
     * Note that the 'keyword' is case sensitive.
     */
    Command *match();

    // extended runtime input
    Command *dialog();

    // find one desired command in this level with given condition
    Command *findEach(
      mt::CR<BOOL_CALLBACK> condition,
      mt::CR<DIRECTION> direction = RIGHT
    );

    // member variable access
    const bool isRequired() const { return required.first; }
    const std::string getHyphens() const { return hyphens; }
    const std::string getKeyword() const { return keyword; }
    const std::string getDescription() const { return description; }
    const COMMAND_CODE getStatusCode() const { return statusCode; };

    // return first found
    Command *getChildByKeyword(
      mt::CR_STR keySearch,
      mt::CR<DIRECTION> direction = RIGHT
    );

    // find all commands that have keyword similar to search keywords
    mt::UNORMAP_STR<mt::VEC<Command*>> getChildrenByKeywords(
      mt::CR_VEC_STR keySearches,
      mt::CR<DIRECTION> direction = RIGHT
    );

    /**
     * Will not open dialog to complete the required.
     * Directly display the callback status.
     */
    void noDialogued() { dialogued = false; }
    bool isDialogued() const { return dialogued; }

    /**
     * Prevent 'igniteCallbacks' from bubbling callbacks to the root.
     * Make this will only call its input-process-output callbacks.
     */
    void noPropagation() { propagation = false; }
    bool isPropagation() const { return propagation; }

    /**
     * Make this will not appeared in help and list controls.
     * On command selection in parent dialog, will make this
     * invoke its callbacks without moving from the parent to itself.
     * 
     * Make this also cannot entered with 'enterTest',
     * 'nextTest', or 'previousTest' in dialog.
     * 
     * DOES NOT APPLY TO THE ROOT.
     */
    void makePseudo();
    bool isPseudo() const { return pseudo; }

    /**
     * Make arguments must be provided explicitly
     * to be able to call the 'igniteCallbacks'.
     * Only applies to non-pseudo commands.
     */
    void makeRequired() {
      if (!pseudo) required = { true, true };
    }

    /**
     * Make all the required descendants must be
     * completed to be able to call the 'igniteCallbacks'.
     */
    void makeStrict() { strict = true; }

    /**
     * Make this cannot have children
     * and the existing can be deleted.
     */
    void makeSterilized(mt::CR_BOL becomeLeaf = false);

    /**
     * Make parent call this callback
     * before or after its own callback.
     */
    void registerAsInput();  // before
    void registerAsOutput(); // after

    /** Display information about this command */

    // accumulate keywords up to root
    std::string generateSequentialRootNames();

    // print keyword, description, and children keywords
    void printHelp();

    /**
     * Print keyword and type.
     * Can display required or filled indicators.
     */
    void printKeyword(
      mt::CR<CONLOR_CODE> consoleCode,
      mt::CR<Console::Indent> indent
    );

    // print children keywords
    void printList(
      mt::CR<CONLOR_CODE> consoleCode,
      mt::CR<Console::Indent> indent,
      mt::CR_BOL displayAtLeafWarning
    );
  };
}

#endif // __CLI_MENU__COMMAND_HPP__