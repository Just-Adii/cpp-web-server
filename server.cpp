#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdio>
#include <cstring>
#include <iostream>
#include <string>

int main() {
    int serverSocket =
        socket(AF_INET, SOCK_STREAM, 0);  // AF_INET - IPv4;SOCK_STREAM - TCP ; SOCK_DGRAM - UDP ;.0
                                          // - take default for prev two choice

    if (serverSocket == -1) {
        perror("Socket Creation failed");
        return 1;
    }

    sockaddr_in address{};

    address.sin_family = AF_INET;
    address.sin_port = htons(5000);

    inet_pton(AF_INET, "127.0.0.1", &address.sin_addr);
    int opt = 1;

    if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        perror("Setting socket option failed");
        close(serverSocket);
        return 1;
    }
    int result = bind(serverSocket, reinterpret_cast<sockaddr*>(&address), sizeof(address));

    if (result == -1) {
        perror("Binding failed");
        close(serverSocket);
        return 1;
    }
    result = listen(serverSocket, 5);

    if (result == -1) {
        perror("Failed to listen");
        close(serverSocket);
        return 1;
    }
    std::cout << "Server listening on port 5000" << std::endl;

    std::cout << "Server socket: " << serverSocket << std::endl;
    std::cout << "Waiting for client..." << std::endl;

    int clientsocket = accept(serverSocket, nullptr, nullptr);

    if (clientsocket == -1) {
        perror("Connection failed");
        close(serverSocket);
        return 1;
    }

    std::cout << "Client Socket: " << clientsocket << std::endl;
    std::cout << "Client connected!" << std::endl;

    // Receiving

    char buffer[1024];
    std::string path;
    ssize_t bytesReceived = recv(clientsocket, buffer, sizeof(buffer), 0);
    if (bytesReceived > 0) {
        std::string request(buffer, bytesReceived);

        size_t firstSpace = request.find(' ');
        size_t secondSpace = request.find(' ', firstSpace + 1);
        size_t lineEnd = request.find("\r\n");

        path = request.substr(firstSpace + 1, secondSpace - firstSpace - 1);
        std::string method =
            request.substr(0, firstSpace - 0);  //(substring(index,characterLength))
        std::string version = request.substr(secondSpace + 1, lineEnd - secondSpace - 1);
        std::cout << "Method : [" << method << "]" << std::endl;
        std::cout << "path   : [" << path << "]" << std::endl;
        std::cout << "version: [" << version << "]" << std::endl;
    } else if (bytesReceived == 0) {
        std::cout << "Client finsished sending." << std::endl;
        close(clientsocket);
        close(serverSocket);

        return 0;
    } else {
        perror("Receiving failed");
        close(clientsocket);
        close(serverSocket);
        return 1;
    }
    // Sending
    std::string body;
    std::string status;
    if (path == "/") {
        body = "<h1>Homepage</h1>";
        status = "200 OK";
    } else if (path == "/products") {
        body = "<h1>Our Products</h1>";
        status = "200 OK";
    } else if (path == "/about") {
        body = "<h1>About Us</h1>";
        status = "200 OK";
    } else {
        body = "<h1>Page Not Found</h1>";
        status = "404 Not found";
    }

    std::string response = "HTTP/1.1 " + status +
                           "\r\n"
                           "Content-Type: text/html\r\n"
                           "Content-Length: " +
                           std::to_string(body.size()) +
                           "\r\n"
                           "Connection: close\r\n"
                           "\r\n" +
                           body;

    ssize_t byteSent = send(clientsocket, response.c_str(), response.size(), 0);
    if (byteSent == -1) {
        perror("Sending Failed!");
        close(clientsocket);
        close(serverSocket);

        return 1;
    }
    // Sending Done
    // std::cin.get();

    close(clientsocket);
    close(serverSocket);

    return 0;
}
