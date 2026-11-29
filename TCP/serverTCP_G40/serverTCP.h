#ifndef SERVERTCP_H
#define SERVERTCP_H

#if defined WIN32 || defined _WIN32
#include <winsock2.h>
typedef int sock_len_t;
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#define closesocket close
typedef socklen_t sock_len_t;
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>

#define PROTOPORT 27015
#define QLEN 6
#define BUFFERSIZE 512
#define QUIT_VALUE 100
#define MSG_CONNECTED "connessione avvenuta"
#define MSG_QUIT "QUIT"

void ErrorHandler(const char *errorMessage);
void ClearWinSock(void);
int send_line(int sock, const char *text);
int recv_line(int sock, char *buf, int size);
int parse_three_ints(const char *s, int *n1, int *n2, int *n3);
void HandleTCPClient(int clientSocket);

#endif
