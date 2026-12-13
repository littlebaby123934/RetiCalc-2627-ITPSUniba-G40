#include "serverUDP.h"

void ErrorHandler(const char *errorMessage) {
	fprintf(stderr, "%s", errorMessage);
}

void ClearWinSock(void) {
#if defined WIN32 || defined _WIN32
	WSACleanup();
#endif
}

int is_known(const ClientTable *t, const struct sockaddr_in *a) {
	int i;
	for (i = 0; i < t->count; i++) {
		if (t->list[i].addr == (unsigned long) a->sin_addr.s_addr && t->list[i].port == a->sin_port) {
			return 1;
		}
	}
	return 0;
}

void remember(ClientTable *t, const struct sockaddr_in *a) {
	t->list[t->next].addr = (unsigned long) a->sin_addr.s_addr;
	t->list[t->next].port = a->sin_port;
	t->next = (t->next + 1) % MAXCLIENTS;
	if (t->count < MAXCLIENTS) {
		t->count++;
	}
}

void get_host_name(const struct sockaddr_in *a, char *name, int size) {
	struct hostent *he = gethostbyaddr((const char *) &a->sin_addr, 4, AF_INET);
	if (he != NULL && he->h_name != NULL) {
		snprintf(name, size, "%s", he->h_name);
	} else {
		snprintf(name, size, "%s", inet_ntoa(a->sin_addr));
	}
}

void uppercase_vowels(char *s, int len) {
	int i;
	for (i = 0; i < len; i++) {
		switch (s[i]) {
		case 'a':
		case 'e':
		case 'i':
		case 'o':
		case 'u':
			s[i] = (char) (s[i] - 'a' + 'A');
			break;
		default:
			break;
		}
	}
}

int send_datagram(int sock, const struct sockaddr_in *to, const char *data, int len) {
	int sent = (int) sendto(sock, data, len, 0, (const struct sockaddr*) to, sizeof(*to));
	if (sent != len) {
		ErrorHandler("sendto() sent different number of bytes than expected\n");
		return -1;
	}
	return 0;
}

void HandleHello(int sock, const struct sockaddr_in *cad, const char *msg) {
	char name[BUFFERSIZE];
	get_host_name(cad, name, sizeof(name));
	printf("MSG ricevuto dal client con nomehost: %s (IP %s): \"%s\"\n", name, inet_ntoa(cad->sin_addr), msg);
	send_datagram(sock, cad, MSG_OK, (int) strlen(MSG_OK));
}

void HandleString(int sock, const struct sockaddr_in *cad, char *buf, int len) {
	printf("Stringa ricevuta dal client %s:%d: \"%s\"\n", inet_ntoa(cad->sin_addr), ntohs(cad->sin_port), buf);
	uppercase_vowels(buf, len);
	printf("Stringa inviata al client: \"%s\"\n", buf);
	send_datagram(sock, cad, buf, len);
}

int main(int argc, char *argv[]) {
	int port = PROTOPORT;
	int MySocket;
	struct sockaddr_in sad;
	ClientTable clients;
	char buf[BUFFERSIZE];

	setvbuf(stdout, NULL, _IONBF, 0);

	if (argc > 1) {
		port = atoi(argv[1]);
	}
	if (port <= 0 || port > 65535) {
		printf("bad port number %s\n", argc > 1 ? argv[1] : "");
		return EXIT_FAILURE;
	}

#if defined WIN32 || defined _WIN32
	WSADATA wsaData;
	int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		ErrorHandler("Error at WSAStartup()\n");
		return EXIT_FAILURE;
	}
#endif

	MySocket = (int) socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (MySocket < 0) {
		ErrorHandler("socket creation failed.\n");
		ClearWinSock();
		return EXIT_FAILURE;
	}

	memset(&sad, 0, sizeof(sad));
	sad.sin_family = AF_INET;
	sad.sin_port = htons(port);
	if (argc > 2) {
		sad.sin_addr.s_addr = inet_addr(argv[2]);
		if (sad.sin_addr.s_addr == INADDR_NONE) {
			printf("bad IP address %s\n", argv[2]);
			closesocket(MySocket);
			ClearWinSock();
			return EXIT_FAILURE;
		}
	} else {
		sad.sin_addr.s_addr = htonl(INADDR_ANY);
	}
	if (bind(MySocket, (struct sockaddr*) &sad, sizeof(sad)) < 0) {
		ErrorHandler("bind() failed.\n");
		closesocket(MySocket);
		ClearWinSock();
		return EXIT_FAILURE;
	}

	memset(&clients, 0, sizeof(clients));
	printf("Server UDP in ascolto sulla porta %d. Waiting for a datagram...\n", port);
	while (1) {
		struct sockaddr_in cad;
		sock_len_t clientLen = sizeof(cad);
		int len = (int) recvfrom(MySocket, buf, BUFFERSIZE - 1, 0, (struct sockaddr*) &cad, &clientLen);
		if (len < 0) {
			ErrorHandler("recvfrom() failed.\n");
			continue;
		}
		buf[len] = '\0';

		if (is_known(&clients, &cad)) {
			HandleString(MySocket, &cad, buf, len);
		} else {
			remember(&clients, &cad);
			HandleHello(MySocket, &cad, buf);
		}
	}

	closesocket(MySocket);
	ClearWinSock();
	return EXIT_SUCCESS;
}
