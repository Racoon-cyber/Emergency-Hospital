#ifndef RESOURCES_H
#define RESOURCES_H
#include "patient.h"
typedef struct
{
    int total_icu_beds;
    int allocated_icu_beds;

    int total_ventilators;
    int allocated_ventilators;

    int total_operation_theatres;
    int allocated_operation_theatres;

} HospitalResources;

void initialize_resources(HospitalResources *resources);
void display_resources(HospitalResources *resources);
int assign_resources(
    HospitalResources *resources,
    Patient patients[],
    int patient_count,
    Patient *patient,
    int icu_beds,
    int ventilators,
    int operation_theatres
);
void release_resources(
    HospitalResources *resources,
    Patient *patient,
    int icu_beds,
    int ventilators,
    int operation_theatres
);
void display_resource_requests(Patient patients[], int patient_count);
int check_safe_state(
    Patient patients[],
    int patient_count,
    HospitalResources *resources
);
void initialize_resource_semaphore(void);
void destroy_resource_semaphore(void);
#endif