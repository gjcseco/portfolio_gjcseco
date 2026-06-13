#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/select.h>
#include <pthread.h>
#include <ctype.h>

#include "data_types.h"
#include "ipc.h"
#include "error.h"

#define NUM_THREADS 3
#define MAX_CLIENTS 50
#define MAX_DOCTORS 50
#define MAX_CONSULTATIONS 50
#define NUM_SPECIALTIES 5
#define WAIT_LIST_DISPLAY_LIMIT 5
#define DOCTOR_PRESENCE_TIMEOUT 25
#define MIN_FREQUENCY 5

typedef enum {
    MSG_SYMPTOMS = 1,
    MSG_CONSULTATION_END = 2,
    MSG_ABANDONMENT = 3
} MessageType;

typedef enum {
    DOCTOR_IDLE = 0,
    DOCTOR_CONSULTING = 1
} DoctorStatus;

typedef enum {
    CLIENT_TRIAGING = 1,
    CLIENT_WAITING = 2,
    CLIENT_CONSULTING = 3,
    CLIENT_FINISHED = 4
} ClientStatus;

#endif /* COMMON_H */
