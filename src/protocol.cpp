#include "protocol.hpp"
#include <iostream>

int Request::parse_request(string request) {
    size_t fir_crlf_pos = request.find("\r\n", 0);
    size_t header_end_pos = request.find("\r\n\r\n");
    if (fir_crlf_pos == string::npos || header_end_pos == string::npos) {
        return 0;
    }
    this->start_line = request.substr(0, fir_crlf_pos);
    this->request_body = request.substr(header_end_pos + 4);
    // pass only the headers without the trailing CRLFCRLF
    string headers_str = request.substr(fir_crlf_pos + 2, header_end_pos - (fir_crlf_pos + 2));
    return (parse_request_line() == 1 && parse_header(headers_str) == 1) ? 1 : 0;
}

Request::Request(string request) {
    parse_request(request);
}

int Request::parse_request_line() {
    size_t prev = 0, p = 0;
    while (p < start_line.size() && start_line[p] != ' ') {
        p++;
    }
    this->method = start_line.substr(prev, p - prev);
    while (p < start_line.size() && start_line[p] == ' ') p++;
    prev = p;
    while (p < start_line.size() && start_line[p] != ' ') {
        p++;
    }
    this->url = start_line.substr(prev, p - prev);
    while (p < start_line.size() && start_line[p] == ' ') p++;
    prev = p;
    while (p < start_line.size() && start_line[p] != '\r' && start_line[p] != '\n') {
        p++;
    }
    this->http_version = start_line.substr(prev, p - prev);
    return 1;
}

int Request::parse_header(const string &headers) {
    cout << "headers = " << endl;
    cout << headers << endl;
    size_t p = 0;
    size_t headers_end_pos = headers.size();
    while (p < headers_end_pos) {
        size_t crlf_pos = headers.find("\r\n", p);
        if (crlf_pos == string::npos) {
            crlf_pos = headers_end_pos;
        }
        string line = headers.substr(p, crlf_pos - p);
        if (line.empty()) {
            p = crlf_pos + 2;
            continue;
        }
        size_t col_pos = line.find(":");
        if (col_pos == string::npos) {
            cerr << "failed to parse headers" << endl;
            return 0;
        }
        string key = line.substr(0, col_pos);
        size_t value_start = col_pos + 1;
        while (value_start < line.size() && line[value_start] == ' ') {
            value_start++;
        }
        string value = line.substr(value_start);
        this->headers[key] = value;
        this->header_values[key] = value;
        cout << "key = " << key << " value = " << value << endl;
        p = (crlf_pos == headers_end_pos) ? headers_end_pos : (crlf_pos + 2);
    }
    return 1;
}

string Request::parse_header_value(string &line, size_t delim_pos) {
    while (delim_pos < line.size() && (line[delim_pos] == ':' || line[delim_pos] == ' ')) {
        delim_pos++;
    }
    size_t crlf_pos = line.find("\r\n", delim_pos);
    if (crlf_pos == string::npos) crlf_pos = line.size();
    return line.substr(delim_pos, crlf_pos - delim_pos);
}