#ifndef PROCESS_H
#define PROCESS_H

#include "patient.h"

#define PATIENT_NEW 0
#define PATIENT_READY 1
#define PATIENT_RUNNING 2
#define PATIENT_WAITING 3
#define PATIENT_TERMINATED 4

void update_patient_status(Patient *patient, int new_status);
const char *get_patient_status_name(int patient_status);

#endif