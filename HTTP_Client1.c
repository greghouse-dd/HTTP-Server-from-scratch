#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <IPv4_address>\n", argv[0]);
        return 1;
    }

    const char *address = argv[1];
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in socket_addr;
    memset(&socket_addr, 0, sizeof(socket_addr));
    socket_addr.sin_family = AF_INET;
    socket_addr.sin_port = htons(9001); // Matched to server port

    if (inet_aton(address, &socket_addr.sin_addr) == 0) {
        fprintf(stderr, "Invalid IPv4 address: %s\n", address);
        close(client_socket);
        return 1;
    }

    if (connect(client_socket, (struct sockaddr *)&socket_addr, sizeof(socket_addr)) < 0) {
        perror("connect");
        close(client_socket);
        return 1;
    }

    const char request[] = "POST /Data_Structures/trial HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\nabcd1234\0";
    size_t total_sent = 0;
    size_t req_len = strlen(request);
    while (total_sent < req_len) {
        ssize_t sent = send(client_socket, request + total_sent, req_len - total_sent, 0);
        printf ("%s\n", request);
        if (sent <= 0) {
            perror("send");
            close(client_socket);
            return 1;
        }
        total_sent += (size_t)sent;
    }

    char response[4096];
    ssize_t bytes_received;
    while ((bytes_received = recv(client_socket, response, sizeof(response) - 1, 0)) > 0) {
        response[bytes_received] = '\0';
        printf("%s", response);
    }
    if (bytes_received < 0) {
        perror("recv");
    }
    printf("\n");

    close(client_socket);
    return 0;
}
