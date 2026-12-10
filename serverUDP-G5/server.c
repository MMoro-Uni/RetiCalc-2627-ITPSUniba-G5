#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#define _WIN32_WINNT 0x0A00

#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define PORT 48000
#define BUFFER_SIZE 512
#define MAX_CLIENTS 128

int main(void) {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        return 1;
    }

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == INVALID_SOCKET) {
        WSACleanup();
        return 1;
    }

    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    serverAddr.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    struct sockaddr_in clients[MAX_CLIENTS];
    int clientCount = 0;

    char buffer[BUFFER_SIZE];
    char host[NI_MAXHOST];
    struct sockaddr_in clientAddr;

    while (1) {
        int clientLen = sizeof(clientAddr);
        int recvLen = recvfrom(sock, buffer, BUFFER_SIZE - 1, 0,
                               (struct sockaddr *)&clientAddr, &clientLen);
        if (recvLen == SOCKET_ERROR) {
            continue;
        }
        buffer[recvLen] = '\0';

        if (getnameinfo((struct sockaddr *)&clientAddr, clientLen,
                        host, sizeof(host), NULL, 0, 0) != 0) {
            strcpy(host, "sconosciuto");
        }

        printf("MSG ricevuto dal client con nomehost: %s - Messaggio: %s\n", host, buffer);

        int known = 0;
        for (int i = 0; i < clientCount; i++) {
            if (clients[i].sin_addr.s_addr == clientAddr.sin_addr.s_addr &&
                clients[i].sin_port == clientAddr.sin_port) {
                known = 1;
                break;
            }
        }

        if (!known) {
            if (clientCount < MAX_CLIENTS) {
                clients[clientCount++] = clientAddr;
            }
            sendto(sock, "OK", 2, 0, (struct sockaddr *)&clientAddr, clientLen);
        } else {
            for (int i = 0; buffer[i] != '\0'; i++) {
                char c = (char)tolower((unsigned char)buffer[i]);
                if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
                    buffer[i] = (char)toupper((unsigned char)buffer[i]);
                }
            }
            sendto(sock, buffer, (int)strlen(buffer), 0,
                   (struct sockaddr *)&clientAddr, clientLen);
        }
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
