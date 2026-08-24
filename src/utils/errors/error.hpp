#ifndef Error_h
#define Error_h

#include "error_type.hpp"
#include <cstddef>
#include <string>
#include <format>

struct Error {
  ErrorType errortype;
  std::string message;
  std::string error_path;
  size_t line{0};
  size_t column{0};

  [[nodiscard]] std::string format() const {
    if(line > 0) {
      return std::format(
          "line {}:{} | path : {} | \n error : {}", 
          line, column, error_path, message
          );
    }
    return std::format(
        "path : {} | error : {}", 
        error_path, message
        );
  }
};

#endif // !error_h
