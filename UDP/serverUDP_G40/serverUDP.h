#ifndef SERVERUDP_H
#define SERVERUDP_H

#if defined WIN32 || defined _WIN32
#include <winsock2.h>
typedef int sock_len_t;
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#define closesocket close
typedef socklen_t sock_len_t;
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PROTOPORT 48000
#define BUFFERSIZE 512
#define MAXCLIENTS 32
#define MSG_OK "OK"

typedef struct {
	unsigned long addr;
	unsigned short port;
} ClientId;

typedef struct {
	ClientId list[MAXCLIENTS];
	int count;
	int next;
} ClientTable;

void ErrorHandler(const char *errorMessage);
void ClearWinSock(void);
int is_known(const ClientTable *t, const struct sockaddr_in *a);
void remember(ClientTable *t, const struct sockaddr_in *a);
void get_host_name(const struct sockaddr_in *a, char *name, int size);
void uppercase_vowels(char *s, int len);
int send_datagram(int sock, const struct sockaddr_in *to, const char *data, int len);
void HandleHello(int sock, const struct sockaddr_in *cad, const char *msg);
void HandleString(int sock, const struct sockaddr_in *cad, char *buf, int len);

#endif
