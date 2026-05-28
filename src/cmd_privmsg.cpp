/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_privmsg.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skassimi <skassimi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 00:56:32 by skassimi          #+#    #+#             */
/*   Updated: 2026/04/21 16:36:47 by skassimi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

//chercher le messsage dans la commande 
void FindPM(std::string cmd, std::string target, std::string &result)
{
	size_t i = 0;
	for (; i < cmd.size(); i++) {
		if (cmd[i] != ' ') {
			std::string word;
			for (; i < cmd.size() && cmd[i] != ' '; i++)
				word += cmd[i];
			if (word == target) break;
		}
	}
	//des au'on trouve la position de destinataire  dans la chaine on extrait tout ce qui suit
	if (i < cmd.size())
		result = cmd.substr(i);

	size_t j = 0;
	for (; j < result.size() && result[j] == ' '; j++);
	result = result.substr(j);
}

std::string SplitCmdPM(std::string &cmd, std::vector<std::string> &tokens)
{
	std::stringstream ss(cmd);
	std::string word, message;
	int count = 2;

	while (ss >> word && count--)
		tokens.push_back(word);

	if (tokens.size() != 2)
		return std::string("");

	FindPM(cmd, tokens[1], message);
	return message;
}

std::string SplitCmdPrivmsg(std::string cmd, std::vector<std::string> &targets)
{
	std::string message = SplitCmdPM(cmd, targets);
	if (targets.size() != 2) {
		targets.clear();
		return std::string("");
	}

	targets.erase(targets.begin());

	std::string rawTargets = targets[0];
	std::string current;
	targets.clear();

	for (size_t i = 0; i < rawTargets.size(); i++) {
		if (rawTargets[i] == ',') {
			targets.push_back(current);
			current.clear();
		} else
			current += rawTargets[i];
	}
	targets.push_back(current);

	for (size_t i = 0; i < targets.size(); i++) {
		if (targets[i].empty())
			targets.erase(targets.begin() + i--);
	}

	if (!message.empty() && message[0] == ':')
		message.erase(message.begin());
	else{
		for (size_t i = 0; i < message.size(); i++) {
			if (message[i] == ' ') {
				message = message.substr(0, i);
				break;
			}
		}
	}
	return message;
}

void Server::CheckForChannels_Clients(std::vector<std::string> &targets, int fd)
{
	Client *sender = GetClient(fd);

	for (size_t i = 0; i < targets.size(); i++) {
		if (targets[i][0] == '#') {
			targets[i].erase(targets[i].begin());

			if (!GetChannel(targets[i])) {
				SendError(403, sender->GetNickname(), targets[i], fd, " :No such channel\r\n");
				targets.erase(targets.begin() + i--);
			} else if (!GetChannel(targets[i])->GetClientInChannel(sender->GetNickname())) {
				SendError(404, sender->GetNickname(), targets[i], sender->GetFd(), " :Cannot send to channel\r\n");
				targets.erase(targets.begin() + i--);
			} else
				targets[i] = "#" + targets[i];
		} else {
			if (!GetClientNickname(targets[i])) {
				_sendResponse(":localhost 401 " + sender->GetNickname() + " " + targets[i] + " :No such nick/channel\r\n", fd);
				targets.erase(targets.begin() + i--);
			}
		}
	}
}

void Server::PRIVMSG(std::string cmd, int fd)
{
	Client *sender = GetClient(fd);
	std::vector<std::string> spt = Split_cmd(cmd);

	if (spt.size() < 2 || (!spt[1].empty() && spt[1][0] == ':'))
	{
		_sendResponse(":localhost 411 " + sender->GetNickname() + " :No recipient given (PRIVMSG)\r\n", fd);
		return;
	}

	std::vector<std::string> targets;
	std::string message = SplitCmdPrivmsg(cmd, targets);

	if (message.empty()) {
		_sendResponse(":localhost 412 " + sender->GetNickname() + " :No text to send\r\n", fd);
		return;
	}

	if (targets.empty())
	{
		_sendResponse(":localhost 411 " + sender->GetNickname() + " :No recipient given (PRIVMSG)\r\n", fd);
		return;
	}

	if (targets.size() > 10) {
		SendError(407, sender->GetNickname(), sender->GetFd(), " :Too many recipients\r\n");
		return;
	}

	CheckForChannels_Clients(targets, fd);

	for (size_t i = 0; i < targets.size(); i++) {
		if (targets[i][0] == '#') {
			targets[i].erase(targets[i].begin()); // strip '#'
			std::string resp = ":" + sender->GetNickname() + "!" + sender->GetUsername()
				+ "@localhost PRIVMSG #" + targets[i] + " :" + message + "\r\n";
			SendToChannelExcept(GetChannel(targets[i]), resp, fd);
		} 
		else 
		{
			Client *target_client = GetClientNickname(targets[i]);

			if (target_client == NULL)
				continue;

			std::string resp = ":" + sender->GetNickname() + "!" + sender->GetUsername()
				+ "@localhost PRIVMSG " + targets[i] + " :" + message + "\r\n";
			_sendResponse(resp, target_client->GetFd());
		}
	}
}
