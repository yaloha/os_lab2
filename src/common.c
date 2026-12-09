#include "./include/common.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void Pipe(int pfds[2]) {
    if (pipe(pfds) == -1) {
        perror("pipe");
        exit(1);
    }
}

pid_t Fork(void) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }
    return pid;
}

void Dup2(int oldfd, int newfd) {
    if (dup2(oldfd, newfd) == -1) {
        perror("dup2");
        exit(1);
    }
}

void Close(int fd) {
    if (close(fd) == -1) {
        perror("close");
        exit(1);
    }
}

int Open(const char *pathname, int flags, mode_t mode) {
    int fd = open(pathname, flags, mode);
    if (fd == -1) {
        perror("open");
        exit(1);
    }
    return fd;
}

void Waitforpid(pid_t pid) {
    int status;
    if (waitpid(pid, &status, 0) == -1) {
        perror("waitpid");
        exit(1);
    }
    if (WIFEXITED(status)) {
        int code = WEXITSTATUS(status);
        if (code != 0) {
            fprintf(stderr, "child exited with non-zero status: %d\n", code);
            exit(1);
        }
    } else if (WIFSIGNALED(status)) {
        fprintf(stderr, "child killed with: %d\n", WTERMSIG(status));
        exit(1);
    }
}

void Write(int fd, const void *buf, size_t count) {
    const char *ptr = (const char *)buf;
    size_t total = 0;
    while (total < count) {
        ssize_t n = write(fd, ptr + total, count - total);
        if (n == -1) {
            if (errno == EINTR) continue;
            if (errno == EPIPE) {
                fprintf(stderr, "write failed (child process terminated)\n");
                exit(1);
            }
            perror("write");
            exit(1);
        }
        total += (size_t)n;
    }
}
ssize_t Read(int fd, void *buf, size_t count) {
    ssize_t n;
    while ((n = read(fd, buf, count)) == -1) {
        if (errno == EINTR) continue;
        perror("read");
        exit(1);
    }
    return n;
}