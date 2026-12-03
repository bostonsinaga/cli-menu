void initWrite(cm::Program<bool, int> *cli_log) {

  cm::Parameter<std::string, std::string> *cli_write = cli_log->template
  add<std::string, std::string>(
    "write",
    "Write input to a TXT file in 'logs' folder",
    [](cm::Command *self)->cm::COMMAND_CALLBACK_CODE {

      // convert base to derived
      cm::Parameter<std::string, std::string> *parself = (
        static_cast<cm::Parameter<std::string, std::string>*>(self)
      );

      parself->output = parself->input;
      return cm::COMMAND_CALLBACK_DONE;
    }
  );

  cli_write->makeStrict();
  cm::Preset::File::applyTextOutFallback(cli_write, true);
}
