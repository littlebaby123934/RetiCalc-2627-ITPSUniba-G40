
 Consegna UDP - Reti di Calcolatori 2026-27

**Gruppo:** G40

**Sistema operativo:** macOS Sonoma 14.8.4

**Editor utilizzato per i test:** Visual Studio Code

**Compilatore:** Apple Clang 16.0.0

**Linguaggio di programmazione:** C

## Progetti

- `clientUDP_G40`
- `serverUDP_G40`

## Compilazione

Dalla cartella UDP, su macOS:

```bash
clang serverUDP_G40/serverUDP.c -o serverUDP
clang clientUDP_G40/clientUDP.c -o clientUDP
```

Su Windows (MinGW GCC):

```bash
gcc serverUDP_G40/serverUDP.c -o serverUDP.exe -lws2_32
gcc clientUDP_G40/clientUDP.c -o clientUDP.exe -lws2_32
```


In Eclipse, su Windows con MinGW GCC, aggiungere
la libreria `ws2_32` al linker.

## Esecuzione

Avviare il server:

```bash
./serverUDP
```

Avviare il client in un secondo terminale:

```bash
./clientUDP
```

Su Windows, utilizzare rispettivamente
`.\serverUDP.exe` e `.\clientUDP.exe`.

Per una prova sullo stesso computer, utilizzare
l'indirizzo IP 127.0.0.1 e la porta 48000.

Il server utilizza per impostazione predefinita
la porta 48000 e tutte le interfacce di rete locali.

È possibile specificare una porta e, facoltativamente,un indirizzo IP locale:
```bash
./serverUDP 48000 127.0.0.1
```

## Protocollo di comunicazione

Il client e il server comunicano mediante socket UDP,
utilizzando le funzioni `sendto()` e `recvfrom()`.
Ogni messaggio viene trasmesso mediante un datagramma UDP.

Il client acquisisce da tastiera il nome dell'host
e il numero di porta del server.

Il client invia al server il messaggio "ciao dal client".

Il server visualizza il messaggio ricevuto insieme
al nome dell'host del client, ricavato mediante
la funzione `gethostbyaddr()`, e risponde con "OK".
Se il nome non è disponibile, utilizza l'indirizzo IP.

Il client visualizza il messaggio "OK", acquisisce
una stringa alfanumerica e la invia al server.

Il server converte le vocali minuscole in maiuscole,
lasciando invariati gli altri caratteri, e restituisce
la stringa elaborata allo stesso client.

Il client visualizza la stringa ricevuta e continua
a inviare stringhe fino all'inserimento di una
stringa vuota.

Il client termina, mentre il server rimane in attesa
di ulteriori datagrammi.

Il server riconosce il messaggio iniziale attraverso
l'indirizzo IP e il numero di porta del client.
La tabella dei client può contenere fino a 32
elementi (`MAXCLIENTS`).

## Test effettuati

Il client e il server sono stati compilati ed eseguiti
localmente su macOS Sonoma 14.8.4.

- Comunicazione tramite 127.0.0.1 e porta 48000.
- Invio del messaggio "ciao dal client".
- Ricezione del messaggio "OK".
- Input: ciao123. Risposta ricevuta: cIAO123.
- Input: aeiou. Risposta ricevuta: AEIOU.
- Input: informatica. Risposta ricevuta: InfOrmAtIcA.
- Input: 12345. Risposta ricevuta: 12345.
- Input: bcdfg. Risposta ricevuta: bcdfg.

I test locali descritti sono stati completati con successo.

Il codice è progettato per essere portabile su Windows,
 e macOS mediante direttive di compilazione
. I test descritti sono stati effettuati
su macOS.
