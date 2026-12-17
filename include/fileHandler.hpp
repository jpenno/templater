#pragma once
#include <expected>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

class FileHandler {
  public:
    FileHandler(std::filesystem::path template_dir);

    [[nodiscard]] std::expected<std::vector<std::string>, std::string> get_template_list();
    [[nodiscard]] std::expected<void, std::string> copy_template(std::string_view name);

  private:
    std::filesystem::path m_template_dir;
};
