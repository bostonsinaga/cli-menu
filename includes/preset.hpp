#ifndef __CLI_MENU__PRESET_HPP__
#define __CLI_MENU__PRESET_HPP__

#include "parameter.hpp"

namespace cli_menu {

  class Preset final {
  private:
    // set command to pseudo, sterilized, and has no data
    static void hide(Command *command);

  public:
    /** These are owned by all commands by default */

    template <typename T, typename U>
    static void applyHelp(Parameter<T, U> *owner);

    template <typename T, typename U>
    static void applyList(Parameter<T, U> *owner);

    /** File I/O Operations */
    class File final {
    private:
      // get multiple filenames from wildcard pattern
      static void completePathWildcards(Parameter<std::string, std::string> *param);

      /**
       * Write output string into a text file.
       * Used as part of the 'applyTextOut..' callback.
       */
      template <typename T>
      static COMMAND_CALLBACK_CODE useTextOut(
        Parameter<T, std::string> *owner,
        std::string filename
      );

    public:
      /**
       * Read text file with custom handler.
       */
      template <typename T, typename U>
      static void applyCustomIn(
        Parameter<T, U> *owner,
        mt::CR_BOL isRequired,
        mt::CR<CODE_CALLBACK> callback
      );

      /**
       * Text file reader preset (can read multiple files).
       * Accept wildcards to get multiple files.
       * 
       * If 'isRequired' is false and filename is not provided,
       * the callback will return true without displaying error message.
       */
      template <typename T>
      static void applyTextIn(
        Parameter<std::string, T> *owner,
        mt::CR_BOL isRequired
      );

      /**
       * Write text file with custom handler.
       */
      template <typename T, typename U>
      static void applyCustomOut(
        Parameter<T, U> *owner,
        mt::CR_BOL isRequired,
        mt::CR<CODE_CALLBACK> callback
      );

      /**
       * Text file writer preset.
       * 
       * Only write to the last filename of 'PRESET_OUT' argument.
       * If it not provided ('isRequired' is false), the last argument of 'PRESET_IN' will be used.
       * If still not provided, the program keyword will be used as the filename
       * with 'fileOutDefaultExtension' as its extension.
       */
      template <typename T>
      static void applyTextOutFallback(
        Parameter<T, std::string> *owner,
        mt::CR_BOL isRequired
      );

      /**
       * Text file writer preset.
       * 
       * If filename is not provided, the callback will return true
       * without creating file and without displaying error message.
       * 
       * The node will not be required.
       */
      template <typename T>
      static void applyTextOutOptional(Parameter<T, std::string> *owner);
    };

    /**
     * For displaying color presets.
     * Show their names and RGB values.
     */
    class ColorSet final {
    public:
      inline static int spacing = 1;

    private:
      static Color highlights[COLORS_TOTAL];

      static mt::PAIR2<std::string, size_t> stringify(
        const COLOR_CODE &code,
        mt::CR<Color> foreground,
        mt::CR<Color> background
      );

      static void print();

      inline static std::string getSpacing() {
        return std::string(spacing, ' ');
      }

    public:
      // this owned by a 'Program' by default
      template <typename T, typename U>
      static void apply(Parameter<T, U> *owner);
    };
  };
}

#include "preset.tpp"
#endif // __CLI_MENU__PRESET_HPP__