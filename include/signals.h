#ifndef SIGNALS_H
#define SIGNALS_H

#include <signal.h>

typedef void (*signal_handler_t)(int, siginfo_t *, void *);

int setup_signal_handler(int sig, signal_handler_t handler);
int send_signal(pid_t pid, int sig, int value);
void setup_default_handlers(signal_handler_t handler);

#endif /* SIGNALS_H */
