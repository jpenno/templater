#include "config.hpp"
#include "fileHandler.hpp"

#include <cstdio>
#include <print>
#include <span>
#include <string_view>

enum class Command {
    List,
    Copy,
    Unknown,
};

constexpr Command to_command(std::string_view str) noexcept {
    if (str == "list") return Command::List;
    if (str == "copy") return Command::Copy;

    return Command::Unknown;
}

int main(int argc, char* argv[]) {
    if (argc <= 1) {
        std::println(stderr, "Usage: templater <command> [arguments]");
        return 1;
    }
    std::span<char* const> args(argv + 1, static_cast<std::size_t>(argc - 1));

    const auto command = to_command(args[0]);

    if (command == Command::Unknown) {
        std::println(stderr, "Unknown command: {}", args[0]);
        return 1;
    }

    auto result = Config::load_config();
    if (!result) {
        std::println(stderr, "Error: {}", result.error());
        return 1;
    }

    const auto& config = *result;
    FileHandler file_handler(config.get_template_dir());

    switch (command) {
    case Command::List: {
        if (args.size() != 1) {
            std::println(stderr, "Usage: templater list");
            return 1;
        }

        const auto template_list_result = file_handler.get_template_list();
        if (!template_list_result) {
            std::println(stderr, "Error: {}", template_list_result.error());
            return 1;
        }

        std::println("Templates");
        for (const auto& t : *template_list_result) {
            std::println("  {}", t);
        }

        break;
    }
    case Command::Copy: {
        if (args.size() != 2) {
            std::println(stderr, "Usage: templater copy <template>");
            return 1;
        }

        const auto copy_result = file_handler.copy_template(args[1]);

        if (!copy_result) {
            std::println(stderr, "Error: {}", copy_result.error());
            return 1;
        }
        break;
    }
    case Command::Unknown:
        return 1;
    }

    return 0;
}
