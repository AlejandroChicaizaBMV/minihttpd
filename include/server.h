#ifndef SERVER_H
#define SERVER_H

#include <netinet/in.h>

int create_server_socket(int port);

int set_nonblocking(int fd);

int accept_client(int fd, struct sockaddr_in *client_addr);

#endif
