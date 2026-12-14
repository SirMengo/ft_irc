/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pass.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimoes <msimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:08:03 by msimoes           #+#    #+#             */
/*   Updated: 2026/12/14 15:22:49 by msimoes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cmds.hpp"

int pass(std::string pass, Client &client)
{
	std::string testPass;

	if(pass == testPass)
	{
		client.setPasswordOk();
		return (001);
	}
	else if(pass != testPass)
		return (464);
	else if(testPass == "")
		return (461);
	else if(client.getRegistered() == true)
		return (462);
}
