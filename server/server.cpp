#include "server.hpp"
//---------- Orthodox Canonical Form ------------

//Default constructor
Server::Server(): _serverFd(-1), // fd = -1 means the socket hasn't been initialized yet
					_port(0), 
					_password("")
{
}

//Constructor with arguments
Server::Server(int port, const std::string& password) : _serverFd(-1), 
														_port(port),
														_password(password)
{
}

//Copy constructor
Server::Server(const Server& other): _serverFd(-1), 
									_port(other._port), 
									_password(other._password)
{
}

//Copy assignment operator
Server& Server::operator=(const Server& other)
{
	if (this != &other)
	{
		_port = other._port;
		_password = other._password;
	}
	return (*this);
}

//Destructor
Server::~Server()
{
	if (_serverFd != -1)
	{
		close(_serverFd);
	}
}

//---------Server on the work functions-------------

//initialize socket and declare give it to Server
void Server::initSocket()
{
	_serverFd = socket(AF_INET, SOCK_STREAM, 0);

	if (_serverFd == -1)
	{
		throw std::runtime_error("Socket creation failed!!!");
	}


	/* // Create an  TCP-IPv4 socket
	int serverSocketFd = socket(AF_INET, SOCK_STREAM, 0);
	
	if (serverSocket == -1) 
	{
		std::cerr << "Socket creation failed" << std::endl;
		return (-1);
	} */
	
	std::cout << "Socket created with FD: " << _serverFd << std::endl;
}


/* 
_serverFd: Your Server now owns the socket.
_port: Uses the port provided when constructing your Server.
INADDR_ANY: Allows connections through any local network interface.
memset: Initis the entire structure to zero before assigning values.
*/
void Server::bindSocket()
{
	sockaddr_in hint;

	memset(&hint, 0, sizeof(hint));

	hint.sin_family = AF_INET;
	hint.sin_port = htons(this->_port);
	hint.sin_addr.s_addr = INADDR_ANY;

	if (bind(this->_serverFd, (sockaddr*)&hint, sizeof(hint)) == -1)
	{
		throw std::runtime_error("Can't bind to IP/port");
	}
}

void Server::listenSocket()
{
	if (listen(this->_serverFd, SOMAXCONN) == -1)
	{
		throw std::runtime_error("Can't mark socket to listening!!!");
	}
	if (fcntl(_serverFd, F_SETFL, O_NONBLOCK) == -1) //makes each socket non-blocking
	{
		close(_serverFd);
		throw std::runtime_error("Can't set non-blocking server fd!!!");
	}
}


///------new client----------


void Server::acceptClient()
{
	sockaddr_in	client;
	socklen_t	client_size = sizeof(client);

	int client_socket = accept(_serverFd, //server socket
								(sockaddr*)&client, 
								&client_size);

	if (client_socket == -1)
	{
		throw std::runtime_error("Can't accept incoming connection");
	}
	if (fcntl(client_socket, F_SETFL, O_NONBLOCK) == -1)
	{
		close(client_socket);
		throw std::runtime_error("Can't set non-blocking client fd!!!");
	}

	struct pollfd pfd;
	pfd.fd = client_socket;
	pfd.events = POLLIN;
	pfd.revents = 0;

	std::cout << "client connected, fd " << client_socket << std::endl;
	_pollFds.push_back(pfd); //add client socket to array

}

//------ handleClientData 

void Server::handleClientData(int clientFd)
{
	char buffer[1000]; 

	//basically sees if there are bytes returned from fd
	int bytes_received = recv(clientFd, buffer, sizeof(buffer), 0);

	if (bytes_received == -1)
	{
		//receiving failed
		//handle the socket error
		return;
	}
	if (bytes_received == 0)
	{
		//client disconnected
		//need to remove client from poll and close its socket
		return;
	}

	//convert received bytes into a string
	std::string received(buffer, bytes_received);

	//append received data to this client's input buffer
	//then extract and process complete IRC commands
	
}

void Server::runServer()
{
	// 1. Initialize poll()
	struct pollfd pfd;

	pfd.fd = _serverFd;
	pfd.events = POLLIN;
	pfd.revents = 0;

	_pollFds.push_back(pfd);//put listening socket in the array

	// 2. Main server loop
	while (true)
	{
		// 3. poll()
		int result = poll(&_pollFds[0], _pollFds.size(), -1);

		if (result == -1)
		{
			throw std::runtime_error("poll() failed!!!");
		}

		// 4. Check if listening socket has incoming connections
		for (size_t i = 0; i < _pollFds.size(); i++)
		{
			// poll() detected that this socket ready for reading. 
			//For listening socket, means a connection is waiting to be accepted.
			if (_pollFds[i].revents & POLLIN) 
			{
				if (_pollFds[i].fd == _serverFd)
				{ // a new connection/Client is waiting to be accepted!
					acceptClient();
				}
				else
				{// a existing client has sent data
					handleClientData(_pollFds[i].fd);
				}
			}
		}

		// 6. Handle outgoing messages
	}
}


/* void Server::runServer()
{
//Accept a call(client)
	sockaddr_in	client;
	socklen_t	client_size = sizeof(client);
	char	host[NI_MAXHOST];
	char	service[NI_MAXSERV];
	
	//---Accept incoming connection
	int client_socket = accept(_serverFd, //server socket
								(sockaddr*)&client, 
								&client_size);

	if (client_socket == -1)
	{
		std::cerr << "!!!ERROR!!! : Can't accept incoming connection" << std::endl;
		//return (-4);
	}
	
	//Close listening socket
	close(_serverFd);
	memset(host, 0, NI_MAXHOST);
	memset(service, 0, NI_MAXSERV);

	//try dysplay PC name
	int	result = getnameinfo((sockaddr*)&client, 
								sizeof(client), 
								host, 
								NI_MAXHOST, 
								service, 
								NI_MAXSERV, 
								0);

	if (result)
	{
		std::cout << host << " connected on " << "service!?" << std::endl;
	}
	else
	{
		inet_ntop(AF_INET, &client.sin_addr, host, NI_MAXHOST);
		std::cout << host << " connected on " << ntohs(client.sin_port) << std::endl;
	}
	
	// While receiving dysplay message
	char buffer [4096];
	while (true)
	{
		// Clear buffer
		memset(buffer, 0, 4096);

		// Waint for message
		int	bytes_recieved = recv(client_socket, buffer, 4096, 0);
		if (bytes_recieved == -1)
		{-
			std::cerr << "Connection issue" << std::endl;
			break;
		}
		if (bytes_recieved == 0)
		{
			std::cout << "Clinet disconnected" << std::endl;
			break;
		}

		//Nothing went wrong so display msg
		std::cout  << "Received: " << std::string(buffer, 0, bytes_recieved) << std::endl;
		// Resend message
		send(client_socket, buffer, bytes_recieved, 0);
	}
	

	// Close Socket
	close(client_socket);
} */
