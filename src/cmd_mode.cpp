/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_mode.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/15 15:30:05 by agleizes          #+#    #+#             */
/*   Updated: 2026/04/20 13:16:48 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

std::string Server::Mode_To_Append(std::string chain, char opera, char mode)
{
	std::stringstream ss;
	char last = '\0';

	for (size_t i = 0; i < chain.size(); i++)
	{
		if (chain[i] == '+' || chain[i] == '-')
			last = chain[i];
	}
	if (last != opera)
		ss << opera << mode;
	else
		ss << mode;
	return ss.str();
}

void Server::Get_Cmd_Args(std::string cmd, std::string &name, std::string &modeset, std::string &params)
{
	std::istringstream stm(cmd);
	std::string command;

	name.clear();
	modeset.clear();
	params.clear();

	stm >> command;
	stm >> name;
	stm >> modeset;
	std::getline(stm, params);

	size_t pos = params.find_first_not_of(" \t\v");
	if (pos != std::string::npos)
		params = params.substr(pos);
	else
		params.clear();
}

std::vector<std::string> Server::SplitParams(std::string params)
{
	if (!params.empty() && params[0] == ':')
		params.erase(params.begin());
	std::vector<std::string> tokens;
	std::string param;
	std::istringstream stm(params);

	while (stm >> param)
		tokens.push_back(param);
	return tokens;
}

void Server::Mode_cmd(std::string &cmd, int fd)
{
	std::string channelName;
	std::string params;
	std::string modeset;
	std::stringstream mode_chain;
	std::string arguments;
	Channel *channel;
	char opera = '\0';
	Client *cli = GetClient(fd);

	arguments.clear();
	Get_Cmd_Args(cmd, channelName, modeset, params);
	std::vector<std::string> tokens = SplitParams(params);

	if (channelName.empty())
	{
		_sendResponse(ERR_NOTENOUGHPARAM(cli->GetNickname(), std::string("MODE")), fd);
		return;
	}
	if (channelName[0] != '#' || !(channel = GetChannel(channelName.substr(1))))
	{
		_sendResponse(ERR_CHANNELNOTFOUND(cli->GetNickname(), channelName), fd);
		return ;
	}
	if (!channel->GetClient(fd) && !channel->GetAdmin(fd))
	{
		SendError(442, GetClient(fd)->GetNickname(), channelName.substr(1), GetClient(fd)->GetFd(), " :You're not on that channel\r\n");
		return;
	}
	if (modeset.empty())
	{
		std::string modes = channel->GetModes();
		std::string mode_params = channel->GetModeParams();

		if (!mode_params.empty())
			modes += mode_params;

		_sendResponse(RPL_CHANNELMODES(cli->GetNickname(), channel->GetName(), modes) 
			+ RPL_CREATIONTIME(cli->GetNickname(), channel->GetName(), channel->GetCreatedAt()), fd);
		return ;
	}
	if (!channel->GetAdmin(fd))
	{
		_sendResponse(ERR_NOTOPERATOR(cli->GetNickname(), channel->GetName()), fd);
		return ;
	}

	size_t pos = 0;
	for (size_t i = 0; i < modeset.size(); i++)
	{
		if (modeset[i] == '+' || modeset[i] == '-')
			opera = modeset[i];
		else
		{
			if (modeset[i] == 'i')
				mode_chain << Invite_only(channel, opera, mode_chain.str());
			else if (modeset[i] == 't')
				mode_chain << Topic_restricted(channel, opera, mode_chain.str());
			else if (modeset[i] == 'k')
				mode_chain << Password_mode(tokens, channel, pos, opera, fd, mode_chain.str(), arguments);
			else if (modeset[i] == 'o')
				mode_chain << Operator_privilege(tokens, channel, pos, fd, opera, mode_chain.str(), arguments);
			else if (modeset[i] == 'l')
				mode_chain << Channel_limit(tokens, channel, pos, opera, fd, mode_chain.str(), arguments);
			else
				_sendResponse(ERR_UNKNOWNMODE(cli->GetNickname(), std::string(1, modeset[i])), fd);
		}
	}
	if (mode_chain.str().empty())
		return;
	std::string prefix = cli->GetNickname() + "!" + cli->GetUsername() + "@localhost";
	SendToChannel(channel, RPL_CHANGEMODE(prefix, channel->GetName(), mode_chain.str(), arguments));
}

std::string Server::Invite_only(Channel *channel, char opera, std::string chain)
{
	std::string param;

	param.clear();
	if(opera == '+' && !channel->GetModeValueAtIndex(0))
	{
		channel->SetModesAtindex(0, true);
		channel->SetInviteOnly(1);
		param = Mode_To_Append(chain, opera, 'i');
	}
	else if (opera == '-' && channel->GetModeValueAtIndex(0))
	{
		channel->SetModesAtindex(0, false);
		channel->SetInviteOnly(0);
		param =  Mode_To_Append(chain, opera, 'i');
	}
	return param;
}

std::string Server::Topic_restricted(Channel *channel , char opera, std::string chain)
{
	std::string param;

	param.clear();
	if(opera == '+' && !channel->GetModeValueAtIndex(1))
	{
		channel->SetModesAtindex(1, true);
		channel->SetTopicRestricted(true);
		param = Mode_To_Append(chain, opera, 't');
	}
	else if (opera == '-' && channel->GetModeValueAtIndex(1))
	{
		channel->SetModesAtindex(1, false);
		channel->SetTopicRestricted(false);
		param = Mode_To_Append(chain, opera, 't');
	}
	return param;
}

bool validPassword(std::string password)
{
	if(password.empty())
		return false;
	for(size_t i = 0; i < password.size(); i++)
	{
		if(!std::isalnum(password[i]) && password[i] != '_')
			return false;
	}
	return true;
}
std::string Server::Password_mode(std::vector<std::string> tokens, Channel *channel, size_t &pos, char opera, int fd, std::string chain, std::string &arguments)
{
	std::string param;
	std::string pass;

	if (opera == '+')
	{
		if (tokens.size() <= pos)
		{
			_sendResponse(ERR_NEEDMODEPARAM(GetClient(fd)->GetNickname(),
				channel->GetName(), std::string("(k)")), fd);
			return ("");
		}

		pass = tokens[pos++];

		if (!validPassword(pass))
		{
			_sendResponse(ERR_INVALIDMODEPARAM(GetClient(fd)->GetNickname(),
				channel->GetName(), std::string("(k)")), fd);
			return ("");
		}
		if (channel->GetModeValueAtIndex(2))
		{
			_sendResponse(ERR_KEYSET(GetClient(fd)->GetNickname(),
				channel->GetName()), fd);
			return ("");
		}

		channel->SetModesAtindex(2, true);
		channel->SetPassword(pass);
		if (!arguments.empty())
			arguments += " ";
		arguments += pass;
		param = Mode_To_Append(chain, opera, 'k');
	}
	else if (opera == '-')
	{
		if (channel->GetModeValueAtIndex(2))
		{
			channel->SetModesAtindex(2, false);
			channel->SetPassword("");
			param = Mode_To_Append(chain, opera, 'k');
		}
	}
	return (param);
}

std::string Server::Operator_privilege(std::vector<std::string> tokens, Channel *channel, size_t &pos, int fd, char opera, std::string chain, std::string &arguments)
{
	std::string user;
	std::string param;

	if (tokens.size() > pos)
		user = tokens[pos++];
	else
	{
		_sendResponse(ERR_NEEDMODEPARAM(GetClient(fd)->GetNickname(), channel->GetName(), std::string("(o)")), fd);
		return param;
	}

	if (!GetClientNickname(user))
	{
		_sendResponse(ERR_NOSUCHNICK(GetClient(fd)->GetNickname(), user), fd);
		return param;
	}

	if(!channel->ClientInChannel(user))
	{
		_sendResponse(":localhost 441 " + GetClient(fd)->GetNickname() + " " + user + " #" + channel->GetName() + " :They aren't on that channel\r\n", fd);
		return (param);
	}

	if(opera == '+')
	{
		if (channel->Change_ClientToAdmin(user))
		{
			param = Mode_To_Append(chain, opera, 'o');
			if(!arguments.empty())
				arguments += " ";
			arguments += user;
		}
	}
	else if (opera == '-')
	{
		if (channel->Change_AdminToClient(user))
		{
			param = Mode_To_Append(chain, opera, 'o');
			if(!arguments.empty())
				arguments += " ";
			arguments += user;
		}
	}
	return param;
}

bool Server::Is_Valid_Limit(std::string& limit)
{
	return (!(limit.find_first_not_of("0123456789") != std::string::npos) && std::atoi(limit.c_str()) > 0);
}

std::string Server::Channel_limit(std::vector<std::string> tokens,  Channel *channel, size_t &pos, char opera, int fd, std::string chain, std::string& arguments)
{
	std::string limit;
	std::string param;

	param.clear();
	limit.clear();
	if(opera == '+')
	{
		if(tokens.size() > pos )
		{
			limit = tokens[pos++];
			if(!Is_Valid_Limit(limit))
			{
				_sendResponse(ERR_INVALIDMODEPARAM(GetClient(fd)->GetNickname(), channel->GetName(), std::string("(l)")), fd);
			}
			else
			{
				channel->SetModesAtindex(4, true);
				channel->SetLimit(std::atoi(limit.c_str()));
				if(!arguments.empty())
					arguments += " ";
				arguments += limit;
				param =  Mode_To_Append(chain, opera, 'l');
			}
		}
		else
			_sendResponse(ERR_NEEDMODEPARAM(GetClient(fd)->GetNickname(), channel->GetName(), std::string("(l)")), fd);
	}
	else if (opera == '-' && channel->GetModeValueAtIndex(4))
	{
		channel->SetModesAtindex(4, false);
		channel->SetLimit(0);
		param  = Mode_To_Append(chain, opera, 'l');
	}
	return param;
}
