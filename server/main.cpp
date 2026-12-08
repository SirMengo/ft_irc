//#include "main.hpp"

#include <iostream>
#include <sys/socket.h> //socket functions

#include <stdlib.h>		//atoi
#include <iostream>
#include <string>
#include <unistd.h>
#include "server.hpp"

// argv[1] = port
// argv[2] = password
int main(int argc, char** argv)
{
	
	if (argc != 3)
    {
        std::cerr << "!!!Invalid arguments!!!\nUsage: ./ircserv <port> <password>" << std::endl;
        return (1);
    }

	try
	{
		
		Server server(atoi(argv[1]), argv[2]);


		server.initSocket();
		server.bindSocket();
		server.listenSocket();
		server.runServer();
	}
	catch (const std::exception& error)
	{
		std::cerr << "Error: " << error.what() << std::endl;
		return (1);
	}
	//---------------------------------------------

	

	//delete server;
	return (0);
}
