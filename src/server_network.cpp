/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_network.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skassimi <skassimi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 01:44:26 by skassimi          #+#    #+#             */
/*   Updated: 2026/04/21 16:44:53 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"


void Server::Init(int port, std::string password)
{
	this->password = password;
	this->port = port;
	this->Set_server_socket();

	std::cout << GREEN << "Server <" << server_fd << "> Connected" << NO_COLOR << std::endl;
	std::cout << CYAN  << "Waiting for clients..." << NO_COLOR << std::endl;

	while (Server::SignalReceived == false)
	{
		if ((poll(&fds[0], fds.size(), -1) == -1) && Server::SignalReceived == false)
			throw(std::runtime_error("poll() failed"));

		for (size_t i = 0; i < fds.size(); i++)
		{
			int		current_fd = fds[i].fd;
			short	revents = fds[i].revents;

			if (revents & POLLIN)
			{
				if (current_fd == server_fd)
					this->AcceptClient();
				else
					this->ReceiveData(current_fd);
			}
			if (current_fd != server_fd && GetClient(current_fd) == NULL)
			{
 				if (i != 0)
					--i;
				continue;
			}

			if ((revents & POLLOUT) && current_fd != server_fd)
				this->FlushSendBuffer(current_fd);
		}
	}
	Close_fds();
}


void Server::Set_server_socket()
{
	int en = 1;
	address.sin_family      = AF_INET;
	address.sin_addr.s_addr = INADDR_ANY;
	address.sin_port        = htons(port);

	server_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (server_fd == -1)
		throw(std::runtime_error("failed to create socket"));
	if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &en, sizeof(en)) == -1)
		throw(std::runtime_error("failed to set options SO_REUSEADDR on socket"));
	if (fcntl(server_fd, F_SETFL, O_NONBLOCK) == -1)
		throw(std::runtime_error("failed to set options O_NONBLOCK on socket"));
	if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) == -1)
		throw(std::runtime_error("failed to bind socket"));
	if (listen(server_fd, SOMAXCONN) == -1)
		throw(std::runtime_error("failed to listen()"));

	new_client.fd      = server_fd;
	new_client.events  = POLLIN;
	new_client.revents = 0;
	fds.push_back(new_client);
}


void Server::AcceptClient()
{
	Client cli;
	memset(&client_address, 0, sizeof(client_address));
	socklen_t client_len = sizeof(client_address);

	int client_fd = accept(server_fd, (sockaddr *)&(client_address), &client_len);
	if (client_fd == -1)
	{
		std::cerr << RED << "Failed to accept client connection" << NO_COLOR << std::endl;
		return;
	}
	if (fcntl(client_fd, F_SETFL, O_NONBLOCK) == -1)
	{
		std::cerr << RED << "fcntl() failed" << NO_COLOR << std::endl;
		close(client_fd);
		return;
	}

	new_client.fd      = client_fd;
	new_client.events  = POLLIN;
	new_client.revents = 0;

	cli.SetFd(client_fd);
	cli.SetIp(inet_ntoa(client_address.sin_addr));
	Clients.push_back(cli);
	fds.push_back(new_client);

	std::cout << GREEN << "Client <" << NO_COLOR << client_fd
		<< GREEN << "> Connected" << NO_COLOR << std::endl;
}

void Server::ReceiveData(int fd)
{
	char buffer[1024];
	memset(buffer, 0, sizeof(buffer));

	Client  *client = GetClient(fd);
	if (!client)
		return;

	ssize_t  bytes  = recv(fd, buffer, sizeof(buffer) - 1, 0);

	if (bytes == 0 || bytes < 0)
	{
		std::string quitMsg = ":" + client->GetNickname() + "!"
			+ client->GetUsername()
			+ "@localhost QUIT :connection lost\r\n";
		DisconnectClient(fd, quitMsg);
		return;
	}
	client->AppendBuffer(std::string(buffer, bytes));
	ProcessClientBuffer(client, fd);
}

void Server::ProcessClientBuffer(Client *client, int fd)
{
	size_t pos;

	while ((pos = client->GetBuffer().find("\r\n")) != std::string::npos)
	{
		std::string cmd = client->GetBuffer().substr(0, pos);
		this->Parse_cmd(cmd, fd);
		if (GetClient(fd) == NULL)
			return;
		client->ReplaceBuffer(client->GetBuffer().substr(pos + 2));
	}
}
