cm::Parameter<std::string, std::string> *initRead(cm::Program<bool, int> *cli_log) {

  cm::Parameter<std::string, std::string> *cli_read = cli_log->template add<std::string, std::string>(
    "read", "Read TXT file and display it to terminal"
  );

  cli_read->makeStrict();
  cm::Preset::File::applyTextIn(cli_read, true);
  return cli_read;
}
