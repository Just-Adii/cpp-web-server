#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdio>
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

    int result = connect(clientSocket, reinterpret_cast<sockaddr*>(&address), sizeof(address));
    if (result == -1) {
        perror("Connection failed!");
        close(clientSocket);
        return 1;
    }
    std::cout << "Successfully connected to Server!" << std::endl;

    std::cin.get();

    close(clientSocket);
    return 0;
}
