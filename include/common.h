#ifndef COMMON_H
#define COMMON_H

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK_SYS(call)
do {
    if ((call) == -1) {
        fprintf(stderr, "[ERROR] %s:%d (%s): %s\n", __FILE__, __LINE__, #call, strerror(errno));                                   \
        exit(EXIT_FAILURE);
    }
    } while (0)

#define CHECK_ERR(call)
do {
    int err_code = (call);
    if (err_code != 0) {
        fprintf(stderr, "[ERROR] %s:%d (%s): %s\n", __FILE__, __LINE__, #call, strerror(err_code));
        exit(EXIT_FAILURE);
    }
} while (0)

#endif // COMMON_H
