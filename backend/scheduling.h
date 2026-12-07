
#ifndef SCHEDULING_H
#define SCHEDULING_H
#include "resources.h"
#include "patient.h"

void run_fcfs_schedule(
    Patient patients[],
    int patient_count,
    HospitalResources *resources
);

void run_sjf_schedule(
    Patient patients[],
    int patient_count,
    HospitalResources *resources
);

void run_priority_schedule(
    Patient patients[],
    int patient_count,
    HospitalResources *resources
);

void run_round_robin_schedule(
    Patient patients[],
    int patient_count,
    int time_quantum,
    HospitalResources *resources
);
#endif
