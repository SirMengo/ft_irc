/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   join.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimoes <msimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:56:36 by msimoes           #+#    #+#             */
/*   Updated: 2026/12/16 03:32:51 by msimoes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cmds.cpp"

static int isolate_str(std::string &fullCh, std::string &fullPass,
					   std::string &sepCh, std::string &sepPass, int &pos)
{
	sepCh.clear();
	sepPass.clear();
	if (pos >= (int)fullCh.size())
		return (0);

	int idx = 0;
	for (int k = 0; k < pos; k++)
		if (fullCh[k] == ',')
			idx++;

	int i = pos;
	while (i < (int)fullCh.size() && fullCh[i] != ',')
		i++;
	sepCh = fullCh.substr(pos, i - pos);
	pos = i + 1;

	size_t start = 0;
	for (int n = 0; n < idx; n++)
	{
		start = fullPass.find(',', start);
		if (start == std::string::npos)
			return (1);
		start++;
	}
	if (start > fullPass.size())
		return (1);
	size_t end = fullPass.find(',', start);
	if (end == std::string::npos)
		end = fullPass.size();
	sepPass = fullPass.substr(start, end - start);
	return (1);
}

int join(std::string name, std::string pass, Channel &ch, Client &client)
{
	if (ch.exists(name) == 0)
	{
		if (ch.checkUser(client) != 0)
			return (443);
		if (ch.isInvite() == true)
			return (473);
		if (ch.checkPassword(pass) != 1)
			return (475);
		if (ch.isUserLimit() == true)
			return (471);
		ch.addUser(client);
		return (0);
	}
	createChannel(name, pass, client);
	return (0);
}

int main_join(std::string str, Channel &ch, Client &client)
{
	int pos, ret;
	std::string fullCh, fullPass, sepCh, sepPass;

	separate_cmds(str, fullCh, fullPass);
	if (fullCh.empty())
		return (461);

	pos = 0;
	while (isolate_str(fullCh, fullPass, sepCh, sepPass, pos))
	{
		if (sepCh.empty())
			continue;
		ret = join(sepCh, sepPass, ch, client);
		if (ret != 0)
			sendNumeric(client, ret, sepCh);
	}
	return (0);
}