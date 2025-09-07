#pragma once
#include <string>
#include <vector>
using namespace std;
class Request {
    private:
        string start_line;
        vector<string> headers;
        string body;

        int parse_request(string request);
    public:
        Request(string request);      

        string parse_url();
};