#pragma once
#include <expected>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>

class Config {
  public:
    Config() = default;
    static std::expected<Config, std::string> load_config();

    [[nodiscard]] std::string const getTemplateDir() {
        return m_values.at("template_dir_path");
    }

  private:
    constexpr std::string_view trim(std::string_view sv) noexcept;

    std::map<std::string, std::string> m_values;
};
