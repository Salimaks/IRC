/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/20 13:03:01 by xlebecq           #+#    #+#             */
/*   Updated: 2026/04/21 16:03:58 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

Client::Client() 
	: fd(-1), registered(false), nickname(""), logedin(false),
		username(""), buffer(""), ip(""), channels(), outBuffer("")
{}

Client::Client(std::string nickname, std::string username, int fd)
	: fd(fd), registered(false), nickname(nickname),
		logedin(false), username(username), buffer(""), ip(""),
		channels(), outBuffer("")
{}

Client::Client(const Client &other)
{
	*this = other;
}

Client::~Client() {}

Client &Client::operator=(Client const &other)
{
	if(this != &other)
	{
		this->fd = other.fd;
		this->registered = other.registered;
		this->nickname = other.nickname;
		this->logedin = other.logedin;
		this->username = other.username;
		this->buffer = other.buffer;
		this->ip = other.ip;
		this->channels = other.channels;
		this->outBuffer = other.outBuffer;
	}
	return (*this);
}

int Client::GetFd() const
{
	return this->fd;
}

bool Client::GetRegistered() const
{
	return (this->registered);
}

bool Client::GetInvited(const std::string &channelName) const
{
	for(size_t i = 0; i < channels.size(); i++)
	{
		if(this->channels[i] == channelName)
			return true;
	}
	return false;
}

std::string Client::GetNickname() const
{
	return this->nickname;
}

bool Client::GetLogedin() const
{
	return this->logedin;
}

std::string Client::GetUsername() const
{
	return this->username;
}

std::string Client::GetIp() const
{
	return this->ip;
}

std::string Client::GetBuffer() const
{
	return this->buffer;
}

std::string Client::GetHostName() const
{
	return this->GetNickname() + "!" + this->GetUsername();
}

void Client::SetFd(int fd)
{
	this->fd = fd;
}

void Client::SetNickname(const std::string& nickname)
{
	this->nickname = nickname;
}

void Client::SetLogedin(bool value)
{
	this->logedin = value;
}

void Client::SetUsername(const std::string &username)
{
	this->username = username;
}

void Client::SetRegistered(bool Registered)
{
	this->registered = Registered;
}

void Client::SetIp(const std::string &ipadd)
{
	this->ip = ipadd;
}

void Client::ClearBuffer()
{
	buffer.clear();
}

void Client::AddChannelInvitation(const std::string &channelName)
{
	this->channels.push_back(channelName);
}

void Client::RmvChannelInvitation(const std::string &channelName){
	for(size_t i = 0; i < this->channels.size(); i++){
		if(this->channels[i] == channelName)
		{
			this->channels.erase(this->channels.begin() + i);
			return;
		}
		//erase:remove from the vector either a single element or a range of elements
	}
}

void	Client::AppendBuffer(const std::string &received)
{
	this->buffer+= received;
}

void	Client::ReplaceBuffer(const std::string &newBuffer)
{
	this->buffer=newBuffer;
}

std::string	&Client::GetOutBuffer()
{
	return (this->outBuffer);
}

bool	Client::HasPendingOutput() const
{
	return (!this->outBuffer.empty());
}

void	Client::ConsumeOutBuffer(size_t n)
{
	this->outBuffer.erase(0, n);
}

void	Client::AppendOutBuffer(const std::string &data)
{
	this->outBuffer += data;
}
