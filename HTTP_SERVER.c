#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include "HTTP_request.h"
#include "HTTP_response.h"

#define DIC &response.headers;

struct HTTP_RESPONSE request_handler(struct HTTP_REQUEST request){
    char *url = request.URI;
    const char *base_dir = ".";
    size_t path_len = strlen(base_dir) + strlen(url) + strlen(".html") + 1;
    char path[path_len];

    int success=1;
    struct HTTP_RESPONSE response;
    if (request.method == GET) {
        snprintf(path, path_len, "%s%s.html", base_dir, url);
        
        FILE *f = fopen(path,"r");
        if (!f){
            success = 0;
            response = http_response_constructor(0,"");
            return response;
        }
        success = 1;
        fseek(f,0,SEEK_END);
        long fsize = ftell(f);
        fseek(f,0,SEEK_SET);
        char *buffer = malloc(fsize+1);
        fread(buffer,1,fsize,f);
        buffer[fsize] = '\0';
        fclose(f);
        response = http_response_constructor(1,buffer);
        return response;
    } else if (request.method == POST) {
        //HANDLE THE REQUEST FURTHER
        //assuming succesfull
        int msglen = strlen("SUBMITTED SUCCESSFULLY!\n");
        int resp_len = msglen+strlen(request.body)+1;

        char *response_bdy = malloc(resp_len);
        if (!response_bdy) {
            response = http_response_constructor(0, "OUT OF MEMORY");
            return response;
        }
        snprintf(response_bdy, resp_len, "SUBMITTED SUCCESSFULLY!\n%s", request.body);
        response = http_response_constructor(success,response_bdy);
        return response;
    } else if (request.method == PUT) {
        //HANDLE THE REQUEST FURTHER
        //assuming succesfull
        int msglen1 = strlen("UPDATED SUCCESSFULLY!\n");
        char response_bdy1[msglen1+strlen(request.body)];
        strcpy(response_bdy1,"UPDATED SUCCESSFULLY!\n");
        strcpy(response_bdy1,request.body);
        response = http_response_constructor(success,response_bdy1);
        return response;
    } else if (request.method == HEAD) {
        snprintf(path, path_len, "%s%s.html", base_dir, url);
        
        FILE *f = fopen(path,"r");
        if (!f){
            success = 0;
            response = http_response_constructor(0,"");
            return response;
        }
        if (!f){
            success = 0;
            response = http_response_constructor(0,"");
            return response;
        }
        success = 1;
        fseek(f,0,SEEK_END);
        long fsize = ftell(f);
        fseek(f,0,SEEK_SET);
        char *buffer = malloc(fsize+1);
        fread(buffer,1,fsize,f);
        buffer[fsize] = '\0';
        fclose(f);
        response = http_response_constructor(1,"");
        return response;
    } else if (request.method == DELETE) {
        //HANDLE THE REQUEST FURTHER
        //assuming succesfull
        int msglend = strlen("DELETED SUCCESSFULLY!\n");
        char response_bdyd[msglend+strlen(request.body)];
        strcpy(response_bdyd,"DELETED SUCCESSFULLY!\n");
        strcpy(response_bdyd,request.body);
        response = http_response_constructor(success,response_bdyd);
        return response;
    } else {
        response = http_response_constructor(0,"BAD REQUEST");
        return response;
    }

}

void send_response(int client_socket,struct HTTP_RESPONSE response){
    int saved_stdout = dup(STDOUT_FILENO);   // save original stdout so you can restore it
    dup2(client_socket, STDOUT_FILENO);      // redirect stdout -> client socket
    //printf("HTTP/1.1 200 OK\r\nContent-Length: %zu\r\n\r\n", body_len);
    const char *len    = response.headers.search(&response.headers, "Content-Length", strlen("Content-Length") + 1);
    const char *type   = response.headers.search(&response.headers, "Content-Type",   strlen("Content-Type") + 1);
    const char *server = response.headers.search(&response.headers, "Server",         strlen("Server") + 1);
    const char *date   = response.headers.search(&response.headers, "Date",           strlen("Date") + 1);
    printf(
        "%s\r\n"
        "Server: %s\r\n"
        "Date: %s\r\n"
        "Content-Length: %s\r\n"
        "Content-Type: %s\r\n"
        "\r\n"
        "%s",
        response.response_line,
        server ? server : "",
        date   ? date   : "",
        len    ? len    : "0",
        type   ? type   : "application/octet-stream",
        response.body
    );


    fflush(stdout);                          // critical: push out of stdio buffer before restoring/closing

    dup2(saved_stdout, STDOUT_FILENO);       // restore original stdout
    close(saved_stdout);

}


int main()
{
    int server_socket = socket(AF_INET, SOCK_STREAM, 0); //initialize
    if (server_socket < 0) {
        perror("socket");
        return 1;
    }
    struct sockaddr_in server_address;//configure the server info
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(9001);
    server_address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {//bind to socket to adress
        perror("bind");
        close(server_socket);
        return 1;
    }

    if (listen(server_socket, 5) < 0) { //listen to port, 5 requests max
        perror("listen");
        close(server_socket);
        return 1;
    }
    int requests = 1;
    while(requests){
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("accept");
            continue;
        }
        char req_buf[1024];
        ssize_t bytes_read = recv(client_socket, req_buf, sizeof(req_buf) - 1, 0);
        req_buf[(int)bytes_read] = '\0';

        //Request came. NOW PROCESS IT
        struct HTTP_REQUEST request = http_request_constructor(req_buf);
        struct HTTP_RESPONSE response = request_handler(request);
        send_response(client_socket,response);
        close(client_socket);
    }
}


//gcc -Wall -Wextra   HTTP_SERVER.c HTTP_response.c HTTP_request.c   Data_Structures/Dictionary/*.c   Data_Structures/Trees/*.c   Data_Structures/LinkedList.c   Data_Structures/Node.c   Data_Structures/Queue.c   -o HTTP_SERVER

