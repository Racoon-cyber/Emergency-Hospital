#ifndef DEADLOCK_H
#define DEADLOCK_H

#include "patient.h"
#include "resources.h"

void detect_deadlock(
    Patient patients[],
    int patient_count,
    HospitalResources *resources
);
void recover_deadlock(
    Patient patients[],
    int patient_count,
    HospitalResources *resources
);
#endif