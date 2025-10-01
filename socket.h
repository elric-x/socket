#ifndef __SOCKET__
#define __SOCKET__

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

typedef enum {
	TCP,
	UDP,
}socket_type_t;

typedef struct {
	int fd;
	struct sockaddr_in addr;
	socklen_t addr_len;
}socket_t;


int socket_init(socket_t *sock, socket_type_t socket_type);
int socket_start(socket_t *sock, const char* address, unsigned int port, unsigned int backlog, int (*on_accept)(socket_t *server, socket_t *peer, void *arg));

#endif
