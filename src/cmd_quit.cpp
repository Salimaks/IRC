/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_quit.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 16:53:41 by agleizes          #+#    #+#             */
/*   Updated: 2026/04/16 15:10:24 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

std::string SplitQuit(std::string cmd)
{
	std::stringstream ss(cmd);
	std::string command;
	std::string reason;
	ss >> command;

	std::getline(ss, reason);

	size_t pos = reason.find_first_not_of(" \t\v");
	if (pos == std::string::npos)
		return ("");

	reason = reason.substr(pos);

	if (!reason.empty() && reason[0] != ':')
		reason.insert(reason.begin(), ':');

	return (reason);
}

void Server::QUIT(std::string cmd, int fd)
{
	Client	*client = GetClient(fd);

	if (!client)
		return;

	std::string reason = SplitQuit(cmd);
	std::string msg = ":" + client->GetNickname() + "!"
		+ client->GetUsername() + "@localhost QUIT";

	if (!reason.empty())
		msg += " " + reason;
	msg += "\r\n";

	DisconnectClient(fd, msg);
}
