#ifndef CLIENTTCP_H
#define CLIENTTCP_H

#if defined WIN32 || defined _WIN32
#include <winsock2.h>
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#define closesocket close
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>

#define BUFFERSIZE 512
#define MSG_QUIT "QUIT"

void ErrorHandler(const char *errorMessage);
void ClearWinSock(void);
int send_line(int sock, const char *text);
int recv_line(int sock, char *buf, int size);
int read_line(char *buf, int size);
int read_int(const char *prompt, long min, long max, long *value);

#endif
