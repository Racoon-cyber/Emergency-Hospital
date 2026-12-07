#include <stdio.h>
#include "process.h"

void update_patient_status(Patient *patient, int new_status)
{
    if (patient == NULL)
    {
        printf("Invalid patient!\n");
        return;
    }

    if (new_status < PATIENT_NEW ||
        new_status > PATIENT_TERMINATED)
    {
        printf("Invalid patient status!\n");
        return;
    }

    patient->patient_status = new_status;
}

const char *get_patient_status_name(int patient_status)
{
    switch (patient_status)
    {
        case PATIENT_NEW:
            return "New";

        case PATIENT_READY:
            return "Ready";

        case PATIENT_RUNNING:
            return "Running";

        case PATIENT_WAITING:
            return "Waiting";

        case PATIENT_TERMINATED:
            return "Terminated";

        default:
            return "Unknown";
    }
}