void initWrite(cm::Program<bool, std::string> *cli_log) {

  cm::Parameter<std::string, std::string> *cli_write = cli_log->template add<std::string, std::string>(
    "write",
    "Write input to a TXT file in 'logs' folder",
    [](cm::Command *current)->cm::COMMAND_CALLBACK_CODE {
      cm::Parameter<std::string, std::string> *param = static_cast<cm::Parameter<std::string, std::string>*>(current);
      param->output = param->input;
      return cm::COMMAND_CALLBACK_DONE;
    }
  );

  if (cli_write) {
    cli_write->makeStrict();
    cm::Preset::File::applyTextOutFallback(cli_write, true);
  }
}
