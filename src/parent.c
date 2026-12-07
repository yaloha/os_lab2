#include <fcntl.h>
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "../include/common.h"


static void read_files(char *buf, size_t size, const char *str) {
    fprintf(stderr, "%s", str);
    if (fgets(buf, size, stdin) == NULL) {
        fprintf(stderr, "Error reading filename\n");
        exit(1);
    }
    buf[strcspn(buf, "\r\n")] = '\0';
    if (buf[0] == '\0') {
        fprintf(stderr, "Empty filename\n");
        exit(1);
    }
}

int main(int argc, char *argv[]) {

    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal");
        exit(1);
    }

    char file1[BUF_SIZE];
    char file2[BUF_SIZE];
    FILE *input_fp = NULL;

    if (argc == 4) {
        strncpy(file1, argv[1], sizeof(file1) - 1);
        file1[sizeof(file1) - 1] = '\0';

        strncpy(file2, argv[2], sizeof(file2) - 1);
        file2[sizeof(file2) - 1] = '\0';

        input_fp = fopen(argv[3], "r");
        if (input_fp == NULL) {
            perror("fopen");
            exit(1);
        }
    } else if (argc == 1) {
        read_files(file1, sizeof(file1), "enter 1st child file: ");
        read_files(file2, sizeof(file2), "enter 2nd child file: ");
        input_fp = stdin;
    } else {
        fprintf(stderr, "usage:\n  mode 1: %s <file1> <file2> <input-file>\n  mode 2: %s\n", argv[0], argv[0]);
        exit(1);
    }

    int pfds1[2], pfds2[2];

    Pipe(pfds1);
    int odd_w = pfds1[1];
    int odd_r = pfds1[0];

    Pipe(pfds2);
    int even_w = pfds2[1];
    int even_r = pfds2[0];

    pid_t pid1 = Fork();
    if (pid1 == 0) {
        Close(even_w);
        Close(even_r);
        Close(odd_w);
        Dup2(odd_r, 0);
        Close(odd_r);

        execlp("./child", "child", file1, (char *)NULL);
        perror("execlp");
        exit(1);
    }
    Close(odd_r);

    pid_t pid2 = Fork();
    if (pid2 == 0) {
        Close(odd_w);
        Close(even_w);
        Dup2(even_r, 0);
        Close(even_r);

        execlp("./child", "child", file2, (char *)NULL);
        perror("execlp");
        exit(1);
    }
    Close(even_r);

    char *line = NULL;
    size_t cap = 0;
    int cnt = 0;
    ssize_t nread;

    fprintf(stderr, "parent: %d -> child1=%d, child2=%d\n", getpid(), pid1, pid2);

    while ((nread = getline(&line, &cap, input_fp)) != -1) {
        ++cnt;
        if (cnt % 2 != 0) {
            Write(odd_w, line, (size_t)nread);
        } else {
            Write(even_w, line, (size_t)nread);
        }
    }
    free(line);

    if (ferror(input_fp)) {
        perror("fgets");
        exit(1);
    }

    if (input_fp != stdin) {
        fclose(input_fp);
    }

    Close(odd_w);
    Close(even_w);

    Waitforpid(pid1);
    Waitforpid(pid2);
    return 0;
}
