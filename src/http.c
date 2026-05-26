#include "../include/http.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <sys/socket.h>

int parse_http_request(const char *buffer, HttpRequest *request){
  memset(request, 0, sizeof(HttpRequest));

  char temp[4096];

  snprintf(temp, sizeof(temp), "%s", buffer);

  char *line = strtok(temp, "\r\n");

  if(line == NULL){
    return -1;
  }

  if(sscanf(line, "%15s %25s %15s", request->method, request->path, request->version) != 3){
    return -1;
  }

  while((line = strtok(NULL, "\r\n")) != NULL){

    if(strncmp(line, "Host:", 5) == 0){
      // Host
      sscanf(line, "Host: %255[^\r\n]", request->host);
    } // User Agent
    else if(strncmp(line, "User-Agent:",11) == 0){
      sscanf(line, "User-Agent: %511[^\r\n]", request ->user_agent);
    } // Connection
    else if(strncmp(line, "Connection:", 11) == 0){
      sscanf(line, "Connection: %63[^\r\n]", request->connection);
    }
  }
  return 0;
}

// Enviar respuesta HTTP
void send_http_response(int client_fd, int status_code, const char *status_text, const char *content_type, const char *body, size_t body_length){
  char headers[1024];

  int headers_length = snprintf(
    headers,
    sizeof(headers),

    "HTTP/1.1 %d %s\r\n"
    "Content-Type: %s\r\n"
    "Content-Length: %ld\r\n"
    "Connection: keep-alive\r\n"
    "\r\n",

    status_code,
    status_text,
    content_type,
    body_length
  );

  send(client_fd, headers, headers_length, 0);
  send(client_fd, body, body_length, 0);
}

void send_400(int client_fd){
  const char *body = "400 Bad Request";

  send_http_response(client_fd, 400, "Bad Request", "text/plain", body, strlen(body));
}

void send_404(int client_fd){
  const char *body = "404 Not Found";
  send_http_response(client_fd, 404, "Not Found", "text/plain", body, strlen(body));
}

void send_405(int client_fd){
  const char *body = "405 Method Not Allowed";

  send_http_response(client_fd, 405, "Method Not Allowed", "text/plain", body, strlen(body));
}

void send_500(int client_fd){
  const char *body = "500 Internal Server Error";

  send_http_response(client_fd, 500, "Internal Server Error", "text/plain", body, strlen(body));
}
