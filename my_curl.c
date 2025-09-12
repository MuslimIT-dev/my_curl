#include "my_curl.h"

int my_curl(int ac, char **av) {
    if (ac != 2) {
        my_perror("Usage: http://host/path\n");
        return 1;
    }

    char host[256], path[512];
    parse_url(av[1], host, path);
    int sock = connect_to_host(host);
    send_request(sock, host, path);
    read_response(sock);
    close(sock);
    return 0;
}
