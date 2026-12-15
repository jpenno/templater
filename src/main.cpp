#include <cstdio>
#include <print>
#include <span>
#include <string>
#include <unordered_map>

#include "fileHandler.hpp"

enum class Command { List, copy, Unknown };

Command toCommand(const std::string &str) {
  static const std::unordered_map<std::string, Command> map = {
      {"list", Command::List},
      {"copy", Command::copy},
  };

  auto it = map.find(str);
  return (it != map.end() ? it->second : Command::Unknown);
}

int main(int argc, char *argv[]) {
  if (argc <= 1) {
    std::println(stderr, "no args");
    exit(1);
  }

  std::span<char *> args(argv + 1, static_cast<std::size_t>(argc) - 1);

  FileHandler file_handler = FileHandler();

  switch (toCommand(args[0])) {
  case Command::List: {
    const auto template_list = file_handler.getTeplateList();

    std::println("Templates");
    for (const auto &t : template_list) {
      std::println("  {}", t);
    }

    break;
  }
  case Command::copy:
    if (args.size() >= 2) {
      file_handler.copyTemplate(args[1]);
    } else {
      std::println(stderr, "no template selected");
    }
    break;
  case Command::Unknown:
    std::println(stderr, "unknown cmd: {}", args[0]);
    break;
  }

  return 0;
}
