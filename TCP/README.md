# Consegna TCP - Reti di Calcolatori 2026-27


**Gruppo:** GT40

**Sistema operativo:** Windows 11 Home, versione 26H2

**Editor utilizzato per i test:** Visual Studio Code

**Compilatore:** MinGW GCC 6.3.0

**Linguaggio:** C

## Progetti

- `client-TCP_GT40`
- `serverTCP_GT40`

## Compilazione

Dalla cartella TCP, su Windows:

```bash
gcc serverTCP_GT40/serverTCP.c -o serverTCP.exe -lws2_32
gcc client-TCP_GT40/clientTCP.c -o clientTCP.exe -lws2_32
```

## Esecuzione

Avviare il server:

```bash
.\serverTCP.exe
```

Avviare il client in un secondo terminale:

```bash
.\clientTCP.exe
```

Per una prova sullo stesso computer, utilizzare l'indirizzo IP 127.0.0.1 e la porta 27015.

## Protocollo

La comunicazione avviene mediante socket TCP, utilizzando messaggi di testo terminati da `\n`.

Il client invia tre numeri interi n1, n2 e n3. Il server calcola n1 + n2 - n3 e restituisce il risultato.

Se il risultato è uguale a 100, il server invia il messaggio QUIT. Il client chiude la connessione e termina, mentre il server rimane in ascolto.

## Test effettuati

Il client e il server sono stati compilati ed eseguiti su Windows 11.

- Connessione locale tramite 127.0.0.1 e porta 27015.
- Input: 20, 30, 10. Risultato ricevuto: 40.
- Input: 80, 30, 10. Risposta ricevuta: QUIT.
- Chiusura della connessione e permanenza del server in ascolto.

I test locali descritti sono stati completati con successo.
**Gruppo:** GT40

**Sistema operativo:** Windows 11

**Editor utilizzato:** Visual Studio Code

**Linguaggio di programmazione: C

## Progetti

- `client-TCP_GT40`
- `serverTCP_GT40`

## Protocollo di comunicazione

Il client e il server comunicano tramite socket TCP.

Il client invia tre numeri interi n1, n2 e n3. Il server calcola n1 + n2 - n3 e restituisce il risultato.

Se il risultato è uguale a 100, il server invia il messaggio QUIT. Il client termina la connessione, mentre il server rimane in ascolto per nuove connessioni.
