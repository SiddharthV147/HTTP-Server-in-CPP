#ifndef HTTP_RESPONSE_HPP
#define HTTP_RESPONSE_HPP

#include <string>

class Response {
public:
  std::string version = "HTTP/1.1";
  std::string status_code;
  std::string status_phrase;
  std::string content_type;
  int content_length = 0;
  std::string body = "";

  std::string to_string() const;
};

#endif
