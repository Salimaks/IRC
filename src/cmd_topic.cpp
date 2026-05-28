/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_topic.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 16:47:10 by agleizes          #+#    #+#             */
/*   Updated: 2026/04/19 14:20:01 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

std::string Server::tTopic()
{
	std::time_t current = std::time(NULL);
	std::stringstream res;

	res << current;
	return res.str();
}

std::string Server::GetTopic(std::string &cmd)
{
	size_t pos = cmd.find(":");
	if (pos == std::string::npos)
		return "";
	return cmd.substr(pos);
}

int Server::GetPos(std::string &cmd)
{
	for (int i = 1; i < (int)cmd.size(); i++)
	{
		if (cmd[i] == ':' && (cmd[i - 1] == 32))
			return i;
	}
	return -1;
}
void Server::TOPIC(std::string &cmd, int &fd)
{
	std::vector<std::string> spt_cmd = Split_cmd(cmd);
	Client *client = GetClient(fd);

	if (spt_cmd.size() < 2)
	{
		_sendResponse(":localhost 461 " + client->GetNickname() + " TOPIC :Not enough parameters\r\n", fd);
		return;
	}

	if (spt_cmd[1].empty() || spt_cmd[1][0] != '#')
	{
		_sendResponse(":localhost 403 " + client->GetNickname() + " " + spt_cmd[1] + " :No such channel\r\n", fd);
		return;
	}

	std::string nmch = spt_cmd[1].substr(1);
	Channel *channel = GetChannel(nmch);

	if (channel == NULL)
	{
		_sendResponse(":localhost 403 " + client->GetNickname() + " #" + nmch + " :No such channel\r\n", fd);
		return;
	}

	if (channel->GetClient(fd) == NULL && channel->GetAdmin(fd) == NULL)
	{
		_sendResponse(":localhost 442 " + client->GetNickname() + " #" + nmch + " :You're not on that channel\r\n", fd);
		return;
	}

	if (spt_cmd.size() == 2)
	{
		if (channel->GetTopicContent().empty())
		{
			_sendResponse(":localhost 331 " + client->GetNickname() + " #" + nmch + " :No topic is set\r\n", fd);
			return;
		}

		_sendResponse(":localhost 332 " + client->GetNickname() + " #" + nmch + " :" + channel->GetTopicContent() + "\r\n", fd);
		_sendResponse(":localhost 333 " + client->GetNickname() + " #" + nmch + " " + channel->GetTopicSetter() + " " + channel->GetTime() + "\r\n", fd);
		return;
	}

	std::vector<std::string> tmp;
	int pos = GetPos(cmd);
	if (pos == -1 || spt_cmd[2][0] != ':')
	{
		tmp.push_back(spt_cmd[0]);
		tmp.push_back(spt_cmd[1]);
		tmp.push_back(spt_cmd[2]);
	}
	else
	{
		tmp.push_back(spt_cmd[0]);
		tmp.push_back(spt_cmd[1]);
		tmp.push_back(cmd.substr(pos));
	}

	if (channel->GetTopicRestricted() && channel->GetAdmin(fd) == NULL)
	{
		SendError(482, client->GetNickname(), nmch, fd, " :You're not channel operator\r\n");
		return;
	}

	if (tmp[2] == ":")
	{
		channel->SetTopicContent("");
		channel->SetTopicSetter(client->GetNickname());
		channel->SetTime(tTopic());

		std::string rpl = ":" + client->GetNickname() + "!"
			+ client->GetUsername() + "@localhost TOPIC #" + nmch + " :\r\n";

		SendToChannel(channel, rpl);
		return;
	}

	std::string topic = tmp[2];
	if (!topic.empty() && topic[0] == ':')
		topic.erase(0, 1);

	channel->SetTime(tTopic());
	channel->SetTopicContent(topic);
	channel->SetTopicSetter(client->GetNickname());

	std::string rpl = ":" + client->GetNickname() + "!"
		+ client->GetUsername() + "@localhost TOPIC #"
		+ nmch + " :" + channel->GetTopicContent() + "\r\n";

	SendToChannel(channel, rpl);
}
