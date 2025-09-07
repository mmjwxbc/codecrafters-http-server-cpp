#include "protocol.hpp"


int Request::parse_request(string request) {
    size_t crlf_pos = request.find("\r\n", 0);
    this->start_line = request.substr(0, crlf_pos);
    return 0;
}

Request::Request(string request) {
    parse_request(request);
}

string Request::parse_url() {
    size_t delim_pos = start_line.find("/");
    if(delim_pos == string::npos) {
        return "/error";
    }
    return start_line.substr(delim_pos, start_line.find(" ", delim_pos) - delim_pos);
}