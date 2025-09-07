#pragma once
#include "protocol.hpp"
#include <cstdint>
#include <sstream>
#include <string>
using namespace std;
class HttpServer {
    private:
        uint16_t port;
        string dir;
        int server_fd;

        int parse_tra_enc(string &request, size_t tra_enc_pos, size_t header_end_pos, int client_fd);
        int parse_con_len(string &request, size_t tra_enc_pos, size_t header_end_pos, int client_fd);
        int recv_request(string &request, int client_fd);
        int send_respond(string &respond, int client_fd);
        int handle_client_request(int client_fd);   
        string handle_echo(Request &request);
        string handle_user_agent(Request &request);     
        string handle_files(Request &request);     

    public:
        HttpServer(uint16_t port, string dir) : port(port) {
            if(dir.size()) {
                this->dir = std::move(dir);
            } else {
                this->dir = "/tmp";
            }
        };
        int run();
};