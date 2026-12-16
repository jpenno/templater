#include "fileHandler.hpp"

#include <filesystem>
#include <format>
#include <print>
#include <pwd.h>
#include <string>
#include <unistd.h>

namespace fs = std::filesystem;

FileHandler::FileHandler(std::filesystem::path template_dir) {
    m_template_dir = template_dir;
}

std::vector<std::string> FileHandler::getTeplateList() {
    std::error_code ec;

    if (!fs::exists(m_template_dir, ec)
        || !fs::is_directory(m_template_dir, ec)) {
        if (ec) {
            // Prints system-level error (e.g., "Permission denied")
            std::println(stderr, "Error checking path: {} (Code: {})",
                         ec.message(), ec.value());
        } else {
            // ec is false, meaning the check succeeded, the folder just isn't
            std::println(stderr, "Directory does not exist: {}",
                         m_template_dir.string());
        }
        exit(1);
    }

    std::vector<std::string> template_list;
    for (const auto& entry : fs::directory_iterator(m_template_dir, ec)) {
        template_list.push_back(entry.path().filename().string());
    }

    return template_list;
}

void FileHandler::copyTemplate(std::string_view name) {
    fs::path source = m_template_dir / name;
    std::println("Template path: '{}'", source.string());

    std::filesystem::path dest = std::filesystem::current_path();

    std::error_code ec;

    auto options =
        fs::copy_options::recursive | fs::copy_options::overwrite_existing;

    fs::copy(source, dest, options, ec);

    if (ec) {
        std::println(stderr, "Copy failed: {}", ec.message());
        exit(1);
    }
}
