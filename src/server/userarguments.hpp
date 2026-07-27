#ifndef USERARGUMENTS_H
#define USERARGUMENTS_H

#include <string>
#include <cstdint>

struct UserArguments {
  std::string host;
  uint16_t    port;

  unsigned int thread_pool_size;

  public:
    UserArguments() {};
};

#endif // !USERARGUMENTS_H
