/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   channel_clients.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/09 17:06:13 by xlebecq           #+#    #+#             */
/*   Updated: 2026/04/12 17:31:35 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

Client	*Channel::FindClientByNickname(const std::string &nickname)
{
	for (size_t	i = 0; i < this->clients.size(); i++)
	{
		if (this->clients[i].GetNickname() == nickname)
			return (&this->clients[i]);
	}
	for (size_t i = 0; i < this->admins.size(); i++)
	{
		if (this->admins[i].GetNickname() == nickname)
			return (&this->admins[i]);
	}
	return (NULL);
}

Client	*Channel::FindClientByFd(std::vector<Client> &list, int fd)
{
	for (size_t i = 0; i < list.size(); i++)
	{
		if (list[i].GetFd() == fd)
			return (&list[i]);
	}
	return (NULL);
}

bool	Channel::RemoveClientByFd(std::vector<Client> &list, int fd)
{
	for (size_t i = 0; i < list.size(); i++)
	{
			if (list[i].GetFd() == fd)
			{
				list.erase(list.begin() + i);
				return (true);
			}
	}
	return (false);
}

bool	Channel::MoveClientByNickname(std::vector<Client> &from,
			std::vector<Client> &to, const std::string &nickname)
{
		for (size_t i = 0; i < from.size(); i++)
		{
			if (from[i].GetNickname() == nickname)
			{
				to.push_back(from[i]);
				from.erase(from.begin() + i);
				return (true);
			}
		}
		return (false);
}

bool	Channel::ClientInChannel(const std::string &nickname)
{
	return (this->FindClientByNickname(nickname) != NULL);
}


Client	*Channel::GetClient(int fd)
{
	return (this->FindClientByFd(this->clients, fd));
}

Client	*Channel::GetClientInChannel(const std::string &nickname)
{
	return (this->FindClientByNickname(nickname));
}

Client	*Channel::GetAdmin(int fd)
{
	return (this->FindClientByFd(this->admins, fd));
}

void	Channel::AddClient(const Client &newClient)
{
	this->clients.push_back(newClient);
}

void	Channel::AddAdmin(const Client &newAdmin)
{
	this->admins.push_back(newAdmin);
}

void	Channel::RemoveClient(int fd)
{
	this->RemoveClientByFd(this->clients, fd);
}

void	Channel::RemoveAdmin(int fd)
{
	this->RemoveClientByFd(this->admins, fd);
}

bool	Channel::Change_ClientToAdmin(std::string &nickname)
{
	return (this->MoveClientByNickname(this->clients, this->admins, nickname));
}

bool	Channel::Change_AdminToClient(std::string &nickname)
{
	return (this->MoveClientByNickname(this->admins, this->clients, nickname));
}
