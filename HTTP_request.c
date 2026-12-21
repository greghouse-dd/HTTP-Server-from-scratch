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
    char request_string[strlen(REQUEST)];
    strcpy(request_string,REQUEST);
    char *requestline = strtok(request_string,"\n");
    for(int i=0;i<=strlen(request_string)-2;i++){
        if (request_string[i]=='\n' && request_string[i+1]=='\n'){
            request_string[i+1] = '|';
            break;
        }
    }
    char *header_fields = strtok(NULL,"|");
    char *body = strtok(NULL,"\0");

    struct HTTP_REQUEST request;

    char *method = strtok(requestline," ");
    request.method = select_method(method);

    request.URI = strtok(NULL," ");

    char *HTTP_version = strtok(NULL,"/");
    HTTP_version= strtok(NULL,"/");
    request.HTTP_version = (float) atof(HTTP_version); //request line processed complete
    request.HeaderFields = dictionary_constructor(compare_string_keys);

    struct Queue headers = queue_constructor();
    char *token = strtok(header_fields,"\n");
    while (token){
        headers.push(&headers,token,sizeof(*token));
        token = strtok(NULL,"\n");
    }
    char *header =(char *) headers.peek(&headers);
    while (header){
        char *key = strtok(header,":");
        char *value = strtok(NULL,"\n");
        request.HeaderFields.insert(&request.HeaderFields,key,sizeof(*key),value,sizeof(*value));
        headers.pop(&headers);
        header = (char *) headers.peek(&headers);
    }
    if (request.method==GET)request.body = request.URI;
    else request.body = strtok(request_string,"\0");
}