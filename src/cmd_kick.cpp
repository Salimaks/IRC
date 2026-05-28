/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_kick.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skassimi <skassimi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/12 16:26:53 by agleizes          #+#    #+#             */
/*   Updated: 2026/04/21 12:50:46 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

void FindKick(std::string cmd, std::string to_find, std::string &str)
{
	size_t i = 0;

	while (i < cmd.size())
	{
		if (cmd[i] != ' ')
		{
			std::string word;
			while (i < cmd.size() && cmd[i] != ' ')
			{
				word = word + cmd[i];
				i = i + 1;
			}
			if (word == to_find)
				break;
			else
				word.clear();
		}
		i++;
	}
	if (i < cmd.size())
		str = cmd.substr(i);
	else
		str.clear();

	size_t pos = str.find_first_not_of(' ');
	if (pos != std::string::npos)
		str = str.substr(pos);
	else
		str.clear();
}

std::string SplitCmdK(std::string &cmd, std::vector<std::string> &tmp)
{
	std::stringstream ss(cmd);
	std::string str;
	std::string word;
	int i = 3;
	while (ss >> word && i > 0)
	{
		tmp.push_back(word);
		i = i - 1;
	}
	if (tmp.size() != 3)
		return (std::string(""));
	FindKick(cmd, tmp[2], str);
	return (str);
}

std::string Server::SplitCmdKick(std::string cmd, std::vector<std::string> &tmp, std::string &user, int fd)
{
	std::string reason = SplitCmdK(cmd, tmp);


	if (tmp.size() < 3)
		return (std::string(""));

	tmp.erase(tmp.begin());
	std::string str = tmp[0];
	std::string str2;
	user = tmp[1];
	tmp.clear();

	for (size_t i = 0; i < str.size(); i++)
	{
		if (str[i] == ',')
		{
			tmp.push_back(str2);
			str2.clear();
		}
		else
			str2 = str2 + str[i];
	}
	tmp.push_back(str2);
	for (size_t i = 0; i < tmp.size(); i++)
	{
		if (tmp[i].empty())
			tmp.erase(tmp.begin() + i--);
	}
	while (!reason.empty() && reason[0] == ' ')
	{
		reason.erase(reason.begin());
	}		
	if (!reason.empty() && reason[0] == ':')
	{
		reason.erase(reason.begin());
	}
	while (!reason.empty() && reason[reason.size() - 1] == ' ')
	{
		reason.erase(reason.size() - 1);
	}
	for (size_t i = 0; i < tmp.size(); i++)
	{
			if (*(tmp[i].begin()) == '#')
				tmp[i].erase(tmp[i].begin());
			else
			{
				SendError(403, GetClient(fd)->GetNickname(), tmp[i], GetClient(fd)->GetFd(), " :No such channel\r\n");
				tmp.erase(tmp.begin() + i--);
			}
		}
	return reason;
}

void Server::KICK(std::string cmd, int fd)
{
	std::vector<std::string> tmp;
	std::string user;
	std::string reason = SplitCmdKick(cmd, tmp, user, fd);

	if (user.empty() == true)
	{
		_sendResponse(ERR_NOTENOUGHPARAM(GetClient(fd)->GetNickname(), "KICK"), fd);
		return ;
	}
	for (size_t i = 0; i < tmp.size(); i++)
	{
		if (GetChannel(tmp[i]) != NULL)
		{
			Channel *channel = GetChannel(tmp[i]);
			if (channel->GetClient(fd) == NULL && channel->GetAdmin(fd) == NULL)
			{
				SendError(442, GetClient(fd)->GetNickname(), tmp[i], GetClient(fd)->GetFd(), " :You're not on that channel\r\n");
				continue;
			}
			if (channel->GetAdmin(fd) != NULL)
			{
				if (channel->GetClientInChannel(user) != NULL)
				{
					std::stringstream msg;
					int	target_fd = channel->GetClientInChannel(user)->GetFd();

					msg << ":" << GetClient(fd)->GetNickname() << "!" << GetClient(fd)->GetUsername() << "@localhost KICK #" << tmp[i] << " " << user;
					if (!reason.empty())
						msg << " :" << reason << "\r\n";
					else
						msg << "\r\n";
					SendToChannel(channel, msg.str());
					if (channel->GetAdmin(target_fd) != NULL)
						channel->RemoveAdmin(target_fd);
					else
						channel->RemoveClient(target_fd);
					if (channel->GetClientsNbr() == 0)
						RemoveChannel(tmp[i]);
				}
				else
				{
					_sendResponse(":localhost 441 " + GetClient(fd)->GetNickname() + " " + user + " #" + tmp[i] + " :They aren't on that channel\r\n", fd);
					continue;
				}

			}
			else
			{
				SendError(482, GetClient(fd)->GetNickname(), tmp[i], GetClient(fd)->GetFd(), " :You're not channel operator\r\n");
				continue;
			}
		}
		else
			SendError(403, GetClient(fd)->GetNickname(), tmp[i], GetClient(fd)->GetFd(), " :No such channel\r\n");
	}
}
