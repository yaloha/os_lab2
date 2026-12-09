#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "./include/common.h"

void reverse_line(char *s) {
    size_t len = strlen(s);

    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        len--;
    }

    for (size_t i = 0; i < len / 2; i++) {
        char t = s[i];
        s[i] = s[len - 1 - i];
        s[len - 1 - i] = t;
    }
}

int main(int argc, char *argv[]) {
    pid_t ppid = getppid();
    if (argc != 2) {
        fprintf(stderr, "usage: %s <new-file>\n", argv[0]);
        exit(1);
    }

    int f = Open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    char *line = NULL;
    size_t cap = 0;
    int cnt = 0;
    ssize_t nread;

    while ((nread = getline(&line, &cap, stdin)) != -1) {
        ++cnt;
        reverse_line(line);
        Write(f, line, nread);
    }
    if (ferror(stdin)) {
        perror("stdin");
        exit(1);
    }
    free(line);

    fprintf(stderr, "child: pid=%d, lines=%d -> parent=%d\n", getpid(), cnt, ppid);

    Close(f);
    Close(0);
    return 0;
}