#include "server.hpp"
#include "protocol.hpp"
#include "threadpool.h"
#include "utils.h"
#include <arpa/inet.h>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <netdb.h>
#include <ostream>
#include <sstream>
#include <string>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
using namespace std;
namespace fs = std::filesystem;
int HttpServer::run() {
  // Flush after every cout / cerr
  cout << unitbuf;
  cerr << unitbuf;

  // You can use print statements as follows for debugging, they'll be visible
  // when running tests.
  cout << "Logs from your program will appear here!\n";

  // Uncomment this block to pass the first stage

  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    cerr << "Failed to create server socket\n";
    return 1;
  }

  // Since the tester restarts your program quite often, setting SO_REUSEADDR
  // ensures that we don't run into 'Address already in use' errors
  int reuse = 1;
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) <
      0) {
    cerr << "setsockopt failed\n";
    return 1;
  }

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(this->port);

  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) !=
      0) {
    cerr << "Failed to bind to port 4221\n";
    return 1;
  }

  int connection_backlog = 5;
  if (listen(server_fd, connection_backlog) != 0) {
    cerr << "listen failed\n";
    return 1;
  }

  struct sockaddr_in client_addr;
  int client_addr_len = sizeof(client_addr);
  ThreadPool pool(connection_backlog);
  cout << "Waiting for a client to connect...\n";
  while (true) {
    int client_fd = accept(server_fd, (struct sockaddr *)&client_addr,
                           (socklen_t *)&client_addr_len);
    // cout << "Client connected\n";
    pool.enqueue(&HttpServer::handle_client_request, this, client_fd);
  }

  close(server_fd);

  return 0;
}

int HttpServer::recv_request(string &request, int client_fd) {
  size_t con_len_pos, tra_en_pos, header_end_pos, request_length;
  char buffer[65535];
  while (true) {
    ssize_t n = recv(client_fd, buffer, sizeof(buffer), 0);
    if (n == 0) {
      cerr << "client close the connection" << endl;
      return -1;
    } else if (n < 0) {
      perror("recv failed:");
      return -1;
    } else if (n > 65536) {
      perror("out bound of buffer");
      return -1;
    }
    request.append(buffer, n);
    if ((header_end_pos = request.find("\r\n\r\n")) != string::npos) {
      break;
    }
  }
  con_len_pos = request.find("Content-Length");
  tra_en_pos = request.find("Transfer-Encoding: chunked");
  request_length = header_end_pos + 4;
  if (con_len_pos != string::npos) {
    size_t content_len =
        parse_con_len(request, con_len_pos, header_end_pos, client_fd);
    request_length += content_len;
  } else if (tra_en_pos != string::npos) {
    parse_tra_enc(request, tra_en_pos, header_end_pos, client_fd);
  }
  return request_length;
};

int HttpServer::parse_tra_enc(string &request, size_t tra_enc_pos,
                              size_t header_end_pos, int client_fd) {
  return -1;
}
int HttpServer::parse_con_len(string &request, size_t con_len_pos,
                              size_t header_end_pos, int client_fd) {
  size_t line_end_pos = request.find("\r\n", con_len_pos);
  string line =
      request.substr(con_len_pos + 14, line_end_pos - con_len_pos - 14);
  if (line_end_pos == string::npos) {
    perror("failed to parse content length");
    return -1;
  }
  int p = 0;
  while (isdigit(line[p]) == false) {
    p++;
  }
  line.append("\0");
  size_t conten_length = atoi(line.c_str() + p);
  size_t cur_length = request.size() - (header_end_pos + 2);
  while (cur_length < conten_length) {
    char buffer[65535];
    ssize_t n = recv(client_fd, buffer, sizeof(buffer), 0);
    if (n == 0) {
      cerr << "client close the connection" << endl;
      return -1;
    } else if (n < 0) {
      perror("recv failed:");
      return -1;
    } else if (n > 65536) {
      perror("out bound of buffer");
      return -1;
    }
    request.append(buffer, n);
    cur_length = request.size() - (header_end_pos + 2);
  }
  return cur_length;
}

string HttpServer::handle_echo(Request &request) {
  string url = request.get_url();
  string echo_str = url.substr(6);
  ostringstream respond;
  respond << "HTTP/1.1 200 OK\r\n";
  // CRLF that marks the end of the
  // status line
  auto headers = request.get_headers();
  auto header_values = request.get_header_values();
  if (headers.find("Accept-Encoding") != headers.end() &&
      header_values["Accept-Encoding"].find("gzip") != string::npos) {

    vector<unsigned char> output;
    gzip_compress(echo_str, output);

    respond << "Content-Type: text/plain\r\n";
    respond << "Content-Encoding: " << header_values["Accept-Encoding"]
            << "\r\n";
    respond << "Content-Length: " << output.size() << "\r\n";
    respond << "\r\n\r\n";
    string body_str(reinterpret_cast<const char *>(output.data()),
                    output.size());
    respond << body_str;
  } else {
    respond << "Content-Type: text/plain\r\n";
    respond << "Content-Length: " << echo_str.size();
    respond << "\r\n\r\n";
    respond << echo_str.data();
  }

  return respond.str();
}

int HttpServer::send_respond(string &respond, int client_fd) {
  if (send(client_fd, respond.data(), respond.size(), 0) != respond.size()) {
    return -1;
    perror("Failed to send respond:");
  }
  return respond.size();
}

string HttpServer::handle_user_agent(Request &request) {
  ostringstream respond;
  auto header_values = request.get_header_values();
  respond << "HTTP/1.1 200 OK\r\n";
  // status line
  auto headers = request.get_header_values();
  if (headers.find("Accept-Encoding") != headers.end() &&
      header_values["Accept-Encoding"].find("gzip") != string::npos) {

    vector<unsigned char> output;
    gzip_compress(header_values["Accept-Encoding"], output);

    respond << "Content-Type: text/plain\r\n"; // CRLF that marks the end of the
    respond << "Content-Encoding: " << header_values["Accept-Encoding"]
            << "\r\n";

    respond << "Content-Length: " << output.size() << "\r\n";
    respond << "\r\n\r\n";
    string body_str(reinterpret_cast<const char *>(output.data()),
                    output.size());
    respond << body_str;
  } else {
    respond << "Content-Type: text/plain\r\n"; // CRLF that marks the end of the
    respond << "Content-Length: " << header_values["User-Agent"].size();
    respond << "\r\n\r\n";
    respond << header_values["User-Agent"].data();
  }
  return respond.str();
}

int HttpServer::handle_client_request(int client_fd) {
  string request_buffer;
  size_t request_length;
  if ((request_length = recv_request(request_buffer, client_fd)) < 0) {
    cerr << "failed to recv a complete request" << endl;
    request_buffer.clear();
    return -1;
  }
  Request request(request_buffer.substr(0, request_length));
  cout << request.get_url() << " " << request.get_method() << endl;

  request_buffer.erase(0, request_length);
  string url = request.get_url();
  if (url == "/") {
    string respond("HTTP/1.1 200 OK\r\n\r\n");
    send_respond(respond, client_fd);
  } else if (url.starts_with("/echo/")) {
    string respond = handle_echo(request);
    send_respond(respond, client_fd);
  } else if (url.starts_with("/user-agent")) {
    string respond = handle_user_agent(request);
    send_respond(respond, client_fd);
  } else if (url.starts_with("/files/")) {
    string respond = handle_files(request);
    send_respond(respond, client_fd);
  } else {
    string respond("HTTP/1.1 404 Not Found\r\n\r\n");
    send_respond(respond, client_fd);
  }
  close(client_fd);
  return 0;
}

string HttpServer::handle_files(Request &request) {
  string url = request.get_url();
  string method = request.get_method();
  string filename = url.substr(7);
  fs::path filepath = this->dir;
  filepath /= filename;
  if (method == "GET" && (not filename.size() || not fs::exists(filepath))) {
    return "HTTP/1.1 404 Not Found\r\n\r\n";
  }
  if (method == "GET") {
    ifstream file(filepath);
    ostringstream respond;
    stringstream buf;
    auto headers = request.get_headers();
    auto header_values = request.get_header_values();
    buf << file.rdbuf();
    respond << "HTTP/1.1 200 OK\r\n";
    if (headers.find("Accept-Encoding") != headers.end() &&
        header_values["Accept-Encoding"].find("gzip") != string::npos) {
      vector<unsigned char> output;
      gzip_compress(buf.str(), output);

      respond << "Content-Type: application/octet-stream\r\n";
      respond << "Content-Encoding: " << header_values["Accept-Encoding"]
              << "\r\n";
      respond << "Content-Length: " << output.size() << "\r\n";

      respond << "\r\n\r\n";
      string body_str(reinterpret_cast<const char *>(output.data()),
                      output.size());
      respond << body_str;
    } else {
      respond << "Content-Type: application/octet-stream\r\n";
      respond << "Content-Length: " << buf.str().size();
      respond << "\r\n\r\n";
      respond << buf.str().data();
    }
    return respond.str();
  } else if (method == "POST") {
    ofstream ofile(filepath, std::ios::binary);
    ofile << request.get_request_body().data();
    return "HTTP/1.1 201 Created\r\n\r\n";
  } else {
    return "HTTP/1.1 301 Not Found\r\n\r\n";
  }
}