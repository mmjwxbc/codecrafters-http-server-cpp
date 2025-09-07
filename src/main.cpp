#include <cstdlib>
#include "server.hpp"
#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

int main(int argc, char **argv) {
  bool has_dir = false;
  string dir;
  for(int i = 1; i < argc; i++) {
    if(strcmp(argv[i], "--directory") == 0) {
      has_dir = false;
      dir = string(argv[i + 1]);
      i++;
    }
  }
  HttpServer httpserver(4221, dir);
  return httpserver.run();
}
