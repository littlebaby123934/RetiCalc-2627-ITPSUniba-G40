# Consegna TCP - Reti di Calcolatori 2026-27

**Gruppo:** G40

**Sistema operativo:** Windows 11 Home, versione 26H2

**Editor utilizzato per i test:** Visual Studio Code

**Compilatore:** MinGW GCC 6.3.0

**Linguaggio di programmazione:** C

## Progetti

- `client-TCP_G40`
- `serverTCP_G40`

## Compilazione

Dalla cartella TCP, su Windows:

```bash
gcc serverTCP_G40/serverTCP.c -o serverTCP.exe -lws2_32
gcc client-TCP_G40/clientTCP.c -o clientTCP.exe -lws2_32
```

Su Linux, compilare senza l'opzione `-lws2_32`.

## Esecuzione

Avviare il server:

```bash
.\serverTCP.exe
```

Avviare il client in un secondo terminale:

```bash
.\clientTCP.exe
```

Per una prova sullo stesso computer, utilizzare
l'indirizzo IP 127.0.0.1 e la porta 27015.

## Protocollo di comunicazione

Il client e il server comunicano mediante socket TCP,
utilizzando messaggi di testo terminati da `\n`.

Il server invia al client il messaggio "connessione avvenuta".

Il client acquisisce tre numeri interi n1, n2 e n3
e li invia al server.

Il server calcola n1 + n2 - n3 e restituisce il risultato.

Se il risultato è uguale a 100, il server invia
il messaggio QUIT. Il client chiude la connessione
e termina, mentre il server rimane in ascolto
per nuove connessioni.

## Test effettuati

Il client e il server sono stati compilati ed eseguiti
localmente su Windows 11.

- Connessione tramite 127.0.0.1 e porta 27015.
- Input: 20, 30, 10. Risultato ricevuto: 40.
- Input: 80, 30, 10. Risposta ricevuta: QUIT.
- Chiusura della connessione e permanenza del server in ascolto.

I test locali descritti sono stati completati con successo.
