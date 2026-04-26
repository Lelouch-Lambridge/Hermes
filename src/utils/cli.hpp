#pragma once
#include "../core/config.hpp"
#include <string>

class CliParser {
public:
  // Parse argc/argv into a Config struct
  static Config parse(int argc, char* argv[]);

  // Print help/usage message
  static void printHelp();
};
