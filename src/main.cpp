/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/15 16:08:04 by agleizes          #+#    #+#             */
/*   Updated: 2026/03/05 22:45:26 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"


// [EN] Function to check if the port number is valid (between 1024 and 65535)
// [FR] Fonction pour vérifier si le numéro de port est valide (entre 1024 et 65535)
bool isPortValid(std::string port_str)
{
	return (port_str.find_first_not_of("0123456789") == std::string::npos && std::atoi(port_str.c_str()) >= 1024 && std::atoi(port_str.c_str()) <= 65535);
}

int main(int argc, char *argv[])
{
	Server server;
	if (argc != 3)
	{
		std::cerr << RED << "Usage: " << argv[0] << " <port> <password>" << NO_COLOR << std::endl;
		return 1;
	}
	std::cout << YELLOW << "---- SERVER ----" << NO_COLOR << std::endl;
	try
	{
		signal(SIGINT, Server::SignalHandler);		// Catch signal when user press Ctrl + C in terminal
		signal(SIGQUIT, Server::SignalHandler);		// Catch signal when user press Ctrl + \ in terminal
		signal(SIGPIPE, SIG_IGN);					// Ignore SIGPIPE signal when trying to write to a closed socket
		if (!isPortValid(argv[1]) || argv[2] == NULL || std::strlen(argv[2]) > 20)
		{
			std::cerr << RED << "Error: Invalid port number or password." << NO_COLOR << std::endl;
			return 1;
		}
		server.Init(std::atoi(argv[1]), argv[2]);
	}
	catch (const std::exception &e)
	{
		server.Close_fds();
		std::cerr << RED << "Error: " << e.what() << NO_COLOR << std::endl;
	}
	std::cout << YELLOW << "---- SERVER CLOSED ----" << NO_COLOR << std::endl;
}
