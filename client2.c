#include "common.h"

int main(void) {
    int sock;
    struct sockaddr_in addr;
    Data received;

    print_host();
    printf("Client-2 querying DNS for server...\n");

    // DNS lookup EXTRA CREDIT
    if (resolve_host(SERVER_HOST, &addr) != 0) return 1;

    addr.sin_port = htons(PORT);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    connect(sock, (struct sockaddr*)&addr, sizeof(addr));

    print_host();
    printf("Connection established with server.\n");

    recv(sock, &received, sizeof(Data), 0);

    print_host();
    printf("Received: i=%d c='%c' f=%.3f\n", received.i, received.c, received.f);

    close(sock);
    print_host();
    printf("Client-2 terminated.\n");
    return 0;
}