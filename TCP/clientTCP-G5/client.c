#define WIN32_LEAN_AND_MEAN //usato da winsock2 per non creare conflitti con windows.h

#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>

int main(void) {
    WSADATA wsaData;
    SOCKET ConnectSocket = INVALID_SOCKET;
    struct addrinfo *result = NULL, *ptr = NULL, hints;
    int iResult;

    iResult = WSAStartup(MAKEWORD(2,2), &wsaData);
    if (iResult != 0) {
        printf("Errore WSAStartup: %d\n", iResult);
        return 1;
    }

    ZeroMemory(&hints, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    //temporaneamente hardcoded per testing, cambiare dopo
    iResult = getaddrinfo("localhost", "27015", &hints, &result);
    if (iResult != 0) {
        printf("Errore getaddrinfo: %d\n", iResult);
        WSACleanup();
        return 1;
    }

    for(ptr = result; ptr != NULL; ptr = ptr->ai_next) {
        ConnectSocket = socket(ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol);
        if (ConnectSocket == INVALID_SOCKET) {
            printf("Errore socket: %d\n", WSAGetLastError());
            WSACleanup();
            return 1;
        }

        iResult = connect(ConnectSocket, ptr->ai_addr, (int)ptr->ai_addrlen);
        if (iResult == SOCKET_ERROR) {
            closesocket(ConnectSocket);
            ConnectSocket = INVALID_SOCKET;
        } else { break; }
    }

    freeaddrinfo(result);

    if (ConnectSocket == INVALID_SOCKET) {
        printf("Nessuna connessione avvenuta.\n");
        WSACleanup();
        return 1;
    } else {
        printf("Connessione avvenuta.\n");
        printf("Chiusura del socket.\n");
        closesocket(ConnectSocket);
        WSACleanup();
        return 0;
    }
}
