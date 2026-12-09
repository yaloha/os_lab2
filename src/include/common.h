#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>
#include <sys/types.h>

#define BUF_SIZE 4096

void Pipe(int pfds[2]);
pid_t Fork(void);
void Dup2(int oldfd, int newfd);
void Close(int fd);
int Open(const char *pathname, int flags, mode_t mode);
void Waitforpid(pid_t pid);
void Write(int fd, const void *buf, size_t count);
ssize_t Read(int fd, void *buf, size_t count);

#endif // COMMON_H