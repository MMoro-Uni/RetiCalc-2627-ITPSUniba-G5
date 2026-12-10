#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#define _WIN32_WINNT 0x0A00

#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 512

int main(void) {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        return 1;
    }

    char host[NI_MAXHOST];
    char port[16];

    printf("Nome host server: ");
    fgets(host, sizeof(host), stdin);
    host[strcspn(host, "\r\n")] = '\0';

    printf("Porta server: ");
    fgets(port, sizeof(port), stdin);
    port[strcspn(port, "\r\n")] = '\0';

    struct addrinfo hints, *res = NULL;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    hints.ai_protocol = IPPROTO_UDP;

    if (getaddrinfo(host, port, &hints, &res) != 0) {
        WSACleanup();
        return 1;
    }

    SOCKET sock = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sock == INVALID_SOCKET) {
        freeaddrinfo(res);
        WSACleanup();
        return 1;
    }

    char buffer[BUFFER_SIZE];
    struct sockaddr_in fromAddr;
    int fromLen = sizeof(fromAddr);

    printf("Messaggio iniziale: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\r\n")] = '\0';

    sendto(sock, buffer, (int)strlen(buffer), 0, res->ai_addr, (int)res->ai_addrlen);

    int recvLen = recvfrom(sock, buffer, BUFFER_SIZE - 1, 0,
                           (struct sockaddr *)&fromAddr, &fromLen);
    if (recvLen != SOCKET_ERROR) {
        buffer[recvLen] = '\0';
        printf("%s\n", buffer);
    }

    while (1) {
        printf("Inserisci stringa alfanumerica: ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            break;
        }
        buffer[strcspn(buffer, "\r\n")] = '\0';

        if (strlen(buffer) == 0) {
            break;
        }

        sendto(sock, buffer, (int)strlen(buffer), 0, res->ai_addr, (int)res->ai_addrlen);

        fromLen = sizeof(fromAddr);
        recvLen = recvfrom(sock, buffer, BUFFER_SIZE - 1, 0,
                           (struct sockaddr *)&fromAddr, &fromLen);
        if (recvLen != SOCKET_ERROR) {
            buffer[recvLen] = '\0';
            for (int i = 0; buffer[i] != '\0'; i++) {
                if (buffer[i] == 'A' || buffer[i] == 'E' || buffer[i] == 'I' ||
                    buffer[i] == 'O' || buffer[i] == 'U') {
                    printf("%c ", buffer[i]);
                }
            }
            printf("\n");
        }
    }

    freeaddrinfo(res);
    closesocket(sock);
    WSACleanup();
    return 0;
}
