#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>
char message[1000000];
int main()
{
    int server_socket = socket(AF_INET,SOCK_STREAM,0);
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9002);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket,(struct sockaddr *)&server_addr,sizeof(server_addr));
    listen(server_socket,0);
    int client_socket = accept(server_socket,0,NULL);
    send(client_socket, message, sizeof(message),0);
    close(server_socket);
    return 0;
}