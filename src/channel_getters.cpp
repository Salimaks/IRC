/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   channel_getters.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/09 16:57:26 by xlebecq           #+#    #+#             */
/*   Updated: 2026/04/15 17:50:23 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

int	Channel::GetTopic() const
{
	return (this->topic);
}

int	Channel::GetInviteOnly() const
{
	return (this->you_can_invite);
}

int	Channel::GetKey() const
{
	return (this->key);
}

int	Channel::GetLimit() const
{
	return (this->limit);
}

int	Channel::GetClientsNbr() const
{
	return (this->clients.size() + this->admins.size());
}

bool	Channel::GetTopicRestricted() const
{
	return (this->topic_restricted);
}

bool	Channel::GetModeValueAtIndex(size_t index) const
{
	if (index < this->modes.size())
		return (this->modes[index].second);
	return (false);
}

std::string	Channel::GetTopicSetter() const
{
	return (this->topic_setter);
}

std::string	Channel::GetTopicContent() const
{
	return (this->topic_content);
}

std::string Channel::GetPassword() const
{
	return (this->password);
}

std::string Channel::GetName() const
{
	return (this->name);
}

std::string Channel::GetTime() const
{
	return (this->time_creation);
}

std::string Channel::GetCreatedAt() const
{
	return (this->created_at);
}

std::string	Channel::GetModes() const
{
	std::string mode;

	for (size_t i = 0; i < this->modes.size(); i++)
	{
		if (this->modes[i].first != 'o' && this->modes[i].second)
			mode.push_back(this->modes[i].first);
	}
	if (!mode.empty())
		mode.insert(mode.begin(), '+');
	return (mode);
}

std::string	Channel::GetModeParams() const
{
	std::string params;
	std::ostringstream oss;
	bool has_k = false;
	bool has_l = false;

	for (size_t i = 0; i < this->modes.size(); i++)
	{
		if (this->modes[i].first == 'k' && this->modes[i].second)
			has_k = true;
		if (this->modes[i].first == 'l' && this->modes[i].second)
			has_l = true;
	}

	if (has_k)
		params += " " + this->GetPassword();

	if (has_l)
	{
		oss << this->GetLimit();
		params += " " + oss.str();
	}

	return (params);
}

std::string	Channel::ClientList() const
{
	std::string	list;

	for (size_t i = 0; i < this->admins.size(); i++)
	{
		if (!list.empty())
			list += " ";
		list += "@";
		list += this->admins[i].GetNickname();
	}
	for (size_t i = 0; i < this->clients.size(); i++)
	{
		if (!list.empty())
			list += " ";
		list += this->clients[i].GetNickname();
	}
	return (list);
}

std::vector<Client>	&Channel::GetClientsList()
{
	return (this->clients);
}

std::vector<Client>	&Channel::GetAdminsList()
{
	return (this->admins);
}
