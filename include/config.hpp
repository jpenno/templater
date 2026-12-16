#pragma once
#include <expected>
#include <map>
#include <string>
#include <string_view>

class Config {
  public:
    Config() = default;
    static std::expected<Config, std::string> load_config();

    [[nodiscard]] std::string_view get_template_dir() const {
        return m_values.at("template_dir_path");
    }

  private:
    static std::string_view trim(std::string_view sv) noexcept;

    std::map<std::string, std::string> m_values;
};
