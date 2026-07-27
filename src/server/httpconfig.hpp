#ifndef HTTP_CONFIG_H
#define HTTP_CONFIG_H

#include "userarguments.hpp"
#include <cstddef>
#include <string>
#include <cstdint>

struct ServerConfig {

  // server configurations
  std::string host;
  uint16_t    port;
  size_t      buffer_size;

  // thread pool configurations
  unsigned int thread_pool_size;

  void loadConfig(UserArguments userarguments); 
};

#endif // !HTTP_CONFIG_H
