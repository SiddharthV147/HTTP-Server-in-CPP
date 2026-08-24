#include <string>

#include "./httpconfig.hpp"
#include "userarguments.hpp"
#include "../utils/errors/error.hpp"

#include <toml++/toml.h>

void ServerConfig::loadConfig(UserArguments userarguments) {
  const std::string config_file = std::string(PROJECT_SOURCE_DIR) + "/configurations/server.toml";
  toml::table defaults = toml::parse_file(config_file);


  // server configurations
  if(!userarguments.host.empty()) {
    this->host = userarguments.host;
  } else {
    this->host = defaults["server"]["host"].value_or("0.0.0.0");
  }

  this->port = (userarguments.port != 0) ? userarguments.port : defaults["server"]["port"].value_or(8080);

  // buffer_size configurations
  this->buffer_size = defaults["server"]["buffer_size"].value_or(4096);

  // multithreading configurations
  this->thread_pool_size = (userarguments.thread_pool_size > 0) ? static_cast<unsigned int>(userarguments.thread_pool_size) : defaults["server"]["thread_pool_size"].value_or(6);
}

