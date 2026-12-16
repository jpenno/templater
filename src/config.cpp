#include "config.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <expected>
#include <filesystem>
#include <format>
#include <fstream>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace fs = std::filesystem;

std::expected<Config, std::string> Config::load_config() {
    const std::vector<fs::path> config_paths = {
        "./templater.conf", "~/.config/templater/templater.conf", "~/.config/templater.conf",
        "~/template.conf", "~/.templater.conf"};

    fs::path home_path = std::getenv("HOME");
    fs::path found_path;

    for (const auto& path : config_paths) {
        fs::path full_path = path;

        if (path.string().starts_with("~/")) {
            full_path = home_path / path.string().substr(2);
        }

        if (fs::exists(full_path)) {
            found_path = full_path;
            break;
        }
    }

    if (found_path.empty()) {
        std::string paths_list;

        for (const auto& p : config_paths) {
            paths_list += std::format("\n\t- {}", p.string());
        }

        return std::unexpected(std::format("Config file not found in: {}", paths_list));
    }

    Config cfg;

    std::ifstream config_file(found_path);
    if (!config_file) {
        return std::unexpected(std::format("Could not open file: '{}'", found_path.string()));
    }

    std::string line;
    while (std::getline(config_file, line)) {
        std::string_view view = cfg.trim(line);
        if (view.empty() || view.starts_with('#')) {
            continue; // Skip blank lines and comments
        }

        const auto pos = view.find(':');
        if (pos == std::string_view::npos) {
            return std::unexpected(
                std::format("Could not find ':' in config file on line '{}'", line));
        }

        auto key = cfg.trim(view.substr(0, pos));
        auto val = cfg.trim(view.substr(pos + 1));

        if (key == "template_dir_path") {
            fs::path template_dir_path = val;

            if (val.starts_with("~/")) {
                template_dir_path = home_path / val.substr(2);
            }

            cfg.m_values.insert_or_assign(std::string(key),
                                          std::string(template_dir_path.string()));
        } else {
            cfg.m_values.insert_or_assign(std::string(key), std::string(val));
        }
    }

    return cfg;
}

constexpr std::string_view Config::trim(std::string_view sv) noexcept {
    const auto is_space = [](unsigned char c) { return std::isspace(c); };

    const auto first = std::ranges::find_if_not(sv, is_space);
    if (first == sv.end()) {
        return {};
    }

    const auto last = std::ranges::find_if_not(sv | std::views::reverse, is_space).base();

    return {first, last};
}
