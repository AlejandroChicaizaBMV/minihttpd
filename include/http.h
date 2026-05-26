#ifndef HTTP_H
#define HTTP_H

#include <stddef.h>

#define MAX_METHOD 8
#define MAX_PATH 256
#define MAX_VERSION 16

typedef struct {
  char method [MAX_METHOD];
  char path [MAX_PATH];
  char version [MAX_VERSION];

  char host[256];
  char connection[512];
  char user_agent[64];
}HttpRequest;

int parse_http_request(const char *buffer, HttpRequest *request);

void send_http_response(int client_fd, int status_code, const char *status_text, const char *content_type, const char *body, size_t body_length);

void send_400(int client_fd);

void send_404(int client_fd);

void send_405(int client_fd);

void send_500(int client_fd);

#endif
