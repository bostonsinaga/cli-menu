#ifndef __CLI_MENU__DATA_HPP__
#define __CLI_MENU__DATA_HPP__

#include "bool-addon.hpp"

namespace cli_menu {

  typedef mt::ARR<CONLOR_CODE, 2> ConlorHighlightCodeSet;

  inline static ConlorHighlightCodeSet
    ConlorHighlightSticked { CONLOR_LIST, CONLOR_HIGHLIGHT },
    ConlorHighlightBranched { CONLOR_DESCRIPTION, CONLOR_HIGHLIGHT };

  template <class T>
  class Data {
  private:
    inline static mt::STK_BOL displayingStack;
    inline static mt::STK_STR separatorStack;

  protected:
    size_t index = 0;
    inline static bool displaying = false;
    inline static std::string separator = "\n";

    template <typename>
    friend class Data;

  public:
    T defval = T();
    mt::VEC<T> plural;

    virtual mt::VEC_STR stringify();
    std::string textify();

    std::string colorize(
      mt::CR_VEC_STR vecstr,
      mt::CR<ConlorHighlightCodeSet> conlorSet
    );

    bool select(mt::CR_INT direction);
    size_t current() const { return index; }
    T &selected() { return plural.empty() ? defval : plural[index]; }

    void willCroppedDisplay(mt::CR_BOL condition);
    void flushCroppedDisplay();
    void changeSeparator(mt::CR_STR sign);
    void flushSeparator();

    void print(
      mt::CR<Console::Indent> indent,
      mt::CR<ConlorHighlightCodeSet> conlorSet
    );
  };
}

#include "data.tpp"
#endif // __CLI_MENU__DATA_HPP__