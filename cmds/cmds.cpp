/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmds.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimoes <msimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 12:00:48 by msimoes           #+#    #+#             */
/*   Updated: 2026/11/30 14:48:48 by msimoes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cmds.hpp"

int	cmds(std::string cmd)
{
	std::string options[] = {"PASS" , "NICK", "USER", 
							 "JOIN", "PART", "PRIVATEMSG", 
							 "KICK", "INVITE", "TOPIC", "MODE"};
	std::string s1, s2;
	if(separate_cmds(cmd, s1, s2) == 1)
	{
		//no args (function without args)
		return 0;
	}
	return 0;
}

int main()
{
	cmds("JOIN #channel");
}