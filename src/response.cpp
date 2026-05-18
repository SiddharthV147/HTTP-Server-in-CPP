#include "response.hpp"
#include <sstream>

std::string Response::to_string() const {
  std::ostringstream response;
  response << version << " " << status_code << " " << status_phrase << "\r\n";
  response << "Content-Type: " << content_type << "\r\n";
  response << "Content-Length: " << content_length << "\r\n";
  response << "\r\n";
  response << body;
  return response.str();
}
