#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

#define BUFFER_SIZE 512

void errorHandler(const char *errorMessage) {
    printf("%s (Codice errore: %d)\n", errorMessage, WSAGetLastError());
}

void clearWinSock() {
    WSACleanup();
}

int main(void) {
    WSADATA wsaData;

    // inizializzazione WinSock 2.0
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        printf("Errore in WSAStartup(): %d\n", iResult);
        return -1;
    }

    // creazione della socket client
    SOCKET clientSocket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (clientSocket == INVALID_SOCKET) {
        errorHandler("Errore nella creazione della socket");
        clearWinSock();
        return -1;
    }

    // passo 2: Il client legge da tastiera l'IP dell'host e il numero di porta
    char serverIP[64];
    int serverPort;

    printf("Inserisci l'indirizzo IP del server (es. 127.0.0.1): ");
    if (scanf("%63s", serverIP) != 1) {
        printf("Input IP non valido.\n");
        closesocket(clientSocket);
        clearWinSock();
        return -1;
    }

    printf("Inserisci il numero di porta del server (es. 5193): ");
    if (scanf("%d", &serverPort) != 1 || serverPort <= 0 || serverPort > 65535) {
        printf("Numero di porta non valido.\n");
        closesocket(clientSocket);
        clearWinSock();
        return -1;
    }

    // costruzione della struttura indirizzo del server
    struct sockaddr_in sad;
    memset(&sad, 0, sizeof(sad));
    sad.sin_family = AF_INET;
    sad.sin_addr.s_addr = inet_addr(serverIP);
    sad.sin_port = htons(serverPort);

    if (sad.sin_addr.s_addr == INADDR_NONE) {
        printf("Indirizzo IP malformato.\n");
        closesocket(clientSocket);
        clearWinSock();
        return -1;
    }

    // la connessione al server
    if (connect(clientSocket, (struct sockaddr *)&sad, sizeof(sad)) == SOCKET_ERROR) {
        errorHandler("Errore di connessione al server");
        closesocket(clientSocket);
        clearWinSock();
        return -1;
    }

    // "connessione avvenuta" e la stampa
    char recvBuffer[BUFFER_SIZE];
    memset(recvBuffer, 0, BUFFER_SIZE);

    int bytesRecv = recv(clientSocket, recvBuffer, BUFFER_SIZE - 1, 0);
    if (bytesRecv <= 0) {
        errorHandler("Errore nella ricezione del messaggio di benvenuto");
        closesocket(clientSocket);
        clearWinSock();
        return -1;
    }
    printf("Messaggio dal server: %s\n", recvBuffer);

    // invio dati e ricezione risposta
    char sendBuffer[BUFFER_SIZE];
    int n1, n2, n3;

    while (1) {
        // lettura tre interi n1, n2 ed n3
        printf("\nInserisci tre numeri interi (n1 n2 n3): ");
        if (scanf("%d %d %d", &n1, &n2, &n3) != 3) {
            printf("Input non valido. Inserire tre numeri interi separati da spazio.\n");
            // pulizia del buffer di input in caso di caratteri non numerici
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }

        // formatta i tre interi in una stringa e li invia al server
        memset(sendBuffer, 0, BUFFER_SIZE);
        sprintf(sendBuffer, "%d %d %d", n1, n2, n3);

        if (send(clientSocket, sendBuffer, strlen(sendBuffer) + 1, 0) == SOCKET_ERROR) {
            errorHandler("Errore nell'invio dei numeri al server");
            break;
        }

        // ricezione stringa dal server e visualizzazione 
        memset(recvBuffer, 0, BUFFER_SIZE);
        bytesRecv = recv(clientSocket, recvBuffer, BUFFER_SIZE - 1, 0);
        if (bytesRecv <= 0) {
            if (bytesRecv == 0) {
                printf("Il server ha chiuso la connessione.\n");
            } else {
                errorHandler("Errore nella ricezione della risposta dal server");
            }
            break;
        }

        printf("Risposta dal server: %s\n", recvBuffer);

        // se stringa = "QUIT", chiude la connessione e termina il processo
        if (strcmp(recvBuffer, "QUIT") == 0) {
            printf("Ricevuto comando QUIT. Chiusura connessione e terminazione...\n");
            break;
        }
       
    }

    // chiusura socket e pulizia risorse WinSock
    closesocket(clientSocket);
    clearWinSock();
    return 0;
}
