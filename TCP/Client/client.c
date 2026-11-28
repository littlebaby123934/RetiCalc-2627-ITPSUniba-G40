#include "clientTCP.h"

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

int read_line(char *buf, int size) {
	size_t len;
	if (fgets(buf, size, stdin) == NULL) {
		return -1;
	}
	len = strlen(buf);
	if (len > 0 && buf[len - 1] == '\n') {
		buf[len - 1] = '\0';
	} else {
		int c;
		while ((c = getchar()) != '\n' && c != EOF) {
		}
	}
	return 0;
}

int read_int(const char *prompt, long min, long max, long *value) {
	char line[BUFFERSIZE];
	while (1) {
		char *end;
		long v;
		printf("%s", prompt);
		if (read_line(line, sizeof(line)) < 0) {
			return -1;
		}
		errno = 0;
		v = strtol(line, &end, 10);
		while (isspace((unsigned char) *end)) {
			end++;
		}
		if (end != line && *end == '\0' && errno != ERANGE && v >= min && v <= max) {
			*value = v;
			return 0;
		}
		printf("Valore non valido: inserire un intero tra %ld e %ld.\n", min, max);
	}
}

int main(void) {
	char host[BUFFERSIZE];
	long port, n[3];
	int Csocket;
	struct sockaddr_in sad;
	char buf[BUFFERSIZE];
	int i;

	setvbuf(stdout, NULL, _IONBF, 0);

	printf("Inserisci l'IP (o il nome) dell'host del server: ");
	if (read_line(host, sizeof(host)) < 0 || host[0] == '\0') {
		ErrorHandler("Indirizzo del server non valido.\n");
		return EXIT_FAILURE;
	}
	if (read_int("Inserisci il numero di porta del server: ", 1, 65535, &port) < 0) {
		ErrorHandler("Numero di porta non valido.\n");
		return EXIT_FAILURE;
	}

#if defined WIN32 || defined _WIN32
	WSADATA wsaData;
	int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		ErrorHandler("error at WSAStartup\n");
		return EXIT_FAILURE;
	}
#endif

	Csocket = (int) socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (Csocket < 0) {
		ErrorHandler("socket creation failed.\n");
		ClearWinSock();
		return EXIT_FAILURE;
	}

	memset(&sad, 0, sizeof(sad));
	sad.sin_family = AF_INET;
	sad.sin_port = htons((unsigned short) port);
	sad.sin_addr.s_addr = inet_addr(host);
	if (sad.sin_addr.s_addr == INADDR_NONE) {
		struct hostent *he = gethostbyname(host);
		if (he == NULL || he->h_addrtype != AF_INET) {
			ErrorHandler("Impossibile risolvere l'indirizzo del server.\n");
			closesocket(Csocket);
			ClearWinSock();
			return EXIT_FAILURE;
		}
		memcpy(&sad.sin_addr, he->h_addr_list[0], sizeof(sad.sin_addr));
	}

	if (connect(Csocket, (struct sockaddr*) &sad, sizeof(sad)) < 0) {
		ErrorHandler("Failed to connect.\n");
		closesocket(Csocket);
		ClearWinSock();
		return EXIT_FAILURE;
	}

	if (recv_line(Csocket, buf, sizeof(buf)) < 0) {
		ErrorHandler("recv() failed or connection closed prematurely.\n");
		closesocket(Csocket);
		ClearWinSock();
		return EXIT_FAILURE;
	}
	printf("%s\n", buf);

	while (1) {
		for (i = 0; i < 3; i++) {
			char prompt[16];
			snprintf(prompt, sizeof(prompt), "n%d: ", i + 1);
			if (read_int(prompt, INT_MIN, INT_MAX, &n[i]) < 0) {
				printf("Fine dell'input: chiudo la connessione.\n");
				closesocket(Csocket);
				ClearWinSock();
				return EXIT_SUCCESS;
			}
		}
		snprintf(buf, sizeof(buf), "%ld %ld %ld", n[0], n[1], n[2]);
		if (send_line(Csocket, buf) < 0) {
			ErrorHandler("send() failed.\n");
			closesocket(Csocket);
			ClearWinSock();
			return EXIT_FAILURE;
		}

		if (recv_line(Csocket, buf, sizeof(buf)) < 0) {
			ErrorHandler("recv() failed or connection closed prematurely.\n");
			closesocket(Csocket);
			ClearWinSock();
			return EXIT_FAILURE;
		}
		printf("Ricevuto dal server: %s\n", buf);
		if (strcmp(buf, MSG_QUIT) == 0) {
			break;
		}
	}

	closesocket(Csocket);
	ClearWinSock();
	printf("Connessione chiusa.\n");
	return EXIT_SUCCESS;
}
