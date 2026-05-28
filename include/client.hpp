/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skassimi <skassimi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 16:52:25 by agleizes          #+#    #+#             */
/*   Updated: 2026/04/21 16:05:05 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
# define CLIENT_HPP

# include "irc.hpp"

class Client
{
	private:
		int							fd;
		bool						registered;
		std::string					nickname;
		bool						logedin;
		std::string 				username;
		std::string 				buffer;
		std::string 				ip;
		std::vector<std::string>	channels;
		std::string					outBuffer;

	public:
		Client();
		Client(std::string nickname, std::string username, int fd);
		Client(const Client &other);

		~Client();

		Client 		&operator=(const Client &other);

		// Getters
		int			GetFd() const;
		bool		GetRegistered() const;
		bool		GetInvited(const std::string &channelName) const;
		std::string	GetNickname() const;
		bool		GetLogedin() const;
		std::string	GetUsername() const;
		std::string	GetIp() const;
		std::string	GetBuffer() const;
		std::string	GetHostName() const;

		// Setters
		void		SetFd(int fd);
		void		SetNickname(const std::string &nickname);
		void		SetLogedin(bool value);
		void		SetUsername(const std::string &username);
		void		SetRegistered(bool registered);
		void		SetIp(const std::string &ipadd);

		// Other methods
		void		ClearBuffer();
		void		AddChannelInvitation(const std::string &channelName);
		void		RmvChannelInvitation(const std::string &channelName);
		void		AppendBuffer(const std::string &received);
		void		ReplaceBuffer(const std::string &newBuffer);
		std::string	&GetOutBuffer();
		bool		HasPendingOutput() const;
		void		AppendOutBuffer(const std::string &data);
		void		ConsumeOutBuffer(size_t n);
};

#endif
