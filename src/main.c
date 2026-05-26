#include "../include/server.h"
#include "../include/http.h"
#include "../include/files.h"
#include "../include/mime.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <limits.h>

#include <sys/socket.h>
#include <sys/epoll.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_EVENTS 64
#define BUFFER_SIZE 4096

int sanitize_path(const char *request_path, char *safe_path, size_t safe_path_size){
  char temp_path[512];

  snprintf(temp_path, sizeof(temp_path), "./www%s", request_path);

  char resolved_path[512];

  if(realpath(temp_path, resolved_path) == NULL){
    return -1;
  }

  char resolved_root[512];

  if(realpath("./www", resolved_root) == NULL){
    return -1;
  }

  if(strncmp(resolved_path, resolved_root, strlen(resolved_root)) != 0){
    return -1;
  }

  snprintf(safe_path, safe_path_size, "%s", resolved_path);

  return 0;
}

int main(){
  int server_fd = create_server_socket(PORT);

  if(server_fd < 0){
    fprintf(stderr, "Error creando servidor\n");
    return EXIT_FAILURE;
  }

  int epoll_fd = epoll_create1(0);
  if (epoll_fd < 0){
    perror("epoll_create1");
    close(server_fd);
    return EXIT_FAILURE;
  }

  // Evento para el socket servidor
  struct epoll_event ev;

  ev.events = EPOLLIN;
  ev.data.fd = server_fd;

  if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, server_fd, &ev) < 0){
    perror("epoll_ctl");
    close(server_fd);
    close(epoll_fd);
    return EXIT_FAILURE;
  }

  struct epoll_event events[MAX_EVENTS];
  printf("MiniHTTPd ejecutándose en el puerto %d\n", PORT);

  while(1){
    int nfds = epoll_wait(epoll_fd, events, MAX_EVENTS, -1);

    if (nfds < 0){
      perror("epoll_wait");
      continue;
    }

    for (int i = 0; i < nfds; i++){
      int current_fd = events[i].data.fd;

      if (current_fd == server_fd){
        // Evento en el servidor
        struct sockaddr_in client_addr;

        int client_fd = accept_client(server_fd, &client_addr);

        if(client_fd < 0){
          continue;
        }

        // Registrar al cliente en epoll
        struct epoll_event client_event;

        client_event.events = EPOLLIN;
        client_event.data.fd = client_fd;

        if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_fd, &client_event) < 0){
          perror("epoll_ctl client");
          close(client_fd);
          continue;
        }
      }else {
        //Evento en el cliente
        char buffer[BUFFER_SIZE];

        memset(buffer, 0, sizeof(buffer));

        ssize_t bytes_read = recv(current_fd, buffer, sizeof(buffer) - 1, 0);

        if(bytes_read <= 0){
          printf("Cliente desconectado\n");
          epoll_ctl(epoll_fd, EPOLL_CTL_DEL, current_fd, NULL);
          close(current_fd);
          continue;
        }

        // Parsear HTTP
        HttpRequest request;

        if(parse_http_request(buffer, &request) < 0){
          send_400(current_fd);
          continue;
        }

        printf("Method: %s\n", request.method);
        printf("Path: %s\n", request.path);
        printf("Version: %s\n", request.version);

        printf("Host: %s\n", request.host);
        printf("User-Agent: %s\n", request.user_agent);
        printf("Connection: %s\n", request.connection);

        if(strcmp(request.method, "GET") != 0){
          send_405(current_fd);
          continue;
        }

        char filepath[512];

        const char *request_path;

        if(strcmp(request.path, "/") == 0){
          request_path = "/index.html";
        }else {
          request_path = request.path;
        }

        // Sanitizar el path (Evitar GET ../../etc/passwd)
        if(sanitize_path(request_path, filepath, sizeof(filepath)) < 0){
          send_404(current_fd);
          continue;
        }

        size_t file_size;

        char *file_content = read_file(filepath, &file_size);

        if(!file_content){
          send_404(current_fd);
          continue;
        }

        const char *mime_type = get_mime_type(filepath);

        send_http_response(current_fd, 200, "OK", mime_type, file_content, file_size);

        free(file_content);
      }
    }
  }

  close(server_fd);
  close(epoll_fd);
  return EXIT_SUCCESS;
}
