#include "common.h"

int main(void) {
    int serv_fd, cli1_fd, cli2_fd; // socket f ile descriptors
    struct sockaddr_in addr, cli_addr; // server and cleitn address
    socklen_t cli_len = sizeof(cli_addr); // length for accepting address
    Data before, after; // original and modified packets

    print_host();
    printf("Server waiting for Client-1 on port %d...\n", PORT);

    // Create tCP sockets
    serv_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Setting up the server in server address to structure
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    // Binding sockets to port and listening
    bind(serv_fd, (struct sockaddr*)&addr, sizeof(addr));
    listen(serv_fd, 5);

    // When Client 1 Connects
    cli1_fd = accept(serv_fd, (struct sockaddr*)&cli_addr, &cli_len);
    char cli_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &cli_addr.sin_addr, cli_ip, INET_ADDRSTRLEN);
    print_host();
    printf("Connection established with Client-1 (%s)\n", cli_ip);

    // receives the data from Client 1
    recv(cli1_fd, &before, sizeof(Data), 0);

    // Modify the data as required
    after.i = before.i * 2;
    after.f = before.f + 1.0f;
    after.c = (before.c == 'z') ? 'a' : before.c + 1;

    // The server then prints the original values that it received and the modified values as well 
    // (label these values as “Before” and “After” values). 
    print_host();
    printf("Before: i=%d c='%c' f=%.3f\n", before.i, before.c, before.f);
    print_host();
    printf("After: i=%d c='%c' f=%.3f\n", after.i, after.c, after.f);

    // Done with Client 1
    close(cli1_fd);

    print_host();
    printf("Server waiting for Client-2...\n");

    // Client 2 connection from here
    cli2_fd = accept(serv_fd, (struct sockaddr*)&cli_addr, &cli_len);
    inet_ntop(AF_INET, &cli_addr.sin_addr, cli_ip, INET_ADDRSTRLEN);
    print_host();
    printf("Connection established with Client-2 (%s)\n", cli_ip);
    
    // Sends the modified data to Client 2
    send(cli2_fd, &after, sizeof(Data), 0);

    // Done with Client 2 and server
    close(cli2_fd);
    close(serv_fd);

    print_host();
    printf("All processes terminated.\n");
    return 0;
}