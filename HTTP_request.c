#include<string.h>
#include<stdlib.h>

#include "HTTP_request.h"
#include "Data_Structures/Queue.h"
int select_method(char *method){
    if (strcmp(method,"GET")==0) return GET;
    else if (strcmp(method,"POST")==0) return POST;
    else if (strcmp(method,"PUT")==0) return PUT;
    else if (strcmp(method,"HEAD")==0) return HEAD;
    else if (strcmp(method,"PATCH")==0) return PATCH;
    else if (strcmp(method,"DELETE")==0) return DELETE;
    else if (strcmp(method,"OPTIONS")==0) return OPTIONS;
    else if (strcmp(method,"TRACE")==0) return TRACE;
    else return -1;
}

struct HTTP_REQUEST http_request_constructor(char *REQUEST){
    char *request_string = malloc(strlen(REQUEST) + 1);
    strcpy(request_string, REQUEST);

    char *body_start = strstr(request_string, "\r\n\r\n");
    int sep_len = 4;
    if (!body_start) {
        body_start = strstr(request_string, "\n\n");
        sep_len = 2;
    }
    char *raw_body = NULL;
    if (body_start) {
        *body_start = '\0';
        raw_body = body_start + sep_len;
    }

    char *requestline = strtok(request_string, "\r\n");
    char *header_fields = strtok(NULL, "");
    if (header_fields) {
        char *end_hdr = strstr(header_fields, "\r\n\r\n");
        if (end_hdr) *end_hdr = '\0';
    }

    struct HTTP_REQUEST request;
    char *method = strtok(requestline, " ");
    request.method = select_method(method);

    char *uri = strtok(NULL, " ");
    request.URI = uri ? strdup(uri) : strdup("");

    char *HTTP_version = strtok(NULL, "/");
    HTTP_version = strtok(NULL, "/");
    request.HTTP_version = HTTP_version ? (float)atof(HTTP_version) : 1.1f;
    request.HeaderFields = dictionary_constructor(compare_string_keys);

    struct Queue headers = queue_constructor();
    char *token = header_fields ? strtok(header_fields, "\r\n") : NULL;
    while (token) {
        headers.push(&headers, token, strlen(token) + 1);
        token = strtok(NULL, "\r\n");
    }
    char *header = (char *)headers.peek(&headers);
    while (header) {
        char *key = strtok(header, ":");
        char *value = strtok(NULL, "\r\n");
        if (value && *value == ' ') value++;
        if (key && value) {
            request.HeaderFields.insert(&request.HeaderFields, key, strlen(key) + 1, value, strlen(value) + 1);
        }
        headers.pop(&headers);
        header = (char *)headers.peek(&headers);
    }

    if (request.method == GET) request.body = request.URI;
    else request.body = raw_body ? strdup(raw_body) : strdup("");

    free(request_string);
    return request;
}
