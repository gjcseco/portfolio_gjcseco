#ifndef BALCAO_H
#define BALCAO_H

#include "data_types.h"

extern int max_clients;
extern int max_doctors;
extern Doctor *doctors;
extern Client *clients;
extern Consultation *consultations;
extern int total_doctors;
extern int total_clients;
extern int total_consultations;
extern int accumulated_doctors;
extern int accumulated_clients;
extern int doctor_presence_timeout;

void initialize_balcao(void);
void cleanup_balcao(void);
void add_doctor(const Doctor *doctor);
void add_client(const Client *client);
void add_consultation(const Client *client, const char *specialty, int priority);
int find_available_doctor(const char *specialty);
void assign_doctor_to_consultation(void);
void remove_client(int index);
void remove_doctor(int index);
void display_clients(const Specialty *specialties, int num_specialties);
void display_doctors(void);
void display_waiting_list(const Specialty *specialties, int num_specialties);

#endif /* BALCAO_H */
