# MyTeams Server 🌐

Welcome to the MyTeams Server repository!

## Features 🚀

- **Real-time Communication** 💬: Instantaneous message exchange to ensure effective team collaboration.
- **User Management** 👤: Handles user accounts including registration, login, and profile management.
- **Data Persistence** 📦: Stores and retrieves data such as messages, user activities, and configurations.
- **Event Notification** 🛎️: Notifies users of relevant events like new messages or updates in real-time.
- **Security** 🔒: Implements standard security measures to protect data and privacy.

## Getting Started 🌟

These instructions will get you a copy of the project up and running on your local machine for development and testing purposes.

### Prerequisites

- GCC compiler
- Make (GNU Make)
- Linux-based operating system (for full compatibility)

### Installing

1. **Clone the repository**

    ```
    git clone <repo url>
    cd myteams
    ```

2. **Build the project**

    ```
    make
    ```

## Running the Server 🖥️

To start the server, specify the port number where the server will listen for incoming connections. Use `LD_LIBRARY_PATH` to ensure the server correctly loads `libmyteams.so`.

```bash
LD_LIBRARY_PATH=./libs/myteams/ ./myteams_server [port]

```

Replace `[port]` with the actual port number you wish to use, for example:

```bash
LD_LIBRARY_PATH=./libs/myteams/ ./myteams_server 8080

```

## Running the Client 🖥️

To start the client, you also need to specify the server IP and port.

```bash
./myteams_cli [server_ip] [port]

```

For example:

```bash
./myteams_cli 127.0.0.1 8080

```

### Client Commands 📝

- `/help`: Show help.
- `/login [user_name]`: Set the `user_name` used by the client.
- `/logout`: Disconnect the client from the server.
- `/users`: Get the list of all users that exist on the domain.
- `/user [user_uuid]`: Get details about the requested user.
- `/send [user_uuid] [message_body]`: Send a message to a specific user.
- `/messages [user_uuid]`: List all messages exchanged with the specified user.
- `/subscribe [team_uuid]`: Subscribe to the events of a team and its subdirectories (enables reception of all events from a team).
- `/subscribed ?[team_uuid]`: List all subscribed teams or list all users subscribed to a team.
- `/unsubscribe [team_uuid]`: Unsubscribe from a team.
- `/use ?[team_uuid] ?[channel_uuid] ?[thread_uuid]`: Sets the command context to a team/channel/thread.
- `/create`: Based on the context, create the sub-resource.
    - **In a team context**: Create a channel. 🏢
    - **In a channel context**: Create a thread. 🧵
    - **In a thread context**: Create a message. 💌
- `/list`: Based on the context, list all the sub-resources.
    - **In a team context**: List all channels.
    - **In a channel context**: List all threads.
    - **In a thread context**: List all messages.
- `/info`: Based on the context, display details of the current resource.
    - **In a team context**: Display details of the team.
    - **In a channel context**: Display details of the channel.
    - **In a thread context**: Display details of the thread.
