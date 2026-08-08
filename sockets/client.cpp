#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

void server()
{
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket, (sockaddr*)&address, sizeof(address));

    listen(server_socket, 1);

    std::cout << "Waiting for connection...\n";

    int client_socket = accept(server_socket, nullptr, nullptr);

    char buffer[1024];

    int received = recv(client_socket, buffer, sizeof(buffer), 0);

    std::cout << "Received: "
              << std::string(buffer, received)
              << "\n";

    close(client_socket);
    close(server_socket);
}

void client()
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);

    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    connect(sock, (sockaddr*)&server, sizeof(server));

    const char* message = "Hello from client!";

    send(sock, message, strlen(message), 0);

    close(sock);
}

int main()
{
    // Open TWO terminals.

    // Terminal 1:
    // ./program
    // server();

    // Terminal 2:
    // ./program
    client();

    return 0;
}