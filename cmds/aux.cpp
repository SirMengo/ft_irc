/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   aux.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimoes <msimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 13:57:13 by msimoes           #+#    #+#             */
/*   Updated: 2026/11/30 13:57:33 by msimoes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cmds.cpp"

int	separate_cmds(std::string &cmd, std::string &s1, std::string &s2)
{	
	size_t pos = cmd.find(' ');
	if(pos == std::string::npos)
	{
		s1 = cmd;
		s2 = ' ';
		return 1;
	}
	s1 = cmd.substr(0, pos);
	s2 = cmd.substr(pos + 1);
	return 0;
}
