#include "socket.h"
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>


int socket_init(socket_t *sock, socket_type_t socket_type){
	switch(socket_type){
		case TCP:
			sock->fd = socket(AF_INET, SOCK_STREAM, 0);
			break;
		case UDP:
			sock->fd = socket(AF_INET, SOCK_DGRAM, 0);
			break;
		default:
			fprintf(stderr, "Invalid/Unsupported socket type\n");
			return -1;
	}

	if(sock->fd == -1){
		fprintf(stderr, "%s:%d\n\t%s\n", __FILE__, __LINE__, strerror(errno));
		return -1;
	}
	return 0;
}

int socket_bind(socket_t *sock, const char* address, unsigned int port){
	struct sockaddr_in addr;
	memset(&addr, 0, sizeof(addr));

	addr.sin_family = AF_INET;
	addr.sin_port = htons(port);
	if(inet_aton(address, &addr.sin_addr) == 0){
		fprintf(stderr, "Invalid address\n");
		return -1;
	}
	int bind_res = bind(sock->fd, (struct sockaddr *)&addr, sizeof(addr));
	if(bind_res == -1){
		fprintf(stderr, "%s:%d\n\t%s\n", __FILE__, __LINE__, strerror(errno));
		return -1;
	}
	return 0;
}

int socket_listen(socket_t *sock, unsigned int backlog){
	int listen_res = listen(sock->fd, backlog);
	if(listen_res == -1){
		fprintf(stderr, "%s:%d\n\t%s\n", __FILE__, __LINE__, strerror(errno));
		return -1;
	}
	return 0;
}

void socket_accept(socket_t *sock, int (*on_accept)(socket_t *server, socket_t *peer, void *arg)){
	socket_t peer;
	peer.addr_len = sizeof(peer.addr);
	while(1){
		peer.fd = accept(sock->fd, (struct sockaddr *) &peer.addr, &peer.addr_len);
		if(peer.fd == -1){
			fprintf(stderr, "%s:%d\n\t%s\n", __FILE__, __LINE__, strerror(errno));
			continue;
		}
		socket_t *new_peer = malloc(sizeof(socket_t));
		if(!new_peer){
			fprintf(stderr, "%s:%d\n\tMemory allocation error\n", __FILE__, __LINE__);
			continue;
		}
		on_accept(sock, new_peer, NULL);
	}
}

int socket_start(socket_t *sock, const char* address, unsigned int port, unsigned int backlog, int (*on_accept)(socket_t *server, socket_t *peer, void *arg)){
	if(!sock){
		fprintf(stderr, "%s:%d\n\tInvalid socket server\n", __FILE__, __LINE__);
		return -1;
	}
	if(socket_bind(sock, address, port) != 0){
		fprintf(stderr, "%s:%d\n\tFailed to start the socket\n", __FILE__, __LINE__);
		return -1;
	}
	if(socket_listen(sock, backlog) != 0){
		fprintf(stderr, "%s:%d\n\tFailed to start the socket\n", __FILE__, __LINE__);
		return -1;
	}
	socket_accept(sock, on_accept);
	return 0;
}
