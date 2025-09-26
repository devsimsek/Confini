#ifndef CONFINI_H
#define CONFINI_H
#pragma once

#include <map>
#include <stdexcept>
#include <string>

namespace Confini {

class Confini {
public:
  Confini(const std::string &file_path);

  std::string GetValue(const std::string &section,
                       const std::string &key) const;

private:
  std::string Trim(const std::string &str) const;

  std::map<std::string, std::map<std::string, std::string>> m_data;
};

} // namespace Confini

#endif // CONFINI_H
