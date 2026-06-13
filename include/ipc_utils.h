#ifndef IPC_UTILS_H
#define IPC_UTILS_H

#include "data_types.h"

int fifo_create(const char *path);
int fifo_open_read(const char *path);
int fifo_open_write(const char *path);
void fifo_close(int fd);
void fifo_delete(const char *path);

int fifo_write_message(int fd, const Message *msg);
int fifo_read_message(int fd, Message *msg);
int fifo_write_client(int fd, const Client *client);
int fifo_read_client(int fd, Client *client);
int fifo_write_doctor(int fd, const Doctor *doctor);
int fifo_read_doctor(int fd, Doctor *doctor);

#endif /* IPC_UTILS_H */
