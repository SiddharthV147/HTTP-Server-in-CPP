#ifndef REQUEST_PARSER_HPP
#define REQUEST_PARSER_HPP

#include <string>
#include <map>
#include <vector>

class Request {
public:
  std::string method;
  std::string fullpath;
  std::vector<std::string> routes;
  std::string version;
  std::map<std::string, std::string> headers;
  std::string body;

  void parse(const char* buffer);
  
  void split_paths(const std::string route);
};

#endif
