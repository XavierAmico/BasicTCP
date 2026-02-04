#include "server.h"

int main()
{
	Server server;

	if (!server.createSocket()) return 1;
	if (!server.bindSocket()) return 1;
	if (!server.startListening()) return 1;

	int client = server.acceptClient();

	if (client >= 0) {server.sendMsg(client);}

	return 0;
}
