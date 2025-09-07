#pragma once
#include <cstdint>
#include <string>
using namespace std;
class HttpServer {
    private:
        uint16_t port;
        int server_fd;

        int parse_tra_enc(string &request, size_t tra_enc_pos, size_t header_end_pos, int client_fd);
        int parse_con_len(string &request, size_t tra_enc_pos, size_t header_end_pos, int client_fd);

    
    public:
        HttpServer(uint16_t port) : port(port) {};
        int recv_request(string &request, int client_fd);
        int run();
};