#include "socket.h"
#include <stdlib.h>

int main(int argc, char **argv){
	socket_t server;
	const char* Address = "127.0.0.5";
	const unsigned int Port = 5000;
	const unsigned int Backlog = 20;

	socket_init(&server, TCP);
	socket_start(&server, Address, Port, Backlog, NULL);
}
