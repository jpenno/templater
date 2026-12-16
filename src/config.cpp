#include "config.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <expected>
#include <filesystem>
#include <format>
#include <fstream>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>

namespace fs = std::filesystem;

namespace {
fs::path get_home_dir() {
    if (const char* home = std::getenv("HOME")) {
        return fs::path(home);
    }
    return {};
}

fs::path expand_tilde(std::string_view raw_path, const fs::path& home) {
    if (!home.empty() && raw_path.starts_with("~/")) {
        return home / raw_path.substr(2);
    }
    return raw_path;
}
} // namespace

std::expected<Config, std::string> Config::load_config() {
    constexpr std::array<std::string_view, 5> config_paths = {
        "./templater.conf",
        "~/.config/templater/templater.conf",
        "~/.config/templater.conf",
        "~/template.conf",
        "~/.templater.conf",
    };

    const fs::path home_path = get_home_dir();
    fs::path       found_path;

    for (const auto& raw_path : config_paths) {
        fs::path full_path = expand_tilde(raw_path, home_path);

        std::error_code ec;
        if (fs::exists(full_path, ec) && !fs::is_directory(full_path, ec)) {
            found_path = std::move(full_path);
            break;
        }
    }

    if (found_path.empty()) {
        std::string paths_list;

        for (const auto& p : config_paths) {
            paths_list += std::format("\n\t- {}", p);
        }

        return std::unexpected(std::format("Config file not found in: {}", paths_list));
    }

    std::ifstream config_file(found_path);
    if (!config_file) {
        return std::unexpected(std::format("Could not open file: '{}'", found_path.string()));
    }

    Config      cfg;
    std::string line;
    std::size_t line_num = 0;

    while (std::getline(config_file, line)) {
        ++line_num;
        std::string_view view = Config::trim(line);
        if (view.empty() || view.starts_with('#')) {
            continue; // Skip blank lines and comments
        }

        const auto pos = view.find(':');
        if (pos == std::string_view::npos) {
            return std::unexpected(std::format("Missing ':' on line {} ('{}')", line_num, line));
        }

        auto key = Config::trim(view.substr(0, pos));
        auto val = Config::trim(view.substr(pos + 1));

        if (key.empty()) {
            return std::unexpected(std::format("Empty key on line {} ('{}')", line_num, line));
        }

        if (key == "template_dir_path") {
            cfg.m_values.insert_or_assign(std::string(key), expand_tilde(val, home_path).string());
        } else {
            cfg.m_values.insert_or_assign(std::string(key), std::string(val));
        }
    }

    return cfg;
}

std::string_view Config::trim(std::string_view sv) noexcept {
    const auto is_space = [](unsigned char c) { return std::isspace(c); };

    const auto first = std::ranges::find_if_not(sv, is_space);
    if (first == sv.end()) {
        return {};
    }

    const auto last = std::ranges::find_if_not(sv | std::views::reverse, is_space).base();

    return {first, last};
}
