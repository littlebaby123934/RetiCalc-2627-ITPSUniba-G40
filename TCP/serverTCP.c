#include "serverTCP.h"

void ErrorHandler(const char *errorMessage) {
	fprintf(stderr, "%s", errorMessage);
}

void ClearWinSock(void) {
#if defined WIN32 || defined _WIN32
	WSACleanup();
#endif
}

int send_line(int sock, const char *text) {
	char buf[BUFFERSIZE];
	int len = snprintf(buf, sizeof(buf), "%s\n", text);
	int sent = 0;
	if (len <= 0 || len >= (int) sizeof(buf)) {
		return -1;
	}
	while (sent < len) {
		int n = send(sock, buf + sent, len - sent, 0);
		if (n <= 0) {
			return -1;
		}
		sent += n;
	}
	return 0;
}

int recv_line(int sock, char *buf, int size) {
	int total = 0;
	while (1) {
		char c;
		int n = recv(sock, &c, 1, 0);
		if (n <= 0) {
			return -1;
		}
		if (c == '\n') {
			buf[total] = '\0';
			return total;
		}
		if (c == '\r') {
			continue;
		}
		if (total >= size - 1) {
			return -1;
		}
		buf[total++] = c;
	}
}

int parse_three_ints(const char *s, int *n1, int *n2, int *n3) {
	long v[3];
	int i;
	for (i = 0; i < 3; i++) {
		char *end;
		errno = 0;
		v[i] = strtol(s, &end, 10);
		if (end == s || errno == ERANGE || v[i] < INT_MIN || v[i] > INT_MAX) {
			return -1;
		}
		s = end;
	}
	while (isspace((unsigned char) *s)) {
		s++;
	}
	if (*s != '\0') {
		return -1;
	}
	*n1 = (int) v[0];
	*n2 = (int) v[1];
	*n3 = (int) v[2];
	return 0;
}

void HandleTCPClient(int clientSocket) {
	char buf[BUFFERSIZE];

	if (send_line(clientSocket, MSG_CONNECTED) < 0) {
		ErrorHandler("send() failed.\n");
		return;
	}

	while (1) {
		int n1, n2, n3;
		long long res;

		if (recv_line(clientSocket, buf, sizeof(buf)) < 0) {
			printf("Il client ha chiuso la connessione (o ha inviato dati non validi).\n");
			return;
		}
		if (parse_three_ints(buf, &n1, &n2, &n3) < 0) {
			printf("Messaggio non valido dal client: \"%s\". Chiudo la connessione.\n", buf);
			return;
		}

		res = (long long) n1 + n2 - n3;
		printf("la somma di %d+%d-%d=%lld\n", n1, n2, n3, res);

		if (res == QUIT_VALUE) {
			if (send_line(clientSocket, MSG_QUIT) < 0) {
				ErrorHandler("send() failed.\n");
			}
			printf("res = %d: inviato QUIT, chiudo la connessione con il client.\n", QUIT_VALUE);
			return;
		}
		snprintf(buf, sizeof(buf), "%lld", res);
		if (send_line(clientSocket, buf) < 0) {
			ErrorHandler("send() failed.\n");
			return;
		}
	}
}

int main(int argc, char *argv[]) {
	int port = PROTOPORT;
	int MySocket;
	struct sockaddr_in sad;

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

	MySocket = (int) socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (MySocket < 0) {
		ErrorHandler("socket creation failed.\n");
		ClearWinSock();
		return EXIT_FAILURE;
	}

#if !defined WIN32 && !defined _WIN32
	{
		int yes = 1;
		setsockopt(MySocket, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
	}
#endif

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

	if (listen(MySocket, QLEN) < 0) {
		ErrorHandler("listen() failed.\n");
		closesocket(MySocket);
		ClearWinSock();
		return EXIT_FAILURE;
	}

	printf("Server in ascolto sulla porta %d. Waiting for a client to connect...\n", port);
	while (1) {
		struct sockaddr_in cad;
		int clientSocket;
		sock_len_t clientLen = sizeof(cad);

		clientSocket = (int) accept(MySocket, (struct sockaddr*) &cad, &clientLen);
		if (clientSocket < 0) {
			ErrorHandler("accept() failed.\n");
			continue;
		}

		printf("connesso con il client il cui nome IP: %s\n", inet_ntoa(cad.sin_addr));

		HandleTCPClient(clientSocket);

		closesocket(clientSocket);
		printf("Connessione chiusa. Waiting for a client to connect...\n");
	}

	closesocket(MySocket);
	ClearWinSock();
	return EXIT_SUCCESS;
}
