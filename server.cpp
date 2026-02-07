#include "server.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <iostream>
#include <cstring>

// Socket Connection using Ipv4
bool Server::createSocket()
{
	// AF_INET means IPv4 and Sock Stream means a TCP socket
	server_fd = ::socket(AF_INET,SOCK_STREAM, 0);
	if (server_fd < 0)	{perror("Socket Creation Failed"); return false;}
	return true;
}

bool Server::bindSocket()
{
	struct sockaddr_in address;
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = INADDR_ANY;

	// htons: "Host to Network Short" converts port to big endian
	// which is standard for internet communication 
	address.sin_port = htons(port);

	// Links the socket (server_fd) to the phsitcal ip
	// casting to sockaddr is required because bind is generic

	if (::bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0)
	{perror("Bind failed"); return false;}

	return true;
}

bool Server::startListening()
{
	// Mark socket as passibe to accept incoming connections
	// 3 is the backlog (max pending connections)
	if (::listen(server_fd, 3) < 0)
	{
		perror("Listen failed");
		return false;
	}

	std::cout << "Server listening on port " << port << "..." <<  std::endl;
	return true;
}

int Server::acceptClient()
{
	struct sockaddr_in address;
	socklen_t addrlen = sizeof(address);

	// This blocks until a client connects (code pauses here)
	int new_socket = ::accept(server_fd, (struct sockaddr*)&address, &addrlen);

	if (new_socket < 0)
	{
		perror("Accept Failed");
		return -1;
	}

	return new_socket;
}
void Server::sendMsg(int client_fd)
{
	const char* msg = "Hello from server!\n";
	::send(client_fd, msg, strlen(msg), 0);

	char buffer[1024];
	memset(buffer, 0, sizeof(buffer));

	int bytes_received = recv(client_fd, buffer, sizeof(buffer) - 1, 0);

	if (bytes_received > 0)
	{
		std::cout << "Client says: " << buffer << std::endl;
	}
	else if (bytes_received == 0)
	{
		std::cout << "Client disconnected\n";
	}
	else
	{
		perror("recv failed");
	}

	close(client_fd);
}
