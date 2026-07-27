#ifndef ERROR_H
#define ERROR_H

#include "error_type.hpp"
#include <cstddef>
#include <string>
#include <format>

struct Error {
  ErrorType errorType;
  std::string message;
  std::string error_path;
  size_t line{0};
  size_t column{0};

  [[nodiscard]] std::string format() const {
    if(line > 0) {
      return std::format("Line {}:{} | Path : {} | \n Error : {}", line, column, error_path, message);
    }
    return std::format("Path : {} | \n Error : {}", error_path, message);
  }
};

#endif // !ERROR_H
