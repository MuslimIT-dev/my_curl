#include "my_curl.h"

// Returns host & path
void parse_url(const char *url, char *host, char *path) {
    const char *p = url;
    if (my_strncmp(url, "http://", 7) == 0) {
        p = url + 7;
    }

    const char *slash = my_strchr(p, '/');
    if (slash) {
        size_t host_len = slash - p;
        my_strncpy(host, p, host_len);
        host[host_len] = '\0';
        my_strcpy(path, slash);
    } else {
        my_strcpy(host, p);
        my_strcpy(path, "/");
    }
}
