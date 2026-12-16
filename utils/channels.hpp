#ifndef HEADER_HPP
# define HEADER_HPP

# include <iostream>
# include <string>
# include "../client/client.hpp"

class	Channel{

	public:

	private:
		std::string		_name;
		std::string		_topic;
		std::string		_pass;
		bool			_inviteOnly;
		bool			_limit;
		bool			_passExist;
		int				_userLimit;
		int				_countClient;
		
};

#endif