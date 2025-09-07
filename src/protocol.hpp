#pragma once
#include <string>
#include <unordered_map>
using namespace std;
class Request {
private:
  string start_line;
  string body;
  unordered_map<string, string> headers;
  unordered_map<string, string> header_values;
  int parse_header(const string &buffer);
  int parse_request(string request);
  string parse_header_value(string &line, size_t delim_pos);

public:
  Request(string request);

  string parse_url();

  const unordered_map<string, string> &get_headers() const { return headers; }

  const unordered_map<string, string> &get_header_values() const {
    return header_values;
  }
};