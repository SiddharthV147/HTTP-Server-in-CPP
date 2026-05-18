#include <cstddef>
#include <exception>
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <ostream>
#include <sstream>
#include <string>
#include <cstring>
#include <thread>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <vector>

#include "request.hpp"
#include "response.hpp"

std::string read_file(const std::string &path, bool &found) {
  std::ifstream f(path);

  if(!f.is_open()) {
    std::cout << "File not found : " << path << std::endl;
    found = false;
    return "";
  }
  std::cout << "File found" << path << std::endl;
  std::ostringstream ss;
  ss << f.rdbuf();
  found = true;
  return ss.str();
}

void handle_client(int client_addr, std::string directory="") {

  char buffer[1024];
  recv(client_addr, buffer, sizeof(buffer), 0);

  Request req;
  req.parse(buffer);
  req.split_paths(req.fullpath);

  Response res;
  if(req.routes.empty()) {
    res.status_code = "200";
    res.status_phrase = "OK";
  }
  else if (req.routes[0] == "echo") {
    res.status_code = "200";
    res.status_phrase = "OK";
    res.content_type = "text/plain";
    res.body = req.routes[1];
    res.content_length = res.body.length();
  }
  else if(!req.headers.empty() && req.routes[0] == "user-agent") {
    res.status_code = "200";
    res.status_phrase = "OK";
    res.content_type = "text/plain";
    res.body = req.headers["User-Agent"];
    res.content_length = res.body.length();
  }
  else if (!req.headers.empty() && req.routes[0] == "files") {
    if(req.method == "GET") {
      bool exists = false;
      std::string file_path = directory + req.routes[1];
      std::string file_content = read_file(file_path, exists);
      if(exists) {
        res.status_code = "200";
        res.status_phrase = "OK";
        res.body = file_content;
        res.content_type = "application/octet-stream";
        res.content_length = res.body.length();
      }
      else {
        res.status_code = "404";
        res.status_phrase = "Not Found";
      }
    }
    else if(req.method == "POST") {
      std::fstream file;
      const std::string filename = directory+req.routes[1];
        std::cout << "Opening file : " << filename << std::endl;
        file.open(filename, std::ios::out | std::ios::trunc);
      if(file.is_open()){
          std::cout << "Writing to file " << std::endl;
          file << req.body;
          file.close();
          res.status_code = "201";
          res.status_phrase = "Created";
      } else {
        std::cout << "Failed to open file " << std::endl;
        res.status_code = "404";
        res.status_phrase = "Not Found";
      }
    }
  }
  else{
    res.status_code = "404";
    res.status_phrase = "Not Found";
  }
  std::string message = res.to_string();
  send(client_addr, message.c_str(), message.size(), 0);
  
  close(client_addr);
}

int main(int argc, char **argv) {
  // Flush after every std::cout / std::cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;
  
  // You can use print statements as follows for debugging, they'll be visible when running tests.
  std::cout << "Logs from your program will appear here!\n";

  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
   std::cerr << "Failed to create server socket\n";
   return 1;
  }

  // Since the tester restarts your program quite often, setting SO_REUSEADDR
  // ensures that we don't run into 'Address already in use' errors
  int reuse = 1;
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
    std::cerr << "setsockopt failed\n";
    return 1;
  }

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(4221);

  if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) != 0) {
    std::cerr << "Failed to bind to port 4221\n";
    return 1;
  }

  int connection_backlog = 5;
  if (listen(server_fd, connection_backlog) != 0) {
    std::cerr << "listen failed\n";
    return 1;
  }

  std::string dirs;

  for(int i = 1; i < argc; i++) {
    std::string arg = argv[i];
    if(arg == "--directory" && i+1 < argc) {
      dirs = argv[i+1];
    }
  }

  while(true) {
    struct sockaddr_in client_addr;
    int client_addr_len = sizeof(client_addr);

    std::cout << "Waiting for a client to connect...\n";

    int client_fd = accept(server_fd, (struct sockaddr *) &client_addr, (socklen_t *) &client_addr_len);
    std::cout << "Client connected\n";

    std::thread t(handle_client, client_fd, dirs);
    t.detach();
  }

  close(server_fd);

  return 0;
}
