/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_core.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skassimi <skassimi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 01:42:37 by skassimi          #+#    #+#             */
/*   Updated: 2026/04/21 15:38:00 by skassimi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

bool Server::SignalReceived = false;

Server::Server()
{
	this->server_fd = -1;
}

Server::~Server()
{}

Server::Server(const Server &other)
{
	*this = other;
}

Server &Server::operator=(const Server &other)
{
	if (this != &other)
	{
		this->port     = other.port;
		this->server_fd = other.server_fd;
		this->password = other.password;
		this->Clients  = other.Clients;
		this->Channels = other.Channels;
		this->fds      = other.fds;
	}
	return *this;
}

//Getters
int Server::GetPort()
{
	return this->port;
}

int Server::GetFd()
{
	return this->server_fd;
}

std::string Server::GetPassword()
{
	return this->password;
}

Client *Server::GetClient(int fd)
{
	for (size_t i = 0; i < this->Clients.size(); i++)
	{
		if (this->Clients[i].GetFd() == fd)
			return &this->Clients[i];
	}
	return NULL;
}

Client *Server::GetClientNickname(std::string nickname)
{
	for (size_t i = 0; i < this->Clients.size(); i++)
	{
		if (this->Clients[i].GetNickname() == nickname)
			return &this->Clients[i];
	}
	return NULL;
}

Channel *Server::GetChannel(std::string channel_name)
{
	for (size_t i = 0; i < this->Channels.size(); i++)
	{
		if (this->Channels[i].GetName() == channel_name)
			return &this->Channels[i];
	}
	return NULL;
}

//setters
void Server::SetFd(int server_fd)
{
	this->server_fd = server_fd;
}

void Server::SetPort(int port)
{
	this->port = port;
}

void Server::SetPassword(std::string password)
{
	this->password = password;
}

//Add

void Server::AddClient(Client client)
{
	this->Clients.push_back(client);
}

void Server::AddChannel(const Channel channel)
{
	this->Channels.push_back(channel);
}

void Server::AddFds(pollfd fd)
{
	this->fds.push_back(fd);
}

//Remove

void Server::RemoveClient(int fd)
{
	for (size_t i = 0; i < this->Clients.size(); i++)
	{
		if (this->Clients[i].GetFd() == fd)
		{
			this->Clients.erase(this->Clients.begin() + i);
			return;
		}
	}
}

void Server::RemoveChannel(std::string channel_name)
{
	for (size_t i = 0; i < this->Channels.size(); i++)
	{
		if (this->Channels[i].GetName() == channel_name)
		{
			this->Channels.erase(this->Channels.begin() + i);
			return;
		}
	}
}

void Server::RemoveFds(int fd)
{
	for (size_t i = 0; i < this->fds.size(); i++)
	{
		if (this->fds[i].fd == fd)
		{
			this->fds.erase(this->fds.begin() + i);
			return;
		}
	}
}

//Send helpers

void Server::SendError(int code, std::string clientname, int fd, std::string message)
{
	std::stringstream response;
	response << ":localhost " << code << " " << clientname << message;
	_sendResponse(response.str(), fd);
}

void Server:: SendError(int code, std::string clientname, std::string channelname, int fd, std::string message)
{
	std::stringstream response;
	response << ":localhost " << code << " " << clientname << " #" << channelname << message;
	_sendResponse(response.str(), fd);
}

void	Server::SendToChannel(Channel *channel, const std::string &message)
{
	if (!channel)
		return;

	std::vector<Client> &clients = channel->GetClientsList();
	std::vector<Client> &admins = channel->GetAdminsList();

	for (size_t i = 0; i < clients.size(); i++)
		_sendResponse(message, clients[i].GetFd());
	for (size_t i = 0; i < admins.size(); i++)
		_sendResponse(message, admins[i].GetFd());
}

void	Server::SendToChannelExcept(Channel *channel, const std::string &message, int fd)
{
	if (!channel)
		return;

	std::vector<Client> &clients = channel->GetClientsList();
	std::vector<Client> &admins = channel->GetAdminsList();
	
	for (size_t i = 0; i < clients.size(); i++)
	{
		if (clients[i].GetFd() != fd)
			_sendResponse(message, clients[i].GetFd());
	}
	for (size_t i = 0; i < admins.size(); i++)
	{
		if (admins[i].GetFd() != fd)
			_sendResponse(message, admins[i].GetFd());
	}
}

void	Server::EnablePollOut(int fd)
{
	for (size_t i = 0; i < this->fds.size(); i++)
	{
		if (this->fds[i].fd == fd)
		{
			this->fds[i].events |= POLLOUT;
			return;
		}
	}
}

void	Server::DisablePollOut(int fd)
{
	for (size_t i = 0; i < this->fds.size(); i++)
	{
		if (this->fds[i].fd == fd)
		{
			this->fds[i].events &= ~POLLOUT;
			return;
		}
	}
}

void	Server::QueueResponse(const std::string &response, int fd)
{
	Client *client = GetClient(fd);
	if (!client)
		return;
	client->AppendOutBuffer(response);
	EnablePollOut(fd);
}

void	Server::FlushSendBuffer(int fd)
{
	Client *client = GetClient(fd);
	if (!client)
		return;

	if (!client->HasPendingOutput())
	{
		DisablePollOut(fd);
		return;
	}

	ssize_t sent = send(fd, client->GetOutBuffer().c_str(),
			client->GetOutBuffer().size(), 0);

	if (sent > 0)
	{
		client->ConsumeOutBuffer(sent);
		if (!client->HasPendingOutput())
			DisablePollOut(fd);
	}
	else if (sent == -1)
	{
		std::cerr << "send() failed" << std::endl;
		DisconnectClient(fd, "");
	}
}

void Server::_sendResponse(std::string response, int fd)
{
	QueueResponse(response, fd);
}

//signal
void Server::SignalHandler(int signal)
{
	(void)signal;
	std::cout << std::endl << BLUE << "Signal received" << NO_COLOR << std::endl;
	Server::SignalReceived = true;
}

void Server::Close_fds()
{
	for (size_t i = 0; i < Clients.size(); i++)
	{
		std::cout << RED << "Client <" << Clients[i].GetFd() << "> Disconnected" << NO_COLOR << std::endl;
		close(Clients[i].GetFd());
	}
	if (server_fd != -1)
	{
		std::cout << RED << "Server <" << server_fd << "> Disconnected" << NO_COLOR << std::endl;
		close(server_fd);
	}
}

void	Server::DisconnectClient(int fd, const std::string &quitMessage)
{
	Client	*client = GetClient(fd);

	if (!client)
		return;

	for (size_t i = 0; i < this->Channels.size(); )
	{
		bool	was_in_channel = false;

		if (Channels[i].GetClient(fd) != NULL)
		{
			if (!quitMessage.empty())
				SendToChannelExcept(&Channels[i], quitMessage, fd);
			Channels[i].RemoveClient(fd);
			was_in_channel = true;
		}
		else if (Channels[i].GetAdmin(fd) != NULL)
		{
			if (!quitMessage.empty())
				SendToChannelExcept(&Channels[i], quitMessage, fd);
			Channels[i].RemoveAdmin(fd);
			was_in_channel = true;
		}

		if (was_in_channel && Channels[i].GetClientsNbr() == 0)
		{
			Channels.erase(Channels.begin() + i);
			continue;
		}
		i++;
	}

	std::cout << RED << "Client <" << NO_COLOR << fd << RED << "> Disconnected" << NO_COLOR << std::endl;

	RemoveClient(fd);
	RemoveFds(fd);
	close(fd);
}

void	Server::BroadcastNickChange(const std::string &oldnick, const std::string &newnick)
{
	Client	*client = GetClientNickname(newnick);
	if (!client)
		return;

	std::string msg = ":" + oldnick + "!" + client->GetUsername()
		+ "@localhost NICK :" + newnick + "\r\n";
	std::vector<int> sent_fds;

	for (size_t i = 0; i < this->Channels.size(); i++)
	{
		if (!this->Channels[i].ClientInChannel(newnick))
			continue;

		std::vector<Client> &clients = this->Channels[i].GetClientsList();
		std::vector<Client> &admins = this->Channels[i].GetAdminsList();

		for (size_t j = 0; j < clients.size(); j++)
		{
			int		fd = clients[j].GetFd();
			bool	already_sent = false;

			for (size_t k = 0; k < sent_fds.size(); k++)
			{
				if (sent_fds[k] == fd)
				{
					already_sent = true;
					break;
				}
			}
			if (!already_sent)
			{
				_sendResponse(msg, fd);
				sent_fds.push_back(fd);
			}
		}
		for (size_t j = 0; j < admins.size(); j++)
		{
			int		fd = admins[j].GetFd();
			bool	already_sent = false;

			for (size_t k = 0; k < sent_fds.size(); k++)
			{
				if (sent_fds[k] == fd)
				{
					already_sent = true;
					break;
				}
			}
			if (!already_sent)
			{
				_sendResponse(msg, fd);
				sent_fds.push_back(fd);
			}
		}
	}
}
				
		
