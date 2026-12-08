#ifndef __CLI_MENU__CONTROL_HPP__
#define __CLI_MENU__CONTROL_HPP__

#include <atomic>
#include "language.hpp"

namespace cli_menu {

  // the 'CONTROL_CODE' enum defined in 'language.hpp'
  class Control {
  private:
    inline static CONTROL_CODE sharedEnum = CONTROL_UNKNOWN;

    /**
     * Uppercase symbol that have a different code from its left lowercase symbol
     * will be 1 level below it when displayed in the 'printAbbreviations' method.
     */
    inline static const std::string symbols[CONTROL_TOTAL][2] = {
      {":h", ":H"}, // CONTROL_COMMAND_HELP
      {":l", ":L"}, // CONTROL_CHILDREN_LIST
      {":?",   ""}, // CONTROL_CONTROLLER_LIST
      {":_",   ""}, // CONTROL_CLEAR_SCREEN
      {":>",   ""}, // CONTROL_NEIGHBOR_NEXT
      {":<",   ""}, // CONTROL_NEIGHBOR_PREVIOUS
      {":-",   ""}, // CONTROL_DATA_SELECT_UP
      {":+",   ""}, // CONTROL_DATA_SELECT_DOWN
      {":e", ":E"}, // CONTROL_CHILDREN_ENTER
      {":f", ":F"}, // CONTROL_CHILDREN_EXECUTE
      {":m", ":M"}, // CONTROL_SWITCH_TO_MODIFIER
      {":s", ":S"}, // CONTROL_SWITCH_TO_SELECTOR
      {":i", ":I"}, // CONTROL_SWITCH_TO_INPUT
      {":o", ":O"}, // CONTROL_SWITCH_TO_OUTPUT
      {":v", ":V"}, // CONTROL_VIEW_DATA_THIS
      {":w", ":W"}, // CONTROL_VIEW_DATA_CHILDREN
      {":d", ":D"}, // CONTROL_DROP_DATA_SELECTED
      {":r", ":R"}, // CONTROL_RESET_DATA_THIS
      {":k", ":K"}, // CONTROL_RESET_DATA_DESCENDANTS
      {":c", ":C"}, // CONTROL_COPY_OUTPUT
      {":p", ":P"}, // CONTROL_PASTE_UNSLICED_INPUT
      {":u", ":U"}, // CONTROL_PASTE_SLICED_INPUT
      {":z", ":Z"}, // CONTROL_NODE_LEVEL_UNDO
      {":y", ":Y"}, // CONTROL_NODE_LEVEL_REDO
      {":b", ":B"}, // CONTROL_BACK_TO_PARENT
      {":x", ":X"}, // CONTROL_BACK_TO_ROOT
      {":q", ":Q"}  // CONTROL_QUIT_PROGRAM
    };

    // find 'symbols' pattern in 'rawstr'
    static CONTROL_CODE whitespacesCheck(mt::CR_STR rawstr);

    // use an atomic boolean to signal an interrupt
    inline static std::atomic<bool> INTERRUPTED_CTRL_C = false;

  public:
    Control() = delete;

    static bool commandHelpTest(mt::CR_STR rawstr);
    static bool childrenListTest(mt::CR_STR rawstr);
    static bool controllerListTest(mt::CR_STR rawstr);
    static bool clearScreenTest(mt::CR_STR rawstr);
    static bool neighborNextTest(mt::CR_STR rawstr);
    static bool neighborPreviousTest(mt::CR_STR rawstr);
    static bool dataSelectUpTest(mt::CR_STR rawstr);
    static bool dataSelectDownTest(mt::CR_STR rawstr);
    static bool childrenEnterTest(mt::CR_STR rawstr);
    static bool childrenExecuteTest(mt::CR_STR rawstr);
    static bool switchToModifierTest(mt::CR_STR rawstr);
    static bool switchToSelectorTest(mt::CR_STR rawstr);
    static bool switchToInputTest(mt::CR_STR rawstr);
    static bool switchToOutputTest(mt::CR_STR rawstr);
    static bool viewDataThisTest(mt::CR_STR rawstr);
    static bool viewDataChildrenTest(mt::CR_STR rawstr);
    static bool dropDataSelectedTest(mt::CR_STR rawstr);
    static bool resetDataThisTest(mt::CR_STR rawstr);
    static bool resetDataDescendantsTest(mt::CR_STR rawstr);
    static bool copyOutputTest(mt::CR_STR rawstr);
    static bool pasteUnslicedInputTest(mt::CR_STR rawstr);
    static bool pasteSlicedInputTest(mt::CR_STR rawstr);
    static bool nodeLevelUndoTest(mt::CR_STR rawstr);
    static bool nodeLevelRedoTest(mt::CR_STR rawstr);
    static bool backToParentTest(mt::CR_STR rawstr);
    static bool backToRootTest(mt::CR_STR rawstr);
    static bool quitProgramTest(mt::CR_STR rawstr);
    static bool stringIsController(mt::CR_STR rawstr);

    static void printAbbreviations(
      mt::CR_BOL withHeader,
      mt::CR<Console::Indent> indent
    );

    static void printBooleanAvailableValues(
      mt::CR_BOL withHeader,
      mt::CR<Console::Indent> indent
    );

    static const CONTROL_CODE& getSharedEnum() {
      return sharedEnum;
    }

    /**
     * INTERRUPTED 'CTRL+C' INTERACTIONS
     * The 'editing' parameter, defined in 'Command::editing',
     * is used to switch between edit and select modes.
     * In this class, it serves to distinguish the theme.
     */

    // decorated input interface
    static bool cinDialogInput(
      std::string &buffer,
      mt::CR_BOL editing
    );

    // to prevent infinite loop after pressing 'Ctrl+C'
    static void setInterruptedCtrlC(int);
    static void registerInterruptedCtrlC();
  };
}

#endif // __CLI_MENU__CONTROL_HPP__