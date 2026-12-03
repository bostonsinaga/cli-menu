void initFilter(
  cm::Program<bool, int> *cli_log,
  cm::Parameter<std::string, std::string> *&cli_read
) {
  cm::Parameter<std::string, std::string> *cli_filter = cli_log->template
  add<std::string, std::string>(
    "filter",
    "Filter read words that contain given input",
    [&](cm::Command *self)->cm::COMMAND_CALLBACK_CODE {

      // convert base to derived
      cm::Parameter<std::string, std::string> *parself = (
        static_cast<cm::Parameter<std::string, std::string>*>(self)
      );

      parself->output.plural.clear();

      // separate from whitespaces
      mt::VEC_STR words = mt_uti::StrTool::whitespaceSlice(
        cli_read->input.selected()
      );

      // filtering 'cli_read' input strings
      for (mt::CR_STR str : words) {
        if (str.find(parself->input.selected()) != std::string::npos) {
          parself->output.plural.push_back(str);
        }
      }

      cm::Langu::ageMessage::setFootnote("filtered strings saved to output");
      return cm::COMMAND_CALLBACK_DONE;
    }
  );

  if (cli_filter) cli_filter->makeStrict();
}
