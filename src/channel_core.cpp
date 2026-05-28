/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   channel_core.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skassimi <skassimi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 21:21:13 by xlebecq           #+#    #+#             */
/*   Updated: 2026/04/09 17:11:45 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

Channel::Channel() : you_can_invite(0), topic(0), key(0), limit(0),
	topic_restricted(false), name(""), time_creation(""), password(""),
	created_at(""), topic_content(""), topic_setter("")
{
	this->modes.push_back(std::make_pair('i', false));
	this->modes.push_back(std::make_pair('t', false));
	this->modes.push_back(std::make_pair('k', false));
	this->modes.push_back(std::make_pair('o', false));
	this->modes.push_back(std::make_pair('l', false));

}

Channel::Channel(Channel const &other)
{
	*this = other;
}

Channel	&Channel::operator=(Channel const &other)
{
	if (this != &other)
	{
		this->you_can_invite = other.you_can_invite;
		this->topic = other.topic;
		this->key = other.key;
		this->limit = other.limit;
		this->topic_restricted = other.topic_restricted;
		this->name = other.name;
		this->password = other.password;
		this->created_at = other.created_at;
		this->topic_content = other.topic_content;
		this->clients = other.clients;
		this->admins = other.admins;
		this->modes = other.modes;
		this->topic_setter = other.topic_setter;
		this->time_creation = other.time_creation;
	}
	return (*this);
}

Channel::~Channel()
{}
