#ifndef ERROR_H
#define ERROR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ERROR_FIFO_OPEN     "Error opening FIFO"
#define ERROR_FIFO_CREATE   "Error creating FIFO"
#define ERROR_FIFO_WRITE    "Error writing to FIFO"
#define ERROR_FIFO_READ     "Error reading from FIFO"
#define ERROR_MALLOC        "Memory allocation error"
#define ERROR_THREAD        "Thread creation error"
#define ERROR_SIGNAL        "Signal handling error"
#define ERROR_FILE_ACCESS   "File access error"

typedef enum {
    SUCCESS = 0,
    ERR_FIFO_OPEN = 1,
    ERR_FIFO_CREATE = 2,
    ERR_WRITE = 3,
    ERR_READ = 4,
    ERR_MALLOC = 5,
    ERR_THREAD = 6,
    ERR_SIGNAL = 7,
    ERR_FILE = 8,
    ERR_INVALID_ARG = 9
} ErrorCode;

void print_error(const char *context, const char *message);
void print_info(const char *context, const char *message);
void print_separator(void);

#endif /* ERROR_H */
