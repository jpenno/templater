#include "config.hpp"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdio>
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
    if (const char* home = std::getenv("HOME"); home && *home != '\0') {
        return fs::path(home);
    }
    return {};
}

std::expected<fs::path, std::string> expand_tilde(std::string_view raw_path, const fs::path& home) {
    if (raw_path.starts_with("~/")) {
        if (home.empty()) {
            return std::unexpected("HOME enviroment variable is not set");
        }
        return home / raw_path.substr(2);
    }
    return raw_path;
}
} // namespace

[[nodiscard]] constexpr std::string_view Config::to_string(Option opt) noexcept {
    const auto index = std::to_underlying(opt);

    if (index >= m_options_string.size()) {
        return {};
    }

    return m_options_string[index];
}

std::expected<Config, std::string> Config::load_config() {
    const fs::path home_path = get_home_dir();
    fs::path       found_path;

    for (const auto& raw_path : m_config_paths) {
        auto full_path_result = expand_tilde(raw_path, home_path);
        if (!full_path_result) {
            return std::unexpected(
                std::format("Faild to get full path: {}", full_path_result.error()));
        }

        const auto      full_path = full_path_result.value();
        std::error_code ec;
        const bool      is_file = fs::is_regular_file(full_path, ec);

        if (ec) {
            continue;
        }

        if (is_file) {
            found_path = full_path;
            break;
        }
    }

    if (found_path.empty()) {
        std::string paths_list;

        for (const auto& p : m_config_paths) {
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

        if (val.empty()) {
            return std::unexpected(std::format("Empty value for '{}' on line {}", key, line_num));
        }

        if (key == to_string(Option::template_dir_path)) {
            const auto [it, inserted] = cfg.m_values.emplace(
                Option::template_dir_path, expand_tilde(val, home_path)->string());
            if (!inserted) {
                return std::unexpected(
                    std::format("Duplicate option '{}' on line {}", key, line_num));
            }
        } else {
            return std::unexpected(std::format("key not valid: '{}', line {}", key, line_num));
        }
    }

    if (config_file.bad()) {
        return std::unexpected("Error reading config file");
    }

    if (!cfg.m_values.contains(Option::template_dir_path)) {
        return std::unexpected("Missing required option: template_dir_path");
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
