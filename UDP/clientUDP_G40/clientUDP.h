#ifndef CLIENTUDP_H
#define CLIENTUDP_H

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
#include <errno.h>
#include <ctype.h>

#define BUFFERSIZE 512
#define MSG_HELLO "ciao dal client"

void ErrorHandler(const char *errorMessage);
void ClearWinSock(void);
int read_line(char *buf, int size);
int read_int(const char *prompt, long min, long max, long *value);
int resolve_host(const char *host, struct in_addr *addr);
int send_datagram(int sock, const struct sockaddr_in *to, const char *data, int len);
int recv_datagram(int sock, const struct sockaddr_in *server, char *buf, int size);

#endif
