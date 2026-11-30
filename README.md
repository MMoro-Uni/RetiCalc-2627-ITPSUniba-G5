# RetiCalc-2627-ITPSUniba-G5
Esonero Reti di Calcolatori a.a. 2026-27 - I Assegnazione di Laboratorio: Socket TCP

## Informazioni di Sistema
* **Sistema Operativo:** Windows 11 (64-bit) *(sostituire con la versione in uso, es. Windows 10)*
* **Libreria di rete:** WinSock 2.0 (`ws2_32`)
* **Compilatore:** MinGW GCC

## Struttura della Repository
* `TCP/clientTCP-G5/client.c`: Codice sorgente del client TCP.
* `TCP/serverTCP-G5/server.c`: Codice sorgente del server TCP.

## Compilazione
Dopo avere aggiunto `mingw` al PATH di sistema, eseguire `gcc <file>.c -l ws2_32 -o <file>.exe` per compilare.  
I comandi riportati di seguito vanno eseguiti partendo dalla directory iniziale della repository:

```bash
cd TCP/clientTCP-G5
gcc client.c -l ws2_32 -o client.exe
cd ../..
cd TCP/serverTCP-G5
gcc server.c -l ws2_32 -o server.exe

```

## Esecuzione
1. Avviare prima l'eseguibile del **Server** (`server.exe`). Il server si mette in ascolto sulla porta di default `5193` (oppure su una porta specificata come argomento da riga di comando).

2. Avviare successivamente l'eseguibile del **Client** (`client.exe`) e inserire da tastiera l'indirizzo IP del server (es. `127.0.0.1` in locale) e il numero di porta.
