#include "clientUDP.h"

void ErrorHandler(const char *errorMessage) {
	fprintf(stderr, "%s", errorMessage);
}

void ClearWinSock(void) {
#if defined WIN32 || defined _WIN32
	WSACleanup();
#endif
}

int read_line(char *buf, int size) {
	size_t len;
	if (fgets(buf, size, stdin) == NULL) {
		return -1;
	}
	len = strlen(buf);
	if (len > 0 && buf[len - 1] == '\n') {
		buf[--len] = '\0';
	} else {
		int c;
		while ((c = getchar()) != '\n' && c != EOF) {
		}
	}
	if (len > 0 && buf[len - 1] == '\r') {
		buf[len - 1] = '\0';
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

int resolve_host(const char *host, struct in_addr *addr) {
	struct hostent *he;
	addr->s_addr = inet_addr(host);
	if (addr->s_addr != INADDR_NONE) {
		return 0;
	}
	he = gethostbyname(host);
	if (he == NULL || he->h_addrtype != AF_INET) {
		return -1;
	}
	memcpy(addr, he->h_addr_list[0], sizeof(*addr));
	return 0;
}

int send_datagram(int sock, const struct sockaddr_in *to, const char *data, int len) {
	int sent = (int) sendto(sock, data, len, 0, (const struct sockaddr*) to, sizeof(*to));
	if (sent != len) {
		ErrorHandler("sendto() sent different number of bytes than expected\n");
		return -1;
	}
	return 0;
}

int recv_datagram(int sock, const struct sockaddr_in *server, char *buf, int size) {
	struct sockaddr_in from;
	sock_len_t fromSize = sizeof(from);
	int len = (int) recvfrom(sock, buf, size - 1, 0, (struct sockaddr*) &from, &fromSize);
	if (len < 0) {
		ErrorHandler("recvfrom() failed.\n");
		return -1;
	}
	if (from.sin_addr.s_addr != server->sin_addr.s_addr || from.sin_port != server->sin_port) {
		ErrorHandler("Error: received a packet from unknown source.\n");
		return -1;
	}
	buf[len] = '\0';
	return len;
}

int main(void) {
	char host[BUFFERSIZE];
	long port;
	int Csocket;
	struct sockaddr_in sad;
	char buf[BUFFERSIZE];

	setvbuf(stdout, NULL, _IONBF, 0);

	printf("Inserisci il nome dell'host del server: ");
	if (read_line(host, sizeof(host)) < 0 || host[0] == '\0') {
		ErrorHandler("Nome dell'host non valido.\n");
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

	Csocket = (int) socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (Csocket < 0) {
		ErrorHandler("socket creation failed.\n");
		ClearWinSock();
		return EXIT_FAILURE;
	}

	memset(&sad, 0, sizeof(sad));
	sad.sin_family = AF_INET;
	sad.sin_port = htons((unsigned short) port);
	if (resolve_host(host, &sad.sin_addr) < 0) {
		ErrorHandler("Impossibile risolvere l'indirizzo del server.\n");
		closesocket(Csocket);
		ClearWinSock();
		return EXIT_FAILURE;
	}

	if (send_datagram(Csocket, &sad, MSG_HELLO, (int) strlen(MSG_HELLO)) < 0) {
		closesocket(Csocket);
		ClearWinSock();
		return EXIT_FAILURE;
	}
	if (recv_datagram(Csocket, &sad, buf, sizeof(buf)) < 0) {
		closesocket(Csocket);
		ClearWinSock();
		return EXIT_FAILURE;
	}
	printf("Ricevuto dal server: %s\n", buf);

	while (1) {
		int len;
		printf("Inserisci una stringa alfanumerica (stringa vuota per terminare): ");
		if (read_line(buf, sizeof(buf)) < 0 || buf[0] == '\0') {
			break;
		}
		len = (int) strlen(buf);
		if (send_datagram(Csocket, &sad, buf, len) < 0) {
			closesocket(Csocket);
			ClearWinSock();
			return EXIT_FAILURE;
		}
		if (recv_datagram(Csocket, &sad, buf, sizeof(buf)) < 0) {
			closesocket(Csocket);
			ClearWinSock();
			return EXIT_FAILURE;
		}
		printf("Stringa con le vocali maiuscole ricevuta dal server: %s\n", buf);
	}

	closesocket(Csocket);
	ClearWinSock();
	printf("Client terminato.\n");
	return EXIT_SUCCESS;
}
