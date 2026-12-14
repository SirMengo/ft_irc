/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   user.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimoes <msimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:31:58 by msimoes           #+#    #+#             */
/*   Updated: 2026/12/14 15:41:08 by msimoes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cmds.hpp"

int user(std::string user, Client &client)
{
	if (user == "")
		return (461);
	if (client.getRegistered() == true)
		return (462);
	client.setRealname(user);
	return (0);
}
