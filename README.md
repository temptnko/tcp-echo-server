# TCP Echo Server

A simple TCP echo server and client written in C. This project is for learning purposes only and is not intended for production use.

## Installation

1. Clone the repository:

   ```
   git clone https://github.com/temptnko/tcp-echo-server
   ```
2. Build client + server executables
For server
From root of the project:
   ```
   cd server/
   chmod +x build_server.sh
   ./build_server.sh
   ```
For client:
From root of the project:
   ```
   cd client/
   chmod +x build_client.sh
   ./build_client.sh
   ```
Now we have project binaries ready (server in tcp-echo-server/server/bin/echo-server and client in tcp-echo-server/client/bin/client)
## How to Use
1. Run echo-server
From root of the project:
     ```
    ./server/bin/echo-server
    ./client/bin/client
   ```
**NOTE:** server uses port 7788 by default
