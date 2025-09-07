#pragma once
#include <cstdint>
class HttpServer {
    private:
        uint16_t port;
    
    public:
        HttpServer(uint16_t port) : port(port) {};
        int run();
};