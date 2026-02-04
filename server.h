class Server
{
	public:
	bool createSocket();
	bool bindSocket();
	bool startListening();
	int acceptClient();
	void sendMsg(int client_fd);


	private:
	int server_fd;
	int new_socket;
	int port = 8080; // this will be our default port
};
