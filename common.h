#ifndef COMMON_H
#define COMMON_H

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>

#define PORT 8080
#define SERVER_HOST "jason-sdsu"  // Hostname will be resolved through DNS lookup
// Extra Credit Here

// Struct to hold diffrent data types that will be sentin this exact format
typedef struct {
    int   i;
    char  c;
    float f;
    // integer that will be doubled, char that increments, float that gets +1.0
} Data;

// Simple hostname printing to make screenshots easier ot understand
void print_host() {
    char name[NI_MAXHOST];
    gethostname(name, NI_MAXHOST);
    printf("[%s] ", name);
}

// Extra Credit portion 
// DNS resolve function rather than hardcoding the DNS
int resolve_host(const char *hostname, struct sockaddr_in *addr) {
    struct addrinfo hints = {0}, *res;
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    int status = getaddrinfo(hostname, NULL, &hints, &res); // used getaddrinfo() rather than gethostbyname(). Makes it IPVt safe
    if (status != 0) {
        print_host();
        printf("DNS lookup failed for %s: %s\n", hostname, gai_strerror(status));
        return -1;
    }
    *addr = *(struct sockaddr_in *)res->ai_addr;
    freeaddrinfo(res);
    return 0;
}

#endif