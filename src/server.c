#include "../include/server.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>

int set_nonblocking(int fd){
  int flags = fcntl(fd, F_GETFL, 0);

  if (flags == -1){
    return -1;
  }

  if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1){
    return -1;
  }

  return 0;
}

int accept_client(int server_fd, struct sockaddr_in *client_addr){
  socklen_t client_len = sizeof(*client_addr);

  int client_fd = accept(server_fd, (struct sockaddr *)client_addr, &client_len);

  if (client_fd < 0){
    return -1;
  }

  if(set_nonblocking(client_fd) < 0){
    return -1;
  }

  return client_fd;
}

int create_server_socket(int port){
  int server_fd;

  struct sockaddr_in server_addr;

  // crear el socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);

  if (server_fd < 0){
    perror("socket");
    return -1;
  }

  // permitir reutilizar el puerto
  int opt = 1;

  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0){
    perror("setsockopt");
    close(server_fd);
    return -1;
  }

  // hacer al socket no bloqueante
  if(set_nonblocking(server_fd) < 0){
    perror("fcntl O_NONBLOCK");
    close(server_fd);
    return -1;
  }

  memset(&server_addr, 0, sizeof(server_addr));

  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(port);

  // Bind
  if(bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0){
    perror("bind");
    close(server_fd);
    return -1;
  }

  // Listen
  if(listen(server_fd, SOMAXCONN) < 0){
    perror("listen");
    close(server_fd);
    return -1;
  }

  return server_fd;
}

