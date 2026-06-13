#include "../include/signals.h"
#include "../include/error.h"
#include <string.h>

int setup_signal_handler(int sig, signal_handler_t handler)
{
    if (!handler) return ERR_SIGNAL;

    struct sigaction act;
    memset(&act, 0, sizeof(act));

    act.sa_sigaction = handler;
    act.sa_flags = SA_SIGINFO;

    if (sigaction(sig, &act, NULL) == -1) {
        print_error("Signals", "Failed to setup signal handler");
        return ERR_SIGNAL;
    }

    return SUCCESS;
}

int send_signal(pid_t pid, int sig, int value)
{
    union sigval val;
    val.sival_int = value;

    if (sigqueue(pid, sig, val) == -1) {
        return ERR_SIGNAL;
    }

    return SUCCESS;
}

void setup_default_handlers(signal_handler_t handler)
{
    if (!handler) return;

    setup_signal_handler(SIGUSR1, handler);
    setup_signal_handler(SIGUSR2, handler);
    setup_signal_handler(SIGINT, handler);
}
