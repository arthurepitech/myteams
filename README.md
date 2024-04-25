# myTeams

A chat server and its command line client in C, in the spirit of Microsoft Teams: users, direct
messages, teams, channels and threads, over TCP.

The goal of the project was to design a network protocol and a server that handles many
clients at once without threads, using `select()`.

## Features

- Several clients connected at the same time to a single threaded server.
- Users: log in, log out, list users, show a user.
- Direct messages and message history.
- Teams, channels, threads and replies, with subscriptions.
- Events and logs go through the logging library provided by Epitech (`libs/myteams`).

## Build

Requirements: `gcc`, `make`, Linux.

```bash
make            # builds ./myteams_server and ./myteams_cli
export LD_LIBRARY_PATH=$PWD/libs/myteams
```

## Usage

```bash
./myteams_server 4242
./myteams_cli 127.0.0.1 4242
```

Client commands: `/help`, `/login`, `/logout`, `/users`, `/user`, `/send`, `/messages`,
`/subscribe`, `/subscribed`, `/unsubscribe`, `/use`, `/create`, `/list`, `/info`.

## About

Epitech project (network programming module, 2024), team of two. I wrote 51 of the 61 commits,
on both the server and the client.
