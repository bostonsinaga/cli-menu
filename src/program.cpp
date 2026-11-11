#ifndef __CLI_MENU__PROGRAM_CPP__
#define __CLI_MENU__PROGRAM_CPP__

#include "program.hpp"

namespace cli_menu {

  ProgramVersion::ProgramVersion(
    mt::CR_INT major_in,
    mt::CR_INT minor_in,
    mt::CR_INT patch_in
  ) {
    major = major_in;
    minor = minor_in;
    patch = patch_in;
  }

  std::string ProgramVersion::stringify() const {
    return std::to_string(major) + '.'
    + std::to_string(minor) + '.'
    + std::to_string(patch);
  }

  ProgramAbout::ProgramAbout(
    mt::CR_STR description_in,
    mt::CR_STR author_in,
    mt::CR_STR url_in,
    const ProgramVersion &version_in
  ) {
    description = description_in;
    author = author_in;
    url = url_in;
    version = version_in;
  }

  std::string ProgramAbout::stringify() const {
    return description + '\n'
    + Langu::ageProgram::getLabel(PROGRAM_LABEL_VERSION) + ": " + version.stringify() + '\n'
    + Langu::ageProgram::getLabel(PROGRAM_LABEL_AUTHOR) + ": " + author + '\n'
    + Langu::ageProgram::getLabel(PROGRAM_LABEL_LINK) + ": " + url;
  }
}

#endif // __CLI_MENU__PROGRAM_CPP__