#include "cli-menu.hpp"
#include "read.hpp"
#include "write.hpp"
#include "filter.hpp"

int main(int argc, char *argv[]) {

  // main menu
  cm::Program<bool, int> *cli_log = cm::Program<bool, int>::create(
    "log",
    cm::ProgramAbout(
      "Logging set of IDs, names, and values",
      "Boston Sinaga",
      "https://github.com/bostonsinaga/cli-menu",
      cm::ProgramVersion(1, 0, 0)
    )
  );

  // partial initializations
  cm::Parameter<std::string, std::string> *cli_read = initRead(cli_log);
  initWrite(cli_log);
  initFilter(cli_log, cli_read);

  cli_log->run(argc, argv);
  return 0;
}
