#ifndef DATA_TYPES_H
#define DATA_TYPES_H

#include <pthread.h>

#define MAX_PID_LEN       10
#define MAX_NAME_LEN      50
#define MAX_SPECIALTY_LEN 20
#define MAX_TEXT_LEN      200
#define MAX_SUBJECT_LEN   20
#define MAX_FIFO_LEN      40

typedef struct {
    int id;
    char pid[MAX_PID_LEN];
    char name[MAX_NAME_LEN];
    char specialty[MAX_SPECIALTY_LEN];
    int status;
} Doctor;

typedef struct {
    char pid[MAX_PID_LEN];
    char name[MAX_NAME_LEN];
} Client;

typedef struct {
    int id;
    Client *client;
    Doctor *doctor;
    int status;
    char specialty[MAX_SPECIALTY_LEN];
    int priority;
} Consultation;

typedef struct {
    char pid[MAX_PID_LEN];
    char sender;
    char fifo_sender[MAX_FIFO_LEN];
    char subject[MAX_SUBJECT_LEN];
    char text[MAX_TEXT_LEN];
} Message;

typedef struct {
    char name[20];
} Specialty;

typedef struct {
    char word[50];
} WordPair;

typedef struct {
    pthread_mutex_t *mutex;
    int id;
    char name[10];
    int fd;
    int active;
} ThreadData;

typedef struct {
    pthread_mutex_t *mutex;
    int active;
} ThreadDataFrequency;

#endif /* DATA_TYPES_H */
