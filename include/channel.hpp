/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   channel.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 12:42:59 by agleizes          #+#    #+#             */
/*   Updated: 2026/04/15 18:07:04 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHANNEL_HPP
# define CHANNEL_HPP

# include "irc.hpp"

class Client;
class Channel
{
	private:
		int									you_can_invite;
		int									topic;
		int									key;
		int									limit;
		bool								topic_restricted;

		std::string 						name;
		std::string							time_creation;
		std::string 						password;
		std::string 						created_at;
		std::string 						topic_content;

		std::vector<Client>					clients;
		std::vector<Client>					admins;
		std::vector<std::pair<char, bool> >	modes;
		std::string							topic_setter;

		Client	*FindClientByFd(std::vector<Client> &list, int fd);
		bool	RemoveClientByFd(std::vector<Client> &list, int fd);
		bool	MoveClientByNickname(std::vector<Client> &from,
					std::vector<Client> &to, const std::string &nickname);

	public:
		Channel();
		Channel(Channel const &other);

		~Channel();

		Channel &operator=(Channel const &other);


		// Setters
		void		SetInviteOnly(int value);
		void		SetTopic(int topic);
		void		SetKey(int key);
		void		SetLimit(int limit);
		void		SetTopicContent(const std::string &topic_content);
		void		SetPassword(const std::string &password);
		void		SetName(const std::string &name);
		void		SetTime(const std::string &time);
		void		SetTopicRestricted(bool value);
		void		SetModesAtindex(size_t index, bool mode_value);
		void		SetCreatedAt(const std::string &created_at);
		void		SetCreationTime();
		void		SetTopicSetter(const std::string &topic_setter);

		// Getters
		int			GetInviteOnly() const;
		int			GetTopic() const;
		int			GetKey() const;
		int			GetLimit() const;
		int			GetClientsNbr() const;
		bool		GetTopicRestricted() const;
		bool		GetModeValueAtIndex(size_t index) const;
		bool		ClientInChannel(const std::string &nickname);
		std::string	GetTopicContent() const;
		std::string	GetPassword() const;
		std::string	GetName() const;
		std::string	GetTime() const;
		std::string	GetCreatedAt() const;
		std::string	GetModes() const;
		std::string	ClientList() const;
		Client		*GetClient(int fd);
		Client		*GetAdmin(int fd);
		Client		*GetClientInChannel(const std::string &nickname);
		std::string	GetModeParams() const;
		std::string	GetTopicSetter() const;
		std::vector<Client> &GetClientsList();
		std::vector<Client> &GetAdminsList();

		// Other methods
		Client		*FindClientByNickname(const std::string &nickname);
		void		AddClient(const Client &newClient);
		void		AddAdmin(const Client &newAdmin);
		void		RemoveClient(int fd);
		void		RemoveAdmin(int fd);
		bool		Change_ClientToAdmin(std::string &nickname);
		bool		Change_AdminToClient(std::string &nickname);

};

#endif
