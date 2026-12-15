#pragma once
#include <filesystem>
#include <string_view>
#include <vector>

class FileHandler {
public:
  FileHandler();

  std::vector<std::string> getTeplateList();
  void copyTemplate(std::string_view name);

private:
  std::filesystem::path m_template_dir;
};
