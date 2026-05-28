*This project has been created as part of the 42 curriculum by skassimi, agleizes, xlebecq.*

# FT_IRC

## Description

This project consists of implementing a simplified Internet Relay Chat (IRC) server in C++98.

The goal is to understand network programming using TCP/IP and to build a server capable of handling multiple clients simultaneously using non-blocking I/O.

It reproduces the core behavior of an IRC server, allowing users to connect, authenticate, join channels, and exchange messages.

## Features

- Multiple clients handling (non-blocking sockets)
- Authentication system (PASS, NICK, USER)
- Channel management
- Private messaging
- Broadcasting messages to channel members
- Operator and user roles

### Channel operator commands:

- KICK: remove a client from a channel
- INVITE: invite a client to a channel
- TOPIC: change or view the channel topic
- MODE:
  - 'i': invite-only channel
  - 't': restrict topic changes to operators
  - 'k': set/remove channel password
  - 'o': give/remove operator privileges
  - 'l': set/remove user limit

## Instructions

### Compile the project using:

```bash
make
```

### Run the server with:

```bash
./ircserv <port> <password>
```

### Example:

```bash
./ircserv 6667 password
```

## Connecting with an IRC client

### Using irssi

```bash
irssi -c localhost -p 6667 -w password -n xavier
```

### Join a channel:

```bash
/join #room
```

## Testing with netcat
### You can test partial packet handling:

```bash
nc -C localhost 6667
```

### Then type:

```bash
PASS password
NICK xavier
USER xavier 0 * :xavier
```

## Command examples

### Send a private message
PRIVMSG bob :hello

### Send a message to a channel
PRIVMSG #test :hello everyone

### Join a channel
JOIN #test

### Leave a channel
PART #test :bye

### Set invite-only mode
MODE #test +i

### Invite a user
INVITE bob #test

### Kick a user
KICK #test bob :bye

### Set a topic
TOPIC #test :new topic

## Error handling

The server handles standard IRC errors such as:
- 401: No such nick/channel
- 403: No such channel
- 404: Cannot send to channel
- 433: Nickname already in use
- 461: Not enough parameters
- 482: You're not channel operator

## Resources

- ft_irc Implementation Guide (Medium)
  https://medium.com/@afatir.ahmedfatir/small-irc-server-ft-irc-42-network-7cee848de6f9

- IRC server explanation (YouTube)
  https://www.youtube.com/watch?v=Qkiu0clasuQ

- Modern IRC Documentation
  https://modern.ircdocs.horse/

### Man pages

- socket(2) - create endpoint for communication
- bind(2) - bind a socket to an address
- listen(2) - listen for incoming connections
- accept(2) - accept a connection
- connect(2) - initiate a connection
- send(2) - send data
- recv(2) - receive data
- poll(2) - monitor multiple file descriptors
- fcntl(2) - set non-blocking mode
- close(2) - close a file descriptor

### AI usage

AI was used as a learning support tool throughout the project.

It helped to better understand the IRC protocol, networking concepts, and debugging strategies.

All AI-assisted content was reviewed, tested, and fully understood before integration.
