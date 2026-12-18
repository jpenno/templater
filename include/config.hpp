#pragma once
#include <array>
#include <cstddef>
#include <expected>
#include <map>
#include <string>
#include <string_view>
#include <utility>

class Config {
  public:
    enum class Option : std::size_t {
        template_dir_path = 0,
        Count,
    };

    static std::expected<Config, std::string> load_config();

    [[nodiscard]] std::string_view get_template_dir() const {
        return m_values.at(Option::template_dir_path);
    }

    [[nodiscard]] static constexpr std::string_view to_string(Option opt) noexcept;

  private:
    Config() = default;

    static std::string_view trim(std::string_view sv) noexcept;

    std::map<Option, std::string> m_values;

    inline static constexpr std::array<std::string_view, std::to_underlying(Option::Count)>
        m_options_string = {"template_dir_path"};

    inline static constexpr std::array<std::string_view, 5> m_config_paths{
        "./templater.conf",
        "~/.config/templater/templater.conf",
        "~/.config/templater.conf",
        "~/template.conf",
        "~/.templater.conf",
    };
};
