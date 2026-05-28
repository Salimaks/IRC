/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_invite.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skassimi <skassimi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/12 15:35:01 by agleizes          #+#    #+#             */
/*   Updated: 2026/04/19 14:27:45 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

void Server::INVITE(std::string &cmd, int &fd)
{
	std::vector<std::string>	splited_cmd = Split_cmd(cmd);
	Client						*sender = GetClient(fd);

	if (splited_cmd.size() < 3)
	{
		_sendResponse(":localhost 461 " + sender->GetNickname()
			+ " INVITE :Not enough parameters\r\n", fd);
		return;
	}
	if (splited_cmd[2].empty() || splited_cmd[2][0] != '#')
	{
		_sendResponse(":localhost 403 " + sender->GetNickname() + " "
			+ splited_cmd[2] + " :No such channel\r\n", fd);
		return;
	}

	std::string	channel_name = splited_cmd[2].substr(1);
	Channel		*channel = GetChannel(channel_name);

	if (channel == NULL)
	{
		SendError(403, sender->GetNickname(), channel_name, fd,
			" :No such channel\r\n");
		return;
	}
	if (channel->GetClient(fd) == NULL && channel->GetAdmin(fd) == NULL)
	{
		SendError(442, sender->GetNickname(), channel_name, fd,
			" :You're not on that channel\r\n");
		return;
	}
	if (channel->GetAdmin(fd) == NULL)
	{
		SendError(482, sender->GetNickname(), channel_name, fd,
			" :You're not channel operator\r\n");
		return;
	}
	
	Client *client_to_invite = GetClientNickname(splited_cmd[1]);
	if (client_to_invite == NULL)
	{
		_sendResponse(ERR_NOSUCHNICK(sender->GetNickname(),
			splited_cmd[1]), fd);
		return;
	}
	if (channel->GetClientInChannel(splited_cmd[1]) != NULL)
	{
		_sendResponse(":localhost 443 " + sender->GetNickname() + " "
			+ splited_cmd[1] + " #" + channel_name 
			+ " :is already on channel\r\n", fd);
		return;
	}

	client_to_invite->AddChannelInvitation(channel_name);

	std::string msg1 = ":localhost 341 " + sender->GetNickname() + " "
		+ client_to_invite->GetNickname() + " #" + channel_name + "\r\n";
	_sendResponse(msg1, fd);

	std::string msg2 = ":" + sender->GetNickname() + "!" + sender->GetUsername()
		+ "@localhost INVITE " + client_to_invite->GetNickname()
		+ " #" + channel_name + "\r\n";
	_sendResponse(msg2, client_to_invite->GetFd());
}
