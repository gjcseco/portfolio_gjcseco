#include "../include/ipc_utils.h"
#include "../include/error.h"
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int fifo_create(const char *path)
{
    if (!path) return ERR_INVALID_ARG;

    if (access(path, F_OK) == 0) {
        print_error("FIFO", "FIFO already exists");
        return ERR_FIFO_CREATE;
    }

    if (mkfifo(path, FIFO_PERMISSIONS) == -1) {
        print_error("FIFO Create", "Failed to create FIFO");
        return ERR_FIFO_CREATE;
    }

    return SUCCESS;
}

int fifo_open_read(const char *path)
{
    if (!path) return -1;

    int fd = open(path, O_RDWR);
    if (fd == -1) {
        print_error("FIFO Open", "Failed to open FIFO for reading");
        return -1;
    }
    return fd;
}

int fifo_open_write(const char *path)
{
    if (!path) return -1;

    int fd = open(path, O_WRONLY);
    if (fd == -1) {
        print_error("FIFO Open", "Failed to open FIFO for writing");
        return -1;
    }
    return fd;
}

void fifo_close(int fd)
{
    if (fd >= 0) {
        close(fd);
    }
}

void fifo_delete(const char *path)
{
    if (!path) return;

    if (unlink(path) == 0) {
        printf("...(FIFO '%s' deleted)\n", path);
    } else {
        printf("...(FIFO '%s' not deleted)\n", path);
    }
}

int fifo_write_message(int fd, const Message *msg)
{
    if (fd < 0 || !msg) return ERR_INVALID_ARG;

    ssize_t n = write(fd, msg, sizeof(Message));
    if (n == -1) {
        print_error("FIFO Write", ERROR_FIFO_WRITE);
        return ERR_WRITE;
    }
    return SUCCESS;
}

int fifo_read_message(int fd, Message *msg)
{
    if (fd < 0 || !msg) return ERR_INVALID_ARG;

    ssize_t n = read(fd, msg, sizeof(Message));
    if (n == -1) {
        print_error("FIFO Read", ERROR_FIFO_READ);
        return ERR_READ;
    }
    return (n == sizeof(Message)) ? SUCCESS : ERR_READ;
}

int fifo_write_client(int fd, const Client *client)
{
    if (fd < 0 || !client) return ERR_INVALID_ARG;

    ssize_t n = write(fd, client, sizeof(Client));
    if (n == -1) {
        print_error("FIFO Write", ERROR_FIFO_WRITE);
        return ERR_WRITE;
    }
    return SUCCESS;
}

int fifo_read_client(int fd, Client *client)
{
    if (fd < 0 || !client) return ERR_INVALID_ARG;

    ssize_t n = read(fd, client, sizeof(Client));
    if (n == -1) {
        print_error("FIFO Read", ERROR_FIFO_READ);
        return ERR_READ;
    }
    return (n == sizeof(Client)) ? SUCCESS : ERR_READ;
}

int fifo_write_doctor(int fd, const Doctor *doctor)
{
    if (fd < 0 || !doctor) return ERR_INVALID_ARG;

    ssize_t n = write(fd, doctor, sizeof(Doctor));
    if (n == -1) {
        print_error("FIFO Write", ERROR_FIFO_WRITE);
        return ERR_WRITE;
    }
    return SUCCESS;
}

int fifo_read_doctor(int fd, Doctor *doctor)
{
    if (fd < 0 || !doctor) return ERR_INVALID_ARG;

    ssize_t n = read(fd, doctor, sizeof(Doctor));
    if (n == -1) {
        print_error("FIFO Read", ERROR_FIFO_READ);
        return ERR_READ;
    }
    return (n == sizeof(Doctor)) ? SUCCESS : ERR_READ;
}
