#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdio>
#include <cstring>
#include <iostream>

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

    ssize_t bytesReceived = recv(clientsocket, buffer, sizeof(buffer), 0);
    if (bytesReceived > 0) {
        std::cout.write(buffer, bytesReceived);
        std::cout << std::endl;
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
    char message[] = "Hello Client!";
    ssize_t byteSent = send(clientsocket, message, strlen(message), 0);
    if (byteSent == -1) {
        perror("Sending Failed!");
        close(clientsocket);
        close(serverSocket);

        return 1;
    }
    // Sending Done
    std::cin.get();

    close(clientsocket);
    close(serverSocket);

    return 0;
}
