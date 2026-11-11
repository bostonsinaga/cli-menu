void initRead(cm::Program<bool, std::string> *cli_log) {

  cm::Parameter<std::string, std::string> *cli_read = cli_log->template add<std::string, std::string>(
    "read", "Read TXT file and display it to terminal"
  );

  if (cli_read) {
    cli_read->makeStrict();
    cm::Preset::File::applyTextIn(cli_read, true);
  }
}
