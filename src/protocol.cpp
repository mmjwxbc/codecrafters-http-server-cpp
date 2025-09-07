#include "protocol.hpp"
#include <iostream>

int Request::parse_request(string request) {
    size_t crlf_pos = request.find("\r\n", 0);
    this->start_line = request.substr(0, crlf_pos);
    cout << crlf_pos << endl;
    return parse_header(std::move(request.substr(crlf_pos + 2)));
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

int Request::parse_header(const string &buffer) {
    string headers = buffer.substr(buffer.find("\r\n") + 2);
    size_t p = 0;
    size_t headers_end_pos = headers.find("\r\n\r\n");
    while(p < headers_end_pos) {
        size_t crlf_pos = headers.find("\r\n", p);
        string line = headers.substr(p, crlf_pos + 2);
        size_t space_pos = line.find(" "), col_pos = line.find(":");
        size_t delim_pos = -1;
        if(space_pos != string::npos && col_pos != string::npos) {
            delim_pos = space_pos < col_pos ? space_pos : col_pos;
        } else if(space_pos != string::npos) {
            delim_pos = space_pos;
        } else if(col_pos != string::npos) {
            delim_pos = col_pos;
        }
        if(delim_pos == -1) {
            cerr << "failed to parse headers" << endl;
            return -1;
        }
        // cout << delim_pos << endl;
        string key = line.substr(0, delim_pos);
        string value = parse_header_value(line, delim_pos);
        this->headers[key] = std::move(line);
        this->header_values[key] = value;
        cout << "key = " << key << " value = " << value << endl;;
        p = crlf_pos + 2;
    }
    return 0;
}

string Request::parse_header_value(string &line, size_t delim_pos) {
    while(line[delim_pos] == ':' || line[delim_pos] == ' ') {
        delim_pos++;
    }
    size_t crlf_pos = line.find("\r\n", delim_pos);
    return line.substr(delim_pos, crlf_pos - delim_pos);
}