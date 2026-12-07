#include <stdio.h>
#include "resources.h"
#include <windows.h>

// Semaphore for hospital resource synchronization
static HANDLE resource_semaphore = NULL;

void initialize_resource_semaphore(void)
{
    resource_semaphore = CreateSemaphore(
        NULL,   // Default security attributes
        1,      // Initial count: available
        1,      // Maximum count: 1 (binary semaphore)
        NULL    // Unnamed semaphore
    );

    if (resource_semaphore == NULL)
    {
        printf("\nFailed to initialize resource semaphore!\n");
    }
    else
    {
        printf("\nResource synchronization initialized.\n");
    }
}

void destroy_resource_semaphore(void)
{
    if (resource_semaphore != NULL)
    {
        CloseHandle(resource_semaphore);
        resource_semaphore = NULL;
    }
}

void initialize_resources(HospitalResources *resources)
{
    // Set total hospital resources
    resources->total_icu_beds = 10;
    resources->total_ventilators = 5;
    resources->total_operation_theatres = 3;

    // Initially, no resources are allocated
    resources->allocated_icu_beds = 0;
    resources->allocated_ventilators = 0;
    resources->allocated_operation_theatres = 0;
}
void display_resources(HospitalResources *resources)
{
    printf("\n===== HOSPITAL RESOURCE AVAILABILITY =====\n");

    printf("\nICU Beds");
    printf("\nTotal: %d", resources->total_icu_beds);
    printf("\nAllocated: %d", resources->allocated_icu_beds);
    printf("\nAvailable: %d\n",
           resources->total_icu_beds - resources->allocated_icu_beds);

    printf("\nVentilators");
    printf("\nTotal: %d", resources->total_ventilators);
    printf("\nAllocated: %d", resources->allocated_ventilators);
    printf("\nAvailable: %d\n",
           resources->total_ventilators - resources->allocated_ventilators);

    printf("\nOperation Theatres");
    printf("\nTotal: %d", resources->total_operation_theatres);
    printf("\nAllocated: %d", resources->allocated_operation_theatres);
    printf("\nAvailable: %d\n",
           resources->total_operation_theatres -
           resources->allocated_operation_theatres);
}
int assign_resources(
    HospitalResources *resources,
    Patient patients[],
    int patient_count,
    Patient *patient,
    int icu_beds,
    int ventilators,
    int operation_theatres
)
{
       if (resource_semaphore == NULL ||
         WaitForSingleObject(resource_semaphore, INFINITE) != WAIT_OBJECT_0)
       {
             printf("\nUnable to access hospital resources!\n");
              return 0;
       }
    // Validate resource requests
    if (resources == NULL || patient == NULL ||
        icu_beds < 0 || ventilators < 0 ||
        operation_theatres < 0)
    {
        printf("\nInvalid resource request!\n");
        ReleaseSemaphore(resource_semaphore, 1, NULL);
        return 0;
    }

    // Store the patient's requested resources
    patient->requested_icu_beds = icu_beds;
    patient->requested_ventilators = ventilators;
    patient->requested_operation_theatres = operation_theatres;

    // Check maximum resource requirements
    if (patient->allocated_icu_beds + icu_beds >
            patient->max_icu_beds ||
        patient->allocated_ventilators + ventilators >
            patient->max_ventilators ||
        patient->allocated_operation_theatres + operation_theatres >
            patient->max_operation_theatres)
    {
        printf("\nRequest exceeds maximum resource requirements!\n");
        patient->resource_request_status = RESOURCE_REQUEST_WAITING;
        ReleaseSemaphore(resource_semaphore, 1, NULL);
        return 0;
    }

    // Check whether resources are available
    if (icu_beds > resources->total_icu_beds -
                   resources->allocated_icu_beds ||
        ventilators > resources->total_ventilators -
                      resources->allocated_ventilators ||
        operation_theatres > resources->total_operation_theatres -
                             resources->allocated_operation_theatres)
    {
        printf("\nResource assignment unsuccessful!");
        printf("\nNot enough resources available.\n");

        patient->resource_request_status = RESOURCE_REQUEST_WAITING;
        ReleaseSemaphore(resource_semaphore, 1, NULL);
        return 0;
    }

    // Temporarily allocate resources
    resources->allocated_icu_beds += icu_beds;
    resources->allocated_ventilators += ventilators;
    resources->allocated_operation_theatres += operation_theatres;

    patient->allocated_icu_beds += icu_beds;
    patient->allocated_ventilators += ventilators;
    patient->allocated_operation_theatres += operation_theatres;

    // Check system safety using Banker's Algorithm
    if (!check_safe_state(
        patients,
        patient_count,
        resources))
    {
        // Undo temporary allocation
        resources->allocated_icu_beds -= icu_beds;
        resources->allocated_ventilators -= ventilators;
        resources->allocated_operation_theatres -= operation_theatres;

        patient->allocated_icu_beds -= icu_beds;
        patient->allocated_ventilators -= ventilators;
        patient->allocated_operation_theatres -= operation_theatres;

        patient->resource_request_status = RESOURCE_REQUEST_WAITING;

        printf("\nRequest denied!");
        printf("\nGranting this request would create an unsafe state.\n");
       ReleaseSemaphore(resource_semaphore, 1, NULL);
        return 0;
    }

    patient->resource_request_status = RESOURCE_REQUEST_GRANTED;

    printf("\nResources assigned successfully!");
    printf("\nPatient ID: %d\n", patient->patient_id);
    ReleaseSemaphore(resource_semaphore, 1, NULL);
    return 1;
}
void release_resources(HospitalResources *resources,Patient *patient,int icu_beds,int ventilators,int operation_theatres)
{
       if (resource_semaphore == NULL ||
          WaitForSingleObject(resource_semaphore, INFINITE) != WAIT_OBJECT_0)
    {
        printf("\nUnable to access hospital resources!\n");
        return;
    }
    // Validate inputs
    if (resources == NULL || patient == NULL ||
        icu_beds < 0 || ventilators < 0 ||
        operation_theatres < 0)
    {
        printf("\nInvalid resource release request!\n");
        ReleaseSemaphore(resource_semaphore, 1, NULL);
        return;
    }

    // Check whether the patient owns the requested resources
    if (icu_beds > patient->allocated_icu_beds ||
        ventilators > patient->allocated_ventilators ||
        operation_theatres > patient->allocated_operation_theatres)
    {
        printf("\nResource release unsuccessful!");
        printf("\nPatient does not hold the requested resources.\n");
        ReleaseSemaphore(resource_semaphore, 1, NULL);
        return;
    }

    // Release resources from the patient
    patient->allocated_icu_beds -= icu_beds;
    patient->allocated_ventilators -= ventilators;
    patient->allocated_operation_theatres -= operation_theatres;

    // Update hospital resource inventory
    resources->allocated_icu_beds -= icu_beds;
    resources->allocated_ventilators -= ventilators;
    resources->allocated_operation_theatres -= operation_theatres;

    printf("\nResources released successfully!");
    printf("\nPatient ID: %d\n", patient->patient_id);
    ReleaseSemaphore(resource_semaphore, 1, NULL);
}
void display_resource_requests(Patient patients[], int patient_count)
{
    printf("\n===== RESOURCE REQUEST TRACKING =====\n");

    for (int i = 0; i < patient_count; i++)
    {
        printf("\nPatient ID: %d", patients[i].patient_id);
        printf("\nPatient Name: %s", patients[i].patient_name);

        printf("\nRequested ICU Beds: %d",
               patients[i].requested_icu_beds);

        printf("\nRequested Ventilators: %d",
               patients[i].requested_ventilators);

        printf("\nRequested Operation Theatres: %d",
               patients[i].requested_operation_theatres);

        printf("\nRequest Status: ");

        switch (patients[i].resource_request_status)
        {
            case RESOURCE_REQUEST_NONE:
                printf("No Request");
                break;

            case RESOURCE_REQUEST_GRANTED:
                printf("Granted");
                break;

            case RESOURCE_REQUEST_WAITING:
                printf("Waiting");
                break;

            default:
                printf("Unknown");
        }

        printf("\n-----------------------------\n");
    }
}
int check_safe_state(
    Patient patients[],
    int patient_count,
    HospitalResources *resources
)
{
    int work_icu = resources->total_icu_beds -
                   resources->allocated_icu_beds;

    int work_ventilators = resources->total_ventilators -
                           resources->allocated_ventilators;

    int work_theatres = resources->total_operation_theatres -
                        resources->allocated_operation_theatres;

    int finish[100] = {0};
    int safe_sequence[100];
    int safe_count = 0;

    // Check whether maximum claims are valid.
    for (int i = 0; i < patient_count; i++)
    {
        if (patients[i].max_icu_beds < patients[i].allocated_icu_beds ||
            patients[i].max_ventilators < patients[i].allocated_ventilators ||
            patients[i].max_operation_theatres <
                patients[i].allocated_operation_theatres)
        {
            printf("\nInvalid maximum resource claim for Patient %d.\n",
                   patients[i].patient_id);
            return 0;
        }

        if (patients[i].patient_status == PATIENT_TERMINATED)
        {
            finish[i] = 1;
        }
    }

    // Banker's Safety Algorithm
    int progress;

    do
    {
        progress = 0;

        for (int i = 0; i < patient_count; i++)
        {
            if (finish[i])
                continue;

            int need_icu =
                patients[i].max_icu_beds -
                patients[i].allocated_icu_beds;

            int need_ventilators =
                patients[i].max_ventilators -
                patients[i].allocated_ventilators;

            int need_theatres =
                patients[i].max_operation_theatres -
                patients[i].allocated_operation_theatres;

            if (need_icu <= work_icu &&
                need_ventilators <= work_ventilators &&
                need_theatres <= work_theatres)
            {
                work_icu += patients[i].allocated_icu_beds;
                work_ventilators += patients[i].allocated_ventilators;
                work_theatres +=
                    patients[i].allocated_operation_theatres;

                finish[i] = 1;
                safe_sequence[safe_count++] = i;

                progress = 1;
            }
        }

    } while (progress);

    // Check whether all patients can finish.
    for (int i = 0; i < patient_count; i++)
    {
        if (!finish[i])
        {
            printf("\nSystem is in an UNSAFE state.\n");
            return 0;
        }
    }

    printf("\nSystem is in a SAFE state.\n");
    printf("\nSafe Treatment Sequence:\n");

    for (int i = 0; i < safe_count; i++)
    {
        int index = safe_sequence[i];

        printf("Patient %d", patients[index].patient_id);

        if (i < safe_count - 1)
            printf(" -> ");
    }

    printf("\n");

    return 1;
}