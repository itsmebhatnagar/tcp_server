#include <stdio.h>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
   
   printf("=== NEW SERVER CODE RUNNING ===\n");
     WSADATA wsa;
    SOCKET server_socket, client_socket;
    struct sockaddr_in server, client;
    int client_len = sizeof(client);
    char buffer[BUFFER_SIZE];

    WSAStartup(MAKEWORD(2,2), &wsa);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    bind(server_socket, (struct sockaddr*)&server, sizeof(server));
    listen(server_socket, 5);

    printf("Server listening on port %d...\n", PORT);

    while (1) {   // 🔁 SERVER NEVER DIES
        client_socket = accept(server_socket,
            (struct sockaddr*)&client, &client_len);

        printf("Client connected!\n");

        while (1) {   // 🔁 CLIENT LOOP
            memset(buffer, 0, BUFFER_SIZE);

            int bytes = recv(client_socket, buffer, BUFFER_SIZE, 0);

            if (bytes <= 0) {
                printf("Client disconnected.\n");
                break;
            }

            printf("Client says: %s\n", buffer);
        }

        closesocket(client_socket);
    }

    closesocket(server_socket);
    WSACleanup();
    return 0;
}
