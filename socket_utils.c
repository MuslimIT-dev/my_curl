#include "my_curl.h"
#include <sys/socket.h>
#include <netdb.h>

// Connecting and returning socket
int connect_to_host(const char *host) {
    struct hostent *he = gethostbyname(host);
    if (!he) {
        write(2, "Could not resolve host: ", 24);
        write(2, host, my_strlen(host));
        write(2, "\n", 1);
        _exit(1);
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        my_perror("socket error");
        _exit(1);
    }

    struct sockaddr_in server;
    server.sin_family = AF_INET; // AF_INET — IPv4
    server.sin_port = htons(80); // port 80
    server.sin_addr = *(struct in_addr *)he->h_addr_list[0];
    for (size_t i = 0; i < sizeof(server.sin_zero); i++) {
        server.sin_zero[i] = 0;
    }

    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
        my_perror("connect error");
        close(sock);
        _exit(1);
    }
    return sock;
}

// sending GET-request
void send_request(int sock, const char *host, const char *path) {
    char req[1024];
    my_snprintf(req, sizeof(req), path, host);
    if (write(sock, req, my_strlen(req)) < 0) {
        my_perror("write");
        close(sock);
        _exit(1);
    }
}

// reading response and writing
void read_response(int sock) {
    char buf[BUF_SIZE + 1];
    ssize_t n;
    char *headers_end;
    int headers_parsed = 0;
    char headerbuf[BUF_SIZE * 4];
    size_t total = 0;

    while ((n = read(sock, buf, BUF_SIZE)) > 0) {
        if (!headers_parsed) {
            if (total + n >= sizeof(headerbuf)) n = sizeof(headerbuf) - total - 1;
            for (ssize_t i = 0; i < n; i++) {
                headerbuf[total + i] = buf[i];
            }
            total += n;
            headerbuf[total] = '\0';

            headers_end = my_strstr(headerbuf, "\r\n\r\n");
            if (!headers_end) continue;

            headers_parsed = 1;

            // Find end of first string (status)
            char *first_end = my_strstr(headerbuf, "\r\n");
            if (first_end) {
                // Is that httpstat.us?
                if (my_strstr(headerbuf, "httpstat.us")) {
                    // status printing
                    write(1, headerbuf, first_end - headerbuf);
                    write(1, "\n", 1);
                }
                // printing body
                char *body = headers_end + 4;
                write(1, body, total - (body - headerbuf));
            }
        } else {
            write(1, buf, n);
        }
    }
    if (n < 0) my_perror("read error");
}
