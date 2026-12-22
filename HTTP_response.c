#include<string.h>
#include<stdlib.h>
#include <time.h>
#include <stdio.h>
#include "HTTP_response.h"

void fillheaders(struct HTTP_RESPONSE *response,char *response_bdy){
    char *server;
    server = "127.0.0.1";
    char *field;
    field = "Server";
    response->headers.insert(&response->headers,field,strlen(field)+1,server,strlen(server)+1);
    char timebuf[30];
    time_t now = time(NULL);
    struct tm gmt;
    gmtime_r(&now, &gmt);
    strftime(timebuf, 30, "%a, %d %b %Y %H:%M:%S GMT", &gmt);
    field = "Date";
    response->headers.insert(&response->headers,field,strlen(field)+1,timebuf,strlen(timebuf)+1);
    //content length and type to be filled later below in the main function.
    field = "Content-Length";
    char body_len_str[32];
    snprintf(body_len_str, sizeof(body_len_str), "%zu", strlen(response_bdy));
    response->headers.insert(&response->headers, field, strlen(field) + 1, body_len_str, strlen(body_len_str) + 1);

    field = "Content-Type";
    char *content_type;
    content_type = "text/html";
    response->headers.insert(&response->headers,field,strlen(field)+1,content_type,strlen(content_type)+1);
    
}

struct HTTP_RESPONSE http_response_constructor(int success, char *response_body) {
    char *HTTP_version = "HTTP/1.1";
    char *response_msg = success ? "200 OK" : "404 NOT FOUND";
    size_t linelen = strlen(HTTP_version) + strlen(response_msg) + 2; // ' ' + '\0'
    char *resp_line = malloc(linelen);
    snprintf(resp_line, linelen, "%s %s", HTTP_version, response_msg);
    struct HTTP_RESPONSE response;
    response.headers = dictionary_constructor(compare_string_keys);
    response.response_line = resp_line;
    response.body = response_body;
    fillheaders(&response, response_body);
    return response;
}





