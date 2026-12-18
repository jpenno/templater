#include "fileHandler.hpp"

#include <algorithm>
#include <expected>
#include <filesystem>
#include <format>
#include <print>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace fs = std::filesystem;

FileHandler::FileHandler(fs::path template_dir) : m_template_dir(std::move(template_dir)) {}

[[nodiscard]] std::expected<std::vector<std::string>, std::string>
FileHandler::get_template_list() {
    std::error_code ec;

    if (!fs::is_directory(m_template_dir, ec)) {
        if (ec) {
            return std::unexpected(std::format("Checking template directory: {}", ec.message()));
        }

        return std::unexpected(std::format("Not a directory: {}", m_template_dir.string()));
    }

    std::vector<std::string> template_list;

    fs::directory_iterator it(m_template_dir, ec);
    fs::directory_iterator end;

    if (ec) {
        return std::unexpected(std::format("Error opening direcotory: {}", ec.message()));
    }

    while (it != end) {
        const auto filename = it->path().filename();

        if (!filename.string().starts_with(".") && it->is_directory(ec)) {
            template_list.push_back(filename.string());
        }

        if (ec) {
            return std::unexpected(std::format("Error checking directory entry: {}", ec.message()));
        }

        it.increment(ec);

        if (ec) {
            return std::unexpected(std::format("Error iterating direcory: {}", ec.message()));
        }
    }

    std::ranges::sort(template_list);
    return template_list;
}

[[nodiscard]] std::expected<void, std::string> FileHandler::copy_template(std::string_view name) {
    fs::path template_name(name);

    if (template_name.empty()              // reject empty name
        || template_name.is_absolute()     // reject root paths
        || template_name.has_parent_path() // reject subdirectories
        || template_name == "."            // reject current dir
        || template_name == "..") {        // reject parent dir
        return std::unexpected("Invalid template name");
    }

    std::error_code ec;

    const auto template_dir = fs::canonical(m_template_dir, ec);
    if (ec) {
        return std::unexpected(std::format("Invalid template directory: {}", ec.message()));
    }

    const auto source = fs::canonical(template_dir / template_name, ec);
    if (ec) {
        return std::unexpected(std::format("Template not found: {}", ec.message()));
    }

    if (!fs::is_directory(source, ec)) {
        if (ec) {
            return std::unexpected(std::format("Failed to chaeck template dir: {}", ec.message()));
        }

        return std::unexpected("Template is not a directory");
    }

    // Prevent symlink escapes.
    if (source.parent_path() != template_dir) {
        return std::unexpected("Template outside template directory");
    }

    fs::path dest = fs::current_path(ec);
    if (ec) {
        return std::unexpected(std::format("Failed to get current directory: {}", ec.message()));
    }

    fs::copy(source, dest, fs::copy_options::recursive, ec);

    if (ec) {
        return std::unexpected(std::format("Copy failed: {}", ec.message()));
    }

    return {};
}
