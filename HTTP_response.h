#ifndef HTTP_RESPONSE_h
#define HTTP_RESPONSE_h
#include "Data_Structures/Dictionary/Dictionary.h"
#include <string.h>

struct HTTP_RESPONSE{
    char *response_line; //consistes of HTTP/1.1 responsemesge
    struct Dictionary headers;
    char *body;
};

struct HTTP_RESPONSE http_response_constructor(int success, char *response_body);


#endif