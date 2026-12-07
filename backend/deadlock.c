#include <stdio.h>
#include "deadlock.h"
#include "process.h"
static int find_deadlocked_patients(
    Patient patients[],
    int patient_count,
    HospitalResources *resources,
    int deadlocked[]
)
{
    if (patient_count < 0 || patient_count > 100 ||
        resources == NULL)
        return 0;

    int work_icu = resources->total_icu_beds -
                   resources->allocated_icu_beds;

    int work_ventilators = resources->total_ventilators -
                           resources->allocated_ventilators;

    int work_theatres = resources->total_operation_theatres -
                        resources->allocated_operation_theatres;

    int finish[100] = {0};

    for (int i = 0; i < patient_count; i++)
    {
        deadlocked[i] = 0;

        if (patients[i].patient_status == PATIENT_TERMINATED ||
            (patients[i].allocated_icu_beds == 0 &&
             patients[i].allocated_ventilators == 0 &&
             patients[i].allocated_operation_theatres == 0))
        {
            finish[i] = 1;
        }
    }

    int progress;

    do
    {
        progress = 0;

        for (int i = 0; i < patient_count; i++)
        {
            if (finish[i])
                continue;

            int request_icu = 0;
            int request_ventilators = 0;
            int request_theatres = 0;

            if (patients[i].resource_request_status ==
                RESOURCE_REQUEST_WAITING)
            {
                request_icu = patients[i].requested_icu_beds;
                request_ventilators =
                    patients[i].requested_ventilators;
                request_theatres =
                    patients[i].requested_operation_theatres;
            }

            if (request_icu <= work_icu &&
                request_ventilators <= work_ventilators &&
                request_theatres <= work_theatres)
            {
                work_icu += patients[i].allocated_icu_beds;
                work_ventilators += patients[i].allocated_ventilators;
                work_theatres +=
                    patients[i].allocated_operation_theatres;

                finish[i] = 1;
                progress = 1;
            }
        }

    } while (progress);

    int deadlock_count = 0;

    for (int i = 0; i < patient_count; i++)
    {
        if (!finish[i])
        {
            deadlocked[i] = 1;
            deadlock_count++;
        }
    }

    return deadlock_count;
}
void detect_deadlock(
    Patient patients[],
    int patient_count,
    HospitalResources *resources
)
{
    int deadlocked[100] = {0};

    printf("\n===== DEADLOCK DETECTION =====\n");

    int deadlock_count = find_deadlocked_patients(
        patients,
        patient_count,
        resources,
        deadlocked
    );

    if (deadlock_count == 0)
    {
        printf("\nNo deadlock detected.\n");
        return;
    }

    printf("\nDeadlock detected!");
    printf("\nNumber of affected patients: %d\n", deadlock_count);

    for (int i = 0; i < patient_count; i++)
    {
        if (deadlocked[i])
        {
            printf("\nPatient ID: %d", patients[i].patient_id);
            printf("\nPatient Name: %s",
                   patients[i].patient_name);
            printf("\nTreatment Priority: %d",
                   patients[i].treatment_priority);
            printf("\nAllocated ICU beds: %d",
                   patients[i].allocated_icu_beds);
            printf("\nAllocated ventilators: %d",
                   patients[i].allocated_ventilators);
            printf("\nAllocated operation theatres: %d\n",
                   patients[i].allocated_operation_theatres);
        }
    }
}
void recover_deadlock(
    Patient patients[],
    int patient_count,
    HospitalResources *resources
)
{
    int deadlocked[100] = {0};

    printf("\n===== DEADLOCK RECOVERY =====\n");

    int deadlock_count = find_deadlocked_patients(
        patients,
        patient_count,
        resources,
        deadlocked
    );

    if (deadlock_count == 0)
    {
        printf("\nNo deadlock exists. Recovery is not required.\n");
        return;
    }

    // Select a patient with the lowest treatment priority.
    int victim_index = -1;

    for (int i = 0; i < patient_count; i++)
    {
        if (deadlocked[i] &&
            (patients[i].allocated_icu_beds > 0 ||
             patients[i].allocated_ventilators > 0 ||
             patients[i].allocated_operation_theatres > 0))
        {
            if (victim_index == -1 ||
                patients[i].treatment_priority >
                patients[victim_index].treatment_priority)
            {
                victim_index = i;
            }
        }
    }

    if (victim_index == -1)
    {
        printf("\nNo patient holding resources can be selected for recovery.\n");
        return;
    }

    Patient *victim = &patients[victim_index];

    printf("\nRecovery candidate selected:");
    printf("\nPatient ID: %d", victim->patient_id);
    printf("\nPatient Name: %s", victim->patient_name);
    printf("\nTreatment Priority: %d\n", victim->treatment_priority);

    // Release all resources held by the selected patient.
    release_resources(
        resources,
        victim,
        victim->allocated_icu_beds,
        victim->allocated_ventilators,
        victim->allocated_operation_theatres
    );

    // Keep the patient registered and waiting for resources.
    update_patient_status(victim, PATIENT_WAITING);

    printf("\nPatient moved to Patients Waiting for Resources.\n");
    printf("\nRecovery action completed.\n");

    printf("\nChecking hospital resource availability again...\n");
    display_resources(resources);
}