#pragma once
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;
class Request {
private:
  string start_line;
  string method;
  string url;
  string http_version;
  string request_body;
  unordered_map<string, string> headers;
  unordered_map<string, string> header_values;
  int parse_header(const string &buffer);
  int parse_request(string request);
  int parse_request_line();
  string parse_header_value(string &line, size_t delim_pos);


public:
  Request(string request);


  const unordered_map<string, string> &get_headers() const { return headers; }

  const unordered_map<string, string> &get_header_values() const {
    return header_values;
  }

  const string& get_url() {
    return this->url;
  }

  const string& get_method() {
    return this->method;
  }

  const string& get_request_body() {
    return this->request_body;
  }

  const string& get_http_version() {
    return this->http_version;
  }
};

typedef struct Response {
  string response_line;
  vector<string> headers;
  string respond_body;
}Response;