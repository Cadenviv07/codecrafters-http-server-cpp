#include <iostream>
#include <cstdlib>
#include <string>
#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

int main(int argc, char **argv) {
  // Flush after every std::cout / std::cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;
  
  // You can use print statements as follows for debugging, they'll be visible when running tests.
  std::cout << "Logs from your program will appear here!\n";


  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
   std::cerr << "Failed to create server socket\n";
   return 1;
  }

  // Since the tester restarts your program quite often, setting SO_REUSEADDR
  // ensures that we don't run into 'Address already in use' errors
  int reuse = 1;
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
    std::cerr << "setsockopt failed\n";
    return 1;
  }

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(4221);

  if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) != 0) {
    std::cerr << "Failed to bind to port 4221\n";
    return 1;
  }

  int connection_backlog = 5;
  if (listen(server_fd, connection_backlog) != 0) {
    std::cerr << "listen failed\n";
    return 1;
  }

  struct sockaddr_in client_addr;
  int client_addr_len = sizeof(client_addr);

  std::cout << "Waiting for a client to connect...\n";

  int clien_socket = accept(server_fd, (struct sockaddr *) &client_addr, (socklen_t *) &client_addr_len);
  std::cout << "Client connected\n";
  
  char buffer[1024];

  int req = recv(clien_socket, buffer, sizeof(buffer), 0);
  if(req > 0){
    std::string s = "";
    std::string reqBody = "";
    int start = 0;
    for(int i = 0; i < req; ++i){
        if(buffer[i] == ' '){
            start = i;
            break;
        }
    }
    int end = start +1;
    for(int i = start+1; i < req; ++i){
        if(buffer[i] == ' '){
            end = i;
            break;
        }
    }
    for(int i = 0; i < req; ++i){
        reqBody = reqBody + buffer[i];
    }

    s.append(buffer + start + 1, end - start - 1);
    if(s.find("/") != std::string::npos){
        if(s.find("/echo") != std::string::npos){
            size_t pos = s.find("/echo");

            std::string b = s.substr(pos + 6);
            size_t length = b.length();
            std::string response = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: " + std::to_string(length) + "\r\n\r\n" + b;
            send(clien_socket, data(response), response.length() , 0);
        }else if(s.find("/user-agent") != std::string::npos){
            std::string agent = ""; 
            agent.append(buffer + reqBody.find("User-Agent:") + 12, reqBody.find("\r\n", reqBody.find("User-Agent:")) -reqBody.find("User-Agent:") - 12);
            std::string response = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: " + std::to_string(agent.length()) + "\r\n\r\n" + agent;
           send(clien_socket, data(response), response.length(), 0); 
        
        }else if (s == "/"){
            send(clien_socket, "HTTP/1.1 200 OK\r\n\r\n", 50, 0);
        }else{
            send(clien_socket, "HTTP/1.1 404 Not Found\r\n\r\n", 50, 0);
        }
    }else{
        send(clien_socket, "HTTP/1.1 404 Not Found\r\n\r\n", 50, 0);
    }
  }else{
      send(clien_socket, "HTTP/1.1 404 Not Found\r\n\r\n", 50, 0);
  }
  close(clien_socket);

  close(server_fd);

  return 0;
}
