#include "config.hpp"
#include "fileHandler.hpp"

#include <cstdio>
#include <print>
#include <span>
#include <string_view>

enum class Command { List, Copy, Unknown };

Command to_command(std::string_view str) {
    if (str == "list") return Command::List;
    if (str == "copy") return Command::Copy;

    return Command::Unknown;
}

int main(int argc, char* argv[]) {

    if (argc <= 1) {
        std::println(stderr, "no args");
        return 1;
    }

    auto result = Config::load_config();
    if (!result) {
        std::println(stderr, "Error: {}", result.error());
        return 1;
    }

    const auto&      config = *result;
    std::span<char*> args(argv + 1, static_cast<std::size_t>(argc) - 1);

    FileHandler file_handler = FileHandler(config.get_template_dir());

    switch (to_command(args[0])) {
    case Command::List: {
        const auto template_list = file_handler.getTeplateList();

        std::println("Templates");
        for (const auto& t : template_list) {
            std::println("  {}", t);
        }

        break;
    }
    case Command::Copy:
        if (args.size() >= 2) {
            file_handler.copyTemplate(args[1]);
        } else {
            std::println(stderr, "no template selected");
            return 1;
        }
        break;
    case Command::Unknown:
        std::println(stderr, "unknown cmd: {}", args[0]);
        return 1;
    }

    return 0;
}
