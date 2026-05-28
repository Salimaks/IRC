/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_auth.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skassimi <skassimi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 01:46:57 by skassimi          #+#    #+#             */
/*   Updated: 2026/04/20 12:44:49 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

void Server::Client_authen(int fd, std::string cmd)
{
	Client *client = GetClient(fd);

	cmd = cmd.substr(4);
	size_t pos = cmd.find_first_not_of("\t\v ");
	if (pos != std::string::npos)
	{
		cmd = cmd.substr(pos);
		if (cmd[0] == ':')
			cmd.erase(cmd.begin());
	}

	if (pos == std::string::npos || cmd.empty())
	{
		_sendResponse(ERR_NOTENOUGHPARAM(std::string("*"), std::string("PASS")), fd);
		return;
	}
	if (!client->GetRegistered())
	{
		if (cmd == this->password)
			client->SetRegistered(true);
		else
			_sendResponse(ERR_INCORPASS(std::string("*")), fd);
	}
	else
		_sendResponse(ERR_ALREADYREGISTERED(GetClient(fd)->GetNickname()), fd);
}


void Server::Set_Username(std::string &username, int fd)
{
	std::vector<std::string> splited_cmd = Split_cmd(username);
	Client *client = GetClient(fd);

	if (client && splited_cmd.size() < 5)
	{
		_sendResponse(ERR_NOTENOUGHPARAM(std::string("*"), std::string("USER")), fd);
		return;
	}
	if (client != NULL && !client->GetUsername().empty())
	{
		_sendResponse(ERR_ALREADYREGISTERED(client->GetNickname()), fd);
		return;
	}
	client->SetUsername(splited_cmd[1]);

	if (client != NULL              &&
		client->GetRegistered()     &&
		!client->GetUsername().empty() &&
		!client->GetNickname().empty() &&
		client->GetNickname() != "*"   &&
		!client->GetLogedin())
	{
		client->SetLogedin(true);
		_sendResponse(RPL_CONNECTED(client->GetNickname()), fd);
	}
}


void Server::Set_Nickname(std::string nickname, int fd)
{
	nickname = nickname.substr(4);
	size_t pos = nickname.find_first_not_of("\t\v ");
	if (pos < nickname.size())
	{
		nickname = nickname.substr(pos);
		if (!nickname.empty() && nickname[0] == ':')
			nickname.erase(nickname.begin());
	}

	Client *client = GetClient(fd);
	if (!client)
		return;

	if (pos == std::string::npos || nickname.empty())
	{
		_sendResponse(ERR_NONICKNAME(std::string("*")), fd);
		return;
	}
	if (NickNameInUse(nickname) && client->GetNickname() != nickname)
	{
		_sendResponse(ERR_NICKINUSE(std::string("*"), nickname), fd);
		return;
	}
	if (!IsNicknameValid(nickname))
	{
		_sendResponse(ERR_ERRONEUSNICK(std::string(nickname)), fd);
		return;
	}

	std::string oldnick = client->GetNickname();
	client->SetNickname(nickname);

	// Propagate the new nickname inside every channel the client is in
	for (size_t i = 0; i < Channels.size(); i++)
	{
		Client *cl = Channels[i].GetClientInChannel(oldnick);
		if (cl)
			cl->SetNickname(nickname);
	}
	if (!oldnick.empty() && oldnick != "*" && oldnick != nickname)
	{
		std::string msg = ":" + oldnick + "!" + client->GetUsername()
			+ "@localhost NICK :" + nickname + "\r\n";

		_sendResponse(msg, fd);
		BroadcastNickChange(oldnick, nickname);
		return;
	}

	if (client              &&
		client->GetRegistered()     &&
		!client->GetUsername().empty() &&
		!client->GetNickname().empty() &&
		!client->GetLogedin())
	{
		client->SetLogedin(true);
		_sendResponse(RPL_CONNECTED(client->GetNickname()), fd);
	}
}


bool Server::NickNameInUse(std::string &name)
{
	for (size_t i = 0; i < this->Clients.size(); i++)
	{
		if (this->Clients[i].GetNickname() == name)
			return true;
	}
	return false;
}

bool Server::IsNicknameValid(std::string &name)
{
	if (name.empty())
		return false;

	unsigned char first = static_cast<unsigned char>(name[0]);
	if (!std::isalpha(first)
		&& first != '[' && first != ']' && first != '\\'
		&& first != '`' && first != '_' && first != '^'
		&& first != '{' && first != '|' && first != '}')
		return false;

	for (size_t i = 1; i < name.size(); i++)
	{
		unsigned char c = static_cast<unsigned char>(name[i]);
		if (!std::isalnum(c)
			&& c != '-'
			&& c != '.'
			&& c != '[' && c != ']' && c != '\\'
			&& c != '`' && c != '_' && c != '^'
			&& c != '{' && c != '|' && c != '}')
			return false;
	}
	return true;
}
