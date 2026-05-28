/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   channel_setters.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/09 16:53:22 by xlebecq           #+#    #+#             */
/*   Updated: 2026/04/09 16:56:22 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

void	Channel::SetInviteOnly(int value)
{
	this->you_can_invite = value;
}

void	Channel::SetTopic(int topic)
{
	this->topic = topic;
}

void	Channel::SetKey(int key)
{
	this->key = key;
}

void	Channel::SetLimit(int limit)
{
	this->limit = limit;
}

void	Channel::SetTopicRestricted(bool value)
{
	this->topic_restricted = value;
}

void	Channel::SetName(const std::string &name)
{
	this->name = name;
}

void	Channel::SetPassword(const std::string &password)
{
	this->password = password;
}

void	Channel::SetCreatedAt(const std::string &created_at)
{
	this->created_at = created_at;
}

void	Channel::SetTopicContent(const std::string &topic_content)
{
	this->topic_content = topic_content;
}

void	Channel::SetModesAtindex(size_t index, bool mode_value)
{
	if (index < this->modes.size())
		this->modes[index].second = mode_value;
}

void	Channel::SetTime(const std::string &time)
{
	this->time_creation = time;
}

void	Channel::SetCreationTime()
{
	std::time_t _time = std::time(NULL);
	std::ostringstream oss;
	oss << _time;
	this->created_at = std::string(oss.str());
}

void	Channel::SetTopicSetter(const std::string &topic_setter)
{
	this->topic_setter = topic_setter;
}
