#include "my_curl.h"

int my_strncmp(const char *s1, const char *s2, ssize_t n){
    for(ssize_t i = 0; i < n; i++){
        if(s1[i] != s2[i]) return s1[i] - s2[i];
        if(s1[i] == '\0') return 0;
    }
    return 0;
}

int my_putstr(const char *s, int fd){
    size_t l = 0;
    while(s[l] != '\0') l++;

    ssize_t written = write(fd, s, l);
    if(written == -1 || (size_t)written != l){
        return -1;
    }

    written = write(fd, "\n", 1);
    if(written == -1) return -1;

    return 0;
}

size_t my_strlen(const char *s) {
    size_t i = 0;
    while (s[i]) i++;
    return i;
}

char *my_strcpy(char *dst, const char *src) {
    char *d = dst;
    while ((*d++ = *src++));
    return dst;
}

char *my_strncpy(char *dst, const char *src, size_t n) {
    size_t i;
    for (i = 0; i < n && src[i]; i++) dst[i] = src[i];
    for (; i < n; i++) dst[i] = '\0';
    return dst;
}

char *my_strchr(const char *s, int c) {
    while (*s) {
        if (*s == (char)c) return (char *)s;
        s++;
    }
    return c == '\0' ? (char *)s : NULL;
}

char *my_strstr(const char *haystack, const char *needle) {
    if (!*needle) return (char *)haystack;
    for (; *haystack; haystack++) {
        const char *h = haystack, *n = needle;
        while (*h && *n && *h == *n) { h++; n++; }
        if (!*n) return (char *)haystack;
    }
    return NULL;
}

int my_snprintf(char *buf, size_t size, const char *path, const char *host) {
    const char *fmt1 = "GET ";
    const char *fmt2 = " HTTP/1.1\r\nHost: ";
    const char *fmt3 = "\r\nConnection: close\r\n\r\n";
    size_t len = 0;

    const char *parts[] = {fmt1, path, fmt2, host, fmt3};
    for (int i = 0; i < 5; i++) {
        const char *p = parts[i];
        while (*p && len + 1 < size) buf[len++] = *p++;
    }
    if (len < size) buf[len] = '\0';
    return (int)len;
}

void my_perror(const char *msg) {
    write(2, msg, my_strlen(msg));
    write(2, "\n", 1);
}