/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   define.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/04 19:17:40 by agleizes          #+#    #+#             */
/*   Updated: 2026/03/05 23:23:41 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DEFINE_HPP
# define DEFINE_HPP

# include <string>

# define CRLF "\r\n"
# define SERVER_NAME "localhost"

# define RPL_CONNECTED(nickname) (":" SERVER_NAME " 001 " + nickname + " :Welcome to the IRC server!" + CRLF)

# define RPL_UMODEIS(hostname, channelname, mode, user)  (":" + hostname + " MODE #" + channelname + " " + mode + ((user).empty() ? std::string(CRLF) : " " + (user) + CRLF))

# define RPL_CREATIONTIME(nickname, channelname, creationtime) (":" SERVER_NAME " 329 " + nickname + " #" + channelname + " " + creationtime + CRLF)

# define RPL_CHANNELMODES(nickname, channelname, modes) (":" SERVER_NAME " 324 " + nickname + " #" + channelname + " " + modes + CRLF)

# define RPL_CHANGEMODE(hostname, channelname, mode, arguments) (":" + hostname + " MODE #" + channelname + " " + mode + ((arguments).empty() ? std::string(CRLF) : " " + (arguments) + CRLF))

# define RPL_NICKCHANGE(oldnickname, nickname) (":" + oldnickname + " NICK :" + nickname + CRLF)

# define RPL_JOINMSG(hostname, channelname) (":" + hostname + "@localhost JOIN #" + channelname + CRLF)

# define RPL_NAMREPLY(nickname, channelname, clientslist) (":" SERVER_NAME " 353 " + nickname + " = #" + channelname + " :" + clientslist + CRLF)

# define RPL_ENDOFNAMES(nickname, channelname) (":" SERVER_NAME " 366 " + nickname + " #" + channelname + " :End of /NAMES list" + CRLF)

# define RPL_TOPICIS(nickname, channelname, topic) (":" SERVER_NAME " 332 " + nickname + " #" + channelname + " :" + topic + CRLF)

////////////////! ERRORS !////////////////
# define ERR_NEEDMODEPARAM(nickname, channelname, mode) (":" SERVER_NAME " 696 " + nickname + " #" + channelname + " " + mode + " :You must specify a parameter for this mode" + CRLF)

# define ERR_INVALIDMODEPARAM(nickname, channelname, mode) (":" SERVER_NAME " 696 " + nickname + " #" + channelname + " " + mode + " :Invalid mode parameter" + CRLF)

# define ERR_KEYSET(nickname, channelname) (":" SERVER_NAME " 467 " + nickname + " #" + channelname + " :Channel key already set" + CRLF)

# define ERR_UNKNOWNMODE(nickname, mode) (":" SERVER_NAME " 472 " + nickname + " " + mode + " :is not a recognised channel mode" + CRLF)
	
# define ERR_NOTENOUGHPARAM(nickname, command) (":" SERVER_NAME " 461 " + nickname + " " + command + " :Not enough parameters" + CRLF)

# define ERR_CHANNELNOTFOUND(nickname, channelname) (":" SERVER_NAME " 403 " + nickname + " " + channelname + " :No such channel" + CRLF)

# define ERR_NOTOPERATOR(nickname, channelname) (":" SERVER_NAME " 482 " + nickname + " #" + channelname + " :You're not a channel operator" + CRLF)

# define ERR_NOSUCHNICK(nickname, name) (":" SERVER_NAME " 401 " + nickname + " " + name + " :No such nick/channel" + CRLF)

# define ERR_INCORPASS(nickname) (":" SERVER_NAME " 464 " + nickname + " :Password incorrect!" + CRLF)

# define ERR_ALREADYREGISTERED(nickname) (":" SERVER_NAME " 462 " + nickname + " :You may not reregister!" + CRLF)

# define ERR_NONICKNAME(nickname) (":" SERVER_NAME " 431 " + nickname + " :No nickname given" + CRLF)

# define ERR_NICKINUSE(client, nickname) (":" SERVER_NAME " 433 " + client + " " + nickname + " :Nickname is already in use" + CRLF)

# define ERR_ERRONEUSNICK(nickname) (":" SERVER_NAME " 432 " + nickname + " :Erroneous nickname" + CRLF)

# define ERR_NOTREGISTERED(nickname) (":" SERVER_NAME " 451 " + nickname + " :You have not registered!" + CRLF)
	
# define ERR_CMDNOTFOUND(nickname, command) (":" SERVER_NAME " 421 " + nickname + " " + command + " :Unknown command" + CRLF)

#endif
