#include <iostream>

#include <iostream>
#include <toml++/toml.h>
#include <CLI/CLI.hpp>

#include "server/httpconfig.hpp"
#include "server/userarguments.hpp"


int main(int argc, char* argv[]) {

  UserArguments userarguments;
  
  // handling user server configurations
  CLI::App app{"HTTP Server"};
  app.add_option("--host", userarguments.host, "Server Host");
  app.add_option("--port", userarguments.port, "Server Port")
    ->check(CLI::Range(1024, 65535));

  app.add_option("--t", userarguments.thread_pool_size, "Number of threads for the server")
    ->check(CLI::Range(4, 8));

  CLI11_PARSE(app, argc, argv); 


  ServerConfig serverConfig;
  serverConfig.loadConfig(userarguments);


  std::cout << "Host: " << serverConfig.host << "\n";
  std::cout << "Port: " << serverConfig.port << "\n";
  std::cout << "thread pool size: " << serverConfig.thread_pool_size << std::endl;

  return 0;
}
