#ifndef HTTP_REQUEST_h
#define HTTP_REQUEST_h

#include "Data_Structures/Dictionary/Dictionary.h"
enum HTTP_METHODS{
    GET,
    POST,
    PUT,
    HEAD,
    PATCH,
    DELETE,
    CONNECT,
    OPTIONS,
    TRACE
}; //RESTFUL APIS - message sending framework

struct HTTP_REQUEST{
    int method;
    char *URI;
    float HTTP_version;
    struct Dictionary HeaderFields;
    char *body;
};
struct HTTP_REQUEST http_request_constructor(char *REQUEST);


#endif
