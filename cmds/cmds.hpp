/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmds.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimoes <msimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 12:00:41 by msimoes           #+#    #+#             */
/*   Updated: 2026/12/14 15:41:25 by msimoes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CMDS_HPP
# define CMDS_HPP

# include <iostream>
# include <string>
# include "../client/client.hpp"

 int	separate_cmds(std::string &cmd, std::string &s1, std::string &s2);
 int	pass(std::string pass, Client &client);
 int	user(std::string user, Client &client);

#endif