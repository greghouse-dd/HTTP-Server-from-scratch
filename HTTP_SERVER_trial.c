#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include "HTTP_request.h"
int main(void) {
    FILE *html_data = fopen("index.html", "rb");
    if (!html_data) {
        perror("fopen");
        return 1;
    }

    char response_data[8192];
    size_t body_len = fread(response_data, 1, sizeof(response_data) - 1, html_data);
    
    response_data[body_len] = '\0';
    fclose(html_data);

    char http_header[10000];
    int header_len = snprintf(
        http_header,
        sizeof(http_header),
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html; charset=utf-8\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n"
        "\r\n"
        "%s",
        body_len,
        response_data
    );

    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        return 1;
    }

    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9001);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        close(server_socket);
        return 1;
    }

    if (listen(server_socket, 5) < 0) {
        perror("listen");
        close(server_socket);
        return 1;
    }

    int i = 1;
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("accept");
            continue;
        }

        // Drain the incoming request before replying
        char req_buf[1024];
        ssize_t bytes_read = recv(client_socket, req_buf, sizeof(req_buf) - 1, 0);
        if (bytes_read <= 0) {
            close(client_socket);
            continue;
        }
        req_buf[bytes_read] = '\0';
        //Request came. NOW PROCESS IT
        struct HTTP_REQUEST request = http_request_constructor(req_buf);
        
        size_t total_sent = 0;
        while (total_sent < (size_t)header_len) {
            ssize_t sent = send(client_socket, http_header + total_sent, (size_t)header_len - total_sent, 0);
            if (sent <= 0) break;
            total_sent += (size_t)sent;
        }

        printf("SERVING REQUEST: %d\n", i++);
        close(client_socket);
    }

    close(server_socket);
    return 0;
}
