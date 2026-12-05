#include <sys/socket.h>
#include <unistd.h>

#include <iostream>

int main() {
    int s1 = socket(AF_INET, SOCK_STREAM, .0);  // AF_INET - IPv4
    int s2 = socket(AF_INET, SOCK_STREAM, .0);  // SOCK_STREAM - TCP ; SOCK_DGRAM - UDP
    int s3 = socket(AF_INET, SOCK_STREAM, .0);  // .0 - Tells to take defaulr for prev two choice

    std::cout << s1 << std::endl;
    std::cout << s2 << std::endl;
    std::cout << s3 << std::endl;

    close(s2);

    int s4 = socket(AF_INET, SOCK_STREAM, .0);

    std::cout << s4 << std::endl;

    close(s1);
    close(s3);
    close(s4);

    return 0;
}
