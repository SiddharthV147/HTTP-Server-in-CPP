#include "request.hpp"
#include <sstream>
#include <iostream>
#include <string>
#include <vector>

void Request::parse(const char* buffer) {
  std::istringstream request(buffer);
  std::string line;

  if(std::getline(request, line)) {
    std::istringstream line_stream(line);
    line_stream >> method >> fullpath >> version;
  }
  
  // get headers
  while(std::getline(request, line)) {

    if(line == "\r" || line == "" || line == "\n") break;

    if(!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    size_t pos = line.find(": ");
    std::string key = line.substr(0, pos);
    std::string value = line.substr(pos+2);

    headers[key] = value;
  }

  while(std::getline(request, line)) {
    body += line;
  }
}

void Request::split_paths(const std::string route) {
  std::string segment;
  std::istringstream ss(route);
  while(std::getline(ss, segment, '/')) {
    if(!segment.empty()) {
      routes.push_back(segment);
    }
  }
}
