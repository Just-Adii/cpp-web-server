#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdio>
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

    std::cout << "Socket Successfully Bound!" << std::endl;

    std::cout << "Press Enter to close the socket." << std::endl;

    std::cin.get();

    close(serverSocket);

    return 0;
}
