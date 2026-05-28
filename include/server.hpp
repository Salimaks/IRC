/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/15 16:09:29 by agleizes          #+#    #+#             */
/*   Updated: 2026/04/21 13:02:20 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
# define SERVER_HPP

# include "irc.hpp"

class Client;
class Channel;

class Server
{
	private:
		int							port;
		int							server_fd;
		static bool					SignalReceived;
		std::string					password;
		std::vector<Client>			Clients;
		std::vector<Channel>		Channels;
		std::vector<struct pollfd>	fds;
		struct sockaddr_in			address;
		struct sockaddr_in			client_address;
		struct pollfd				new_client;
		void						EnablePollOut(int fd);
		void						DisablePollOut(int fd);
		void						QueueResponse(const std::string &response, int fd);
		void						FlushSendBuffer(int fd);
		void						DisconnectClient(int fd, const std::string &quitMessage);
		void						BroadcastNickChange(const std::string &oldnick, const std::string &newnick);

	public:
		Server();

		Server(const Server &other);

		~Server();

		Server &operator=(const Server &other);

		// Getters
		int 						GetFd();
		int 						GetPort();
		std::string					GetPassword();
		Client						*GetClient(int fd);
		Client						*GetClientNickname(std::string nickname);
		Channel						*GetChannel(std::string channel_name);

		// Setters
		void						SetFd(int server_fd);
		void						SetPort(int port);
		void						SetPassword(std::string password);
		void						AddClient(Client client);
		void						AddChannel(Channel channel);
		void						AddFds(pollfd fd);
		void						Set_Username(std::string &username, int fd);
		void						Set_Nickname(std::string nickname, int fd);

		// Remove
		void						RemoveClient(int fd);
		void						RemoveChannel(std::string channel_name);
		void						RemoveFds(int fd);

		// Send errors
		void						SendError(int code, std::string clientname, int fd, std::string message);
		void						SendError(int code, std::string clientname, std::string channelname, int fd, std::string message);
		void						_sendResponse(std::string response, int fd);
		void						SendToChannel(Channel *channel, const std::string &message);
		void						SendToChannelExcept(Channel *channel, const std::string &message, int fd);

		// Close signal
		static void					SignalHandler(int signal);
		void						Close_fds();

		// Server methods
		void						Init(int port, std::string password);
		void						AcceptClient();
		void						Set_server_socket();
		void						ReceiveData(int fd);
		void						PING(std::string &cmd, int fd);

		// Parsing commands
//		std::vector<std::string>	Split_recivedBuffer(std::string str);
		std::vector<std::string>	Split_cmd(std::string &str);
		void						Parse_cmd(std::string &cmd, int fd);
		void						ProcessClientBuffer(Client *client, int fd);

		// Command Authentication
		bool						NotRegistered(int fd);
		bool						NickNameInUse(std::string &name);
		bool						IsNicknameValid(std::string &name);
		void						Client_authen(int fd, std::string cmd);

		// Command JOIN
		void						JOIN(std::string cmd, int fd);
		int							SplitJoinCmd(std::vector<std::pair<std::string, std::string> > &token, std::string cmd, int fd);
		void						ExistChannel(std::vector<std::pair<std::string, std::string> > &token, int i, int j, int fd);
		void						NotExistChannel(std::vector<std::pair<std::string, std::string> > &token, int i, int fd);
		int     					SearchForClient(std::string nickname);

		// Command PART
		void						PART(std::string cmd, int fd);
		int							SplitCmdPart(std::string cmd, std::vector<std::string> &tmp, std::string &reason, int fd);

		// Command KICK
		void						KICK(std::string cmd, int fd);
		std::string					SplitCmdKick(std::string cmd, std::vector<std::string> &tmp, std::string &user, int fd);

		// Command PRIVMSG
		void						PRIVMSG(std::string cmd, int fd);
		void						CheckForChannels_Clients(std::vector<std::string> &tmp, int fd);

		// Command QUIT
		void						QUIT(std::string cmd, int fd);

		// Command MODE
		void						Mode_cmd(std::string &cmd, int fd);
		std::string					Invite_only(Channel *channel, char opera, std::string chain);
		std::string					Topic_restricted(Channel *channel, char opera, std::string chain);
		std::string					Password_mode(std::vector<std::string> splited, Channel *channel, size_t &pos, char opera, int fd,  std::string chain, std::string &arguments);
		std::string					Operator_privilege(std::vector<std::string> tokens, Channel *channel, size_t &pos, int fd, char opera, std::string chain, std::string &arguments);
		std::string					Channel_limit(std::vector<std::string> splited, Channel *channel, size_t &pos, char opera, int fd,  std::string chain, std::string &arguments);
		bool						Is_Valid_Limit(std::string &limit);
		std::string					Mode_To_Append(std::string chain, char opera, char mode);
		std::vector<std::string>	SplitParams(std::string params);
		void						Get_Cmd_Args(std::string cmd, std::string &name, std::string &mode_set, std::string &arguments);

		// Command TOPIC
		std::string					tTopic();
		void						TOPIC(std::string &cmd, int &fd);
		void						INVITE(std::string &cmd, int &fd);
		std::string					GetTopic(std::string &cmd);
		int							GetPos(std::string &cmd);
};

#endif
