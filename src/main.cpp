#include "core/config.hpp"
#include "core/engine.hpp"
#include "utils/cli.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
  if (argc < 2) {
    CliParser::printHelp();
    return 1;
  }

  Config cfg = CliParser::parse(argc, argv);

  if (cfg.showHelp) {
    CliParser::printHelp();
    return 0;
  }

  std::string errorMsg;
  if (!validateConfig(cfg, errorMsg)) {
    std::cerr << "[!] Config error: " << errorMsg << "\n";
    CliParser::printHelp();
    return 1;
  }

  Engine engine(cfg);
  engine.run();

  return 0;
}
