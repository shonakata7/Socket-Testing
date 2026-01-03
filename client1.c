#include "common.h"

int main(void) {
    int sock;
    struct sockaddr_in addr;
    Data d = { .i = 3, .c = 'p', .f = 4.5f };  // Change these to any values if necessary

    print_host();
    printf("Client-1 querying DNS for server...\n");

    // DNS lookup EXTRA CREDIT
    if (resolve_host(SERVER_HOST, &addr) != 0) return 1;

    addr.sin_port = htons(PORT);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    connect(sock, (struct sockaddr*)&addr, sizeof(addr));

    print_host();
    printf("Connection established with server.\n");
    print_host();
    printf("Sending: i=%d c='%c' f=%.3f\n", d.i, d.c, d.f);

    send(sock, &d, sizeof(Data), 0);

    close(sock);
    print_host();
    printf("Client-1 terminated.\n");
    return 0;
}