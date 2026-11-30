#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

#define BUFFER_SIZE 512
#define DEFAULT_PORT 5193
#define QLEN 5 // dim della coda di ascolto

void errorHandler(const char *errorMessage) {
    printf("%s (Codice errore: %d)\n", errorMessage, WSAGetLastError());
}

void clearWinSock() {
    WSACleanup();
}

int main(int argc, char *argv[]) {
    WSADATA wsaData;
    int port = DEFAULT_PORT;

    // permette di scegliere una porta da riga di comando, altrimenti default
    if (argc > 1) {
        port = atoi(argv[1]);
        if (port <= 0 || port > 65535) {
            printf("Porta non valida. Uso porta di default: %d\n", DEFAULT_PORT);
            port = DEFAULT_PORT;
        }
    }

    // inizializzazione WinSock 2.0
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        printf("Errore in WSAStartup(): %d\n", iResult);
        return -1;
    }

    // creazione socket di benvenuto (TCP)
    SOCKET serverSocket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET) {
        errorHandler("Errore nella creazione della socket");
        clearWinSock();
        return -1;
    }

    // configurazione dell'indirizzo del server
    struct sockaddr_in sad;
    memset(&sad, 0, sizeof(sad));
    sad.sin_family = AF_INET;
    sad.sin_addr.s_addr = inet_addr("0.0.0.0"); // Ascolta su tutte le interfacce di rete
    sad.sin_port = htons(port);

    // binding della socket
    if (bind(serverSocket, (struct sockaddr *)&sad, sizeof(sad)) == SOCKET_ERROR) {
        errorHandler("Errore nella bind()");
        closesocket(serverSocket);
        clearWinSock();
        return -1;
    }

    // server avviato su una porta a scelta e resta in ascolto
    if (listen(serverSocket, QLEN) == SOCKET_ERROR) {
        errorHandler("Errore nella listen()");
        closesocket(serverSocket);
        clearWinSock();
        return -1;
    }

    printf("Server avviato e in ascolto sulla porta %d...\n", port);

    struct sockaddr_in cad; // indirizzo client
    int clientLen;
    SOCKET clientSocket;

    // server resta sempre in ascolto
    while (1) {
        clientLen = sizeof(cad);
        clientSocket = accept(serverSocket, (struct sockaddr *)&cad, &clientLen);
        if (clientSocket == INVALID_SOCKET) {
            errorHandler("Errore nella accept()");
            continue;
        }

        // visualizza sullo std output l'IP del client connesso
        printf("Connesso con il client il cui nome IP: %s\n", inet_ntoa(cad.sin_addr));

        // il server invia al client la stringa "connessione avvenuta"
        const char *welcomeMsg = "connessione avvenuta";
        if (send(clientSocket, welcomeMsg, strlen(welcomeMsg) + 1, 0) == SOCKET_ERROR) {
            errorHandler("Errore nell'invio del messaggio di benvenuto");
            closesocket(clientSocket);
            continue;
        }

        // gestione delle richieste del client corrente
        char recvBuffer[BUFFER_SIZE];
        char sendBuffer[BUFFER_SIZE];
        int bytesRecv;

        while (1) {
            memset(recvBuffer, 0, BUFFER_SIZE);
            bytesRecv = recv(clientSocket, recvBuffer, BUFFER_SIZE - 1, 0);

            if (bytesRecv <= 0) {
                if (bytesRecv == 0) {
                    printf("Connessione chiusa dal client (%s).\n", inet_ntoa(cad.sin_addr));
                } else {
                    errorHandler("Errore nella recv() dal client");
                }
                break;
            }

            // estrae i tre interi n1, n2, n3 inviati dal client
            int n1, n2, n3;
            if (sscanf(recvBuffer, "%d %d %d", &n1, &n2, &n3) == 3) {
                int res = n1 + n2 - n3;

                // std output dell'operazione e il risultato
                printf("la somma di %d+%d-%d=%d\n", n1, n2, n3, res);

                // se res=100 invia "QUIT", altrimenti invia il risultato res
                memset(sendBuffer, 0, BUFFER_SIZE);
                if (res == 100) {
                    strcpy(sendBuffer, "QUIT");
                } else {
                    sprintf(sendBuffer, "%d", res);
                }

                if (send(clientSocket, sendBuffer, strlen(sendBuffer) + 1, 0) == SOCKET_ERROR) {
                    errorHandler("Errore nell'invio della risposta al client");
                    break;
                }

                // se QUIT, il client chiuderà la connessione; il server può chiudere il socket dedicato
                if (res == 100) {
                    printf("Inviato QUIT al client. Chiusura sessione corrente.\n");
                    break;
                }
            } else {
                printf("Formato dati ricevuto non valido: %s\n", recvBuffer);
                break;
            }
        }

        // chiusura della socket dedicata al client e ritorno in ascolto (Passo 11)
        closesocket(clientSocket);
    }

}
