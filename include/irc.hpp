/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   irc.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 16:58:08 by agleizes          #+#    #+#             */
/*   Updated: 2026/04/21 15:40:26 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef IRC_HPP
# define IRC_HPP

// #include for server
# include <iostream>		// For std::cout, std::cerr
# include <vector>			// For std::vector
# include <sstream>
# include <sys/socket.h>	// For socket functions
# include <sys/types.h>		// For socket functions too
# include <netinet/in.h>	// For sockaddr_in
# include <fcntl.h>			// For fcntl function
# include <unistd.h>		// For close function
# include <arpa/inet.h>		// For inet_ntoa function
# include <netdb.h>
# include <poll.h>			// For poll function
# include <csignal>			// For signal functions
# include <cstring>			// For memset function
# include <cstdlib>			// For atoi function
# include <fstream>
# include <ctime>

# include "colors.hpp"
# include "client.hpp"
# include "server.hpp"
# include "channel.hpp"
# include "define.hpp"

#endif
