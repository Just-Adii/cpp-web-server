#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdio>
#include <cstring>
#include <iostream>

int main() {
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == -1) {
        perror("Socket Creation failed");
        return 1;
    }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5000);

    inet_pton(AF_INET, "127.0.0.1", &address.sin_addr);

    // Connecting to Server
    int result = connect(clientSocket, reinterpret_cast<sockaddr*>(&address), sizeof(address));
    if (result == -1) {
        perror("Connection failed!");
        close(clientSocket);
        return 1;
    }
    std::cout << "Successfully connected to Server!" << std::endl;
    // Connecting to Server Done

    // Sending

    char message[] = "Hello Server!";
    ssize_t bytesSent = send(clientSocket, message, strlen(message), 0);
    if (bytesSent == -1) {
        perror("Sending Failed");
        close(clientSocket);

        return 1;
    }
    // Sending Ends

    // Recieving
    char buffer[1024];

    ssize_t bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
    if (bytesReceived > 0) {
        std::cout.write(buffer, bytesReceived);
        std::cout << std::endl;
    } else if (bytesReceived == 0) {
        std::cout << "Server Finsihed Sending" << std::endl;
        close(clientSocket);
        return 0;
    } else {
        perror("Receive failed!");
        close(clientSocket);

        return 1;
    }
    // Receiving Ends
    std::cin.get();

    close(clientSocket);
    return 0;
}
