/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_commands.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skassimi <skassimi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 01:46:02 by skassimi          #+#    #+#             */
/*   Updated: 2026/04/21 19:18:01 by skassimi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"


std::vector<std::string> Server::Split_cmd(std::string &str)
{
	std::vector<std::string> cmd;
	std::istringstream stm(str);
	std::string word;

	while (stm >> word)
	{
		cmd.push_back(word);
		word.clear();
	}
	return cmd;
}

bool Server::NotRegistered(int fd)
{
	if (!GetClient(fd)                           ||
		GetClient(fd)->GetNickname().empty()     ||
		GetClient(fd)->GetUsername().empty()     ||
		GetClient(fd)->GetNickname() == "*"      ||
		!GetClient(fd)->GetLogedin())
		return false;
	return true;
}

void Server::PING(std::string &cmd, int fd)
{
	std::vector<std::string> token = Split_cmd(cmd);
	std::string response = "PONG";

	if (token.size() > 1)
	{
		size_t pos = cmd.find(' ');
		if (pos != std::string::npos)
			response += cmd.substr(pos);
	}
	response += "\r\n";
	_sendResponse(response, fd);
}


void Server::Parse_cmd(std::string &cmd, int fd)
{
	if (cmd.empty())
		return;

	size_t found = cmd.find_first_not_of(" \t\v");
	if (found != std::string::npos)
		cmd = cmd.substr(found);

	std::vector<std::string> token = Split_cmd(cmd);
	if (token.empty())
		return;

	std::string command = token[0];

	
	if (command == "PING" || command == "ping")
		return (PING(cmd, fd));
	if (command == "PONG" || command == "pong")
		return;
	if (command == "PASS" || command == "pass")
		return (Client_authen(fd, cmd));
	if (command == "NICK" || command == "nick")
		return (Set_Nickname(cmd, fd));
	if (command == "USER" || command == "user")
		return (Set_Username(cmd, fd));
	if (command == "QUIT" || command == "quit")
		return (QUIT(cmd, fd));
	if (command == "CAP"  || command == "cap")
		return;
	if (command == "WHO"  || command == "who")
		return;
	if (command == "WHOIS" || command == "whois")
		return;

	bool is_known_command =
		(command == "KICK"    || command == "kick"    ||
		 command == "JOIN"    || command == "join"    ||
		 command == "TOPIC"   || command == "topic"   ||
		 command == "MODE"    || command == "mode"    ||
		 command == "PART"    || command == "part"    ||
		 command == "PRIVMSG" || command == "privmsg" ||
		 command == "INVITE"  || command == "invite");

	if (!is_known_command)
	{
		_sendResponse(ERR_CMDNOTFOUND(std::string("*"), command), fd);
		return;
	}
	if (!NotRegistered(fd))
	{
		_sendResponse(ERR_NOTREGISTERED(std::string("*")), fd);
		return;
	}

	if (command == "KICK"    || command == "kick")
		return (KICK(cmd, fd));
	if (command == "JOIN"    || command == "join")
		return (JOIN(cmd, fd));
	if (command == "TOPIC"   || command == "topic")
		return (TOPIC(cmd, fd));
	if (command == "MODE"    || command == "mode")
	{
		if (token.size() > 1 && !token[1].empty() && token[1][0] == '#')
			return (Mode_cmd(cmd, fd));
		return;
	}
	if (command == "PART"    || command == "part")
		return (PART(cmd, fd));
	if (command == "PRIVMSG" || command == "privmsg")
		return (PRIVMSG(cmd, fd));
	if (command == "INVITE"  || command == "invite")
		return (INVITE(cmd, fd));
}
