#include<string.h>
#include<stdlib.h>
#include <time.h>

#include "HTTP_response.h"

void fillheaders(struct HTTP_RESPONSE *response,char *response_bdy){
    char *server;
    server = "127.0.0.1";
    char *field;
    field = "Server";
    response->headers.insert(&response->headers,field,sizeof(*field),server,sizeof(*server));
    char timebuf[29];
    time_t now = time(NULL);
    struct tm gmt;
    gmtime_r(&now, &gmt);
    size_t n = strftime(timebuf, 29, "%a, %d %b %Y %H:%M:%S GMT", &gmt);
    field = "Date";
    response->headers.insert(&response->headers,field,sizeof(*field),timebuf,sizeof(*timebuf));
    //content length and type to be filled later below in the main function.
    field = "Content-Length";
    int body_len = sizeof(response_bdy);
    response->headers.insert(&response->headers,field,sizeof(*field),body_len,sizeof(body_len));
    field = "Content-Type";
    char *content_type;
    content_type = "text/html";
    response->headers.insert(&response->headers,field,sizeof(*field),content_type,sizeof(*content_type));
    
}

struct HTTP_RESPONSE http_response_constructor(int success,char *response_body){
    char *HTTP_version;
    char *response_msg;
    HTTP_version = "HTTP/1.1";
    if (success) response_msg = "200 OK";
    else response_msg = "404 NOT FOUND";
    int linelen = strlen(response_msg)+strlen(HTTP_version);
    char resp_line[linelen];
    strcat(resp_line,HTTP_version);
    strcat(resp_line,response_msg);
    struct HTTP_RESPONSE response;
    response.response_line = resp_line;
    response.body = response_body;
    fillheaders(&response,response_body);
}




