#include <iostream>
#include <cstdlib>
#include "server.hpp"
#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

int main(int argc, char **argv) {
  HttpServer httpserver(4221);
  return httpserver.run();
}
