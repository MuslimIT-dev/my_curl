#ifndef MY_CURL_H
#define MY_CURL_H

#include <unistd.h>

#define BUF_SIZE 4096

// my_curl.c
int my_curl(int ac, char** av);

// parser.c
void parse_url(const char *url, char *host, char *path);

// socket_utils.c
int connect_to_host(const char *host);
void send_request(int sock, const char *host, const char *path);
void read_response(int sock);

// utils.c
int my_strncmp(const char *s1, const char *s2, ssize_t n);
int my_putstr(const char *s, int fd);
size_t my_strlen(const char *s);
char *my_strcpy(char *dst, const char *src);
char *my_strncpy(char *dst, const char *src, size_t n);
char *my_strchr(const char *s, int c);
char *my_strstr(const char *haystack, const char *needle);
int my_snprintf(char *buf, size_t size, const char *path, const char *host);
void my_perror(const char *msg);

#endif