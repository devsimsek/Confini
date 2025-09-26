#include "../include/confini/Confini.h"
#include <algorithm>
#include <cctype>
#include <fstream>

Confini::Confini::Confini(const std::string &file_path) {
  std::ifstream file_stream(file_path);
  if (!file_stream.is_open()) {
    throw std::runtime_error("Could not open the configuration file: " +
                             file_path);
  }

  std::string current_section;
  std::string line;

  while (std::getline(file_stream, line)) {
    std::string trimmed_line = Trim(line);

    if (trimmed_line.empty() || trimmed_line[0] == ';') {
      continue;
    }

    if (trimmed_line.front() == '[' && trimmed_line.back() == ']') {
      current_section = trimmed_line.substr(1, trimmed_line.length() - 2);
      continue;
    }

    size_t delimiter_pos = trimmed_line.find('=');
    if (delimiter_pos != std::string::npos) {
      std::string key = Trim(trimmed_line.substr(0, delimiter_pos));
      std::string value = Trim(trimmed_line.substr(delimiter_pos + 1));

      if (!key.empty()) {
        m_data[current_section][key] = value;
      }
    }
  }
}

std::string Confini::Confini::GetValue(const std::string &section,
                                       const std::string &key) const {
  auto section_it = m_data.find(section);
  if (section_it == m_data.end()) {
    throw std::runtime_error("Section not found: " + section);
  }

  auto key_it = section_it->second.find(key);
  if (key_it == section_it->second.end()) {
    throw std::runtime_error("Key not found in section '" + section +
                             "': " + key);
  }

  return key_it->second;
}

std::string Confini::Confini::Trim(const std::string &str) const {
  std::string s = str;
  s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) {
            return !std::isspace(ch);
          }));
  s.erase(std::find_if(s.rbegin(), s.rend(),
                       [](unsigned char ch) { return !std::isspace(ch); })
              .base(),
          s.end());
  return s;
}
