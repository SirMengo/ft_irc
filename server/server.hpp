#ifndef SERVER_HPP
#define SERVER_HPP

#include <string>
#include <vector>
#include <poll.h> //struct pollfd
#include <iostream> //cout
#include <unistd.h> //close
#include <sys/socket.h> //socket functions (AF_INET, SOCK_STREAM)
#include <netinet/in.h> //socketaddr_in
#include <string.h>		//memset
#include <netdb.h>      //NI_MAXHOST, NI_MAXSERV
#include <arpa/inet.h>  //inet_pton
#include <fcntl.h>		//fcntl
#include "../client/client.hpp"
#include <map>

class Server
{
	private:
		int	_serverFd;
		int	_port;
		std::string _password;

		std::vector<struct pollfd> _pollFds;
		std::map<int, Client> _clients; // int key → Client value, sorted by key
		//std::vector<Client> _clients;
		//(class channels)
		//client_msgerror(id_error, Client_ref, error_txt);
		void	acceptClient();
		bool	handleClientData(int clientFd);
		void	removeClient(int clientFd);
		void	handleLine(Client& client, const std::string& line);

	public:
		// Orthodox Canonical Form
		Server();
		Server(const Server& other);
		Server& operator=(const Server& other);
		~Server();

		// Server initialization
		Server(int port, const std::string& password);

		void initSocket();
		void bindSocket();
		void listenSocket();
		void runServer();
};

/*    
	Server(int port, const std::string& password);
	~Server();

	void initServer();
	void run();

	void acceptNewClient();
	void receiveData(int clientFd);
	void sendData(int clientFd);
	void removeClient(int clientFd);

	void setupNonBlocking(int fd);
	void updatePollFds(); 
*/

#endif