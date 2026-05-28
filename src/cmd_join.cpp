/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_join.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skassimi <skassimi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 17:59:48 by skassimi          #+#    #+#             */
/*   Updated: 2026/04/21 16:32:00 by skassimi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

int Server::SplitJoinCmd(std::vector<std::pair<std::string,
		std::string> > &token, std::string cmd, int fd)
{
	std::vector<std::string> parts;
	std::string Channels_list, key_list, buffer;
	std::istringstream iss(cmd);
	while(iss >> cmd)
		parts.push_back(cmd);
	if (parts.size() < 2)
	{
		token.clear();
		return 0;
	}
	parts.erase(parts.begin());
	Channels_list = parts[0]; parts.erase(parts.begin());
	if (!parts.empty())
	{
		key_list = parts[0];
		parts.clear();
	}
	for (size_t i = 0; i < Channels_list.size(); i++)
	{
		if (Channels_list[i] == ',')
		{
			token.push_back(std::make_pair(buffer, ""));
			buffer.clear();
		}
		else
			buffer += Channels_list[i];
	}
	token.push_back(std::make_pair(buffer, ""));
	if (!key_list.empty())
	{
		size_t j = 0;
		buffer.clear();
		for (size_t i = 0; i < key_list.size(); i++)
		{
			if (key_list[i] == ',')
			{
				token[j].second = buffer;
				j++;
				buffer.clear();
			}
			else
				buffer += key_list[i];
		}
		token[j].second = buffer;
	}
	for (size_t i = 0; i < token.size(); i++)
	{
		if (token[i].first.empty())
			token.erase(token.begin() + i--);
	}
	for (size_t i = 0; i < token.size(); i++)
	{
		if (*(token[i].first.begin()) != '#')
		{
			SendError(403, GetClient(fd)->GetNickname(), token[i].first,
				GetClient(fd)->GetFd(), " :No such channel\r\n");
			token.erase(token.begin() + i--);
		}
		else
			token[i].first.erase(token[i].first.begin());
	}
	return 1;
}
//chercher combien de salons occupe le client 
int Server::SearchForClient(std::string nickname)
{
	int count = 0;
	for (size_t i = 0; i < this->Channels.size(); i++){
		if (this->Channels[i].GetClientInChannel(nickname))
			count++;
	}
	return count;
}

bool IsInvited(Client *cli, std::string ChName, int flag)
{
	if(cli->GetInvited(ChName)){
		if (flag == 1)
			cli->RmvChannelInvitation(ChName);
		return true;
	}
	return false;
}

void Server::ExistChannel(std::vector<std::pair<std::string,
		std::string> >&token, int i, int j, int fd)
{
	if (this->Channels[j].GetClientInChannel(GetClient(fd)->GetNickname()))// if the client is already registered
		return;
	if (SearchForClient(GetClient(fd)->GetNickname()) >= 10)//ERR_TOOMANYCHANNELS (405) // if the client is already in 10 channels
	{
		SendError(405, GetClient(fd)->GetNickname(), GetClient(fd)->GetFd(),
			" :You have joined too many channels\r\n");
		return;
	}

	if (this->Channels[j].GetLimit() && this->Channels[j].GetClientsNbr()
		>= this->Channels[j].GetLimit())
	{
		SendError(471, GetClient(fd)->GetNickname(), token[i].first,
			GetClient(fd)->GetFd(), " :Cannot join channel (+l)\r\n");
		return;
	}

	if (this->Channels[j].GetInviteOnly())
	{
			if (!IsInvited(GetClient(fd), token[i].first, 0))
			{
				SendError(473, GetClient(fd)->GetNickname(), token[i].first,
					GetClient(fd)->GetFd(), " :Cannot join channel (+i)\r\n");
				return;
			}
	}

	if (!this->Channels[j].GetPassword().empty()
		&& this->Channels[j].GetPassword() != token[i].second)
	{
		SendError(475, GetClient(fd)->GetNickname(), token[i].first,
			GetClient(fd)->GetFd(), " :Cannot join channel (+k) - bad key\r\n");
		return;
	}

	// on ajoute le client et on envoie le message de confirmation
	this->Channels[j].AddClient(*GetClient(fd));
	GetClient(fd)->RmvChannelInvitation(token[i].first);
	if(Channels[j].GetTopicContent().empty())
		_sendResponse(RPL_JOINMSG(GetClient(fd)->GetHostName(), token[i].first)
			+ RPL_NAMREPLY(GetClient(fd)->GetNickname(), Channels[j].GetName(),
			Channels[j].ClientList())
			+ RPL_ENDOFNAMES(GetClient(fd)->GetNickname(),
			Channels[j].GetName()), fd);
	else
		_sendResponse(RPL_JOINMSG(GetClient(fd)->GetHostName(), token[i].first)
			+ RPL_TOPICIS(GetClient(fd)->GetNickname(), Channels[j].GetName(),
			Channels[j].GetTopicContent())
			+ RPL_NAMREPLY(GetClient(fd)->GetNickname(),Channels[j].GetName(),
			Channels[j].ClientList())
			+ RPL_ENDOFNAMES(GetClient(fd)->GetNickname(),
			Channels[j].GetName()), fd);

	SendToChannelExcept(&Channels[j], RPL_JOINMSG(GetClient(fd)->GetHostName(),
		token[i].first), fd);
}
void Server::NotExistChannel(std::vector<std::pair<std::string,
		std::string> >&token, int i, int fd)
{
	if (SearchForClient(GetClient(fd)->GetNickname()) >= 10)
	{
		SendError(405, GetClient(fd)->GetNickname(), GetClient(fd)->GetFd(),
		" :You have joined too many channels\r\n");
		return;
	}
	Channel newChannel;
	newChannel.SetName(token[i].first);
	newChannel.AddAdmin(*GetClient(fd));
	newChannel.SetCreationTime();
	this->Channels.push_back(newChannel);
	_sendResponse(RPL_JOINMSG(GetClient(fd)->GetHostName(),newChannel.GetName()) + RPL_NAMREPLY(GetClient(fd)->GetNickname(), newChannel.GetName(), newChannel.ClientList()) + \
		RPL_ENDOFNAMES(GetClient(fd)->GetNickname(), newChannel.GetName()), fd);
}

void Server::JOIN(std::string cmd, int fd)
{
	std::vector<std::pair<std::string, std::string> > token;
	if (!SplitJoinCmd(token, cmd, fd))
	{
		SendError(461, GetClient(fd)->GetNickname(), GetClient(fd)->GetFd(), " :Not enough parameters\r\n");
		return;
	}
	if (token.size() > 10)
	{
		SendError(407, GetClient(fd)->GetNickname(), GetClient(fd)->GetFd(), " :Too many channels\r\n");
		return;
	}
	for (size_t i = 0; i < token.size(); i++)
	{
		bool flag = false;
		for (size_t j = 0; j < this->Channels.size(); j++)
		{
			if (this->Channels[j].GetName() == token[i].first)
			{
				ExistChannel(token, i, j, fd);
				flag = true;
				break;
			}
		}
		if (!flag)
			NotExistChannel(token, i, fd);
	}
}
