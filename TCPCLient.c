#include <stdio.h>
#include <stdlib.h>
#include<sys/types.h>//def for sock functions and apis
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>
char buff[10000] = "YOU HAVE REACHED THE CLIENT!";

int main()
{
    //creatting a socket
    int network_socket = socket(AF_INET,SOCK_STREAM,0);
    //endpoint created, create adress structure now for socket
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9002);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    int connection_status = connect(network_socket,(struct sockaddr *)&server_addr,sizeof(server_addr));
    if (connection_status<0) printf("Error while connecting the socket\n");
    while (1){
        recv(network_socket,&buff,10000,0);
    //clost the socket after printing data
        printf ("%s\n", buff);
    }
    close(network_socket);
    return 0;
}

