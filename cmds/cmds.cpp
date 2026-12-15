/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmds.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimoes <msimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 12:00:48 by msimoes           #+#    #+#             */
/*   Updated: 2026/12/15 20:28:57 by msimoes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cmds.hpp"

int	cmds(std::string cmd, Client &client)
{
	std::string s1, s2;
	if(separate_cmds(cmd, s1, s2) == 1)
		return (461);
	else
	{
		if (s1.compare("PASS"))
			pass(s2, client);
		else if (s1.compare("NICK"))
			//Nick();
		else if (s1.compare("USER"))
			user(s2, client);
		else if (s1.compare("PART"))
			//Part();
		else if (s1.compare("PRIVATEMSG"))
			//Priv
		else if (s1.compare("KICK"))
			//Kick
		else if (s1.compare("INVITE"))
			//Inv
		else if (s1.compare("TOPIC"))
			//Topic
		else if (s1.compare("MODE"))
			//Mode
		else
			return (421);
	}
	return 0;
}

int check_multiple(std::string cmd)
{
	static std::string delim = "\r\n";
	int count = 0;
	std::string::size_type pos = 0;
	std::string::size_type found;
	
	while ((found = cmd.find(delim, pos)) != std::string::npos)
	{
		if (found > pos)
			++count;
		pos = found + delim.size();
	}
	if(pos < cmd.size())
		count++;
	return count;
}
