
#include <stdio.h>
#include "patient.h"
#include "process.h"

void register_patient(Patient *patient, int new_patient_id)
{
    patient->patient_id = new_patient_id;

    printf("\n----- PATIENT REGISTRATION -----\n");

    printf("Enter patient name: ");
    scanf(" %49[^\n]", patient->patient_name);

    do
    {
        printf("Enter arrival time (0 or greater): ");
        scanf("%d", &patient->arrival_time);

        if (patient->arrival_time < 0)
        {
            printf("Invalid arrival time! Try again.\n");
        }

    } while (patient->arrival_time < 0);

    do
    {
        printf("Enter estimated treatment duration (greater than 0): ");
        scanf("%d", &patient->estimated_treatment_duration);

        if (patient->estimated_treatment_duration <= 0)
        {
            printf("Invalid duration! Try again.\n");
        }

    } while (patient->estimated_treatment_duration <= 0);

    patient->remaining_treatment_duration =
        patient->estimated_treatment_duration;

    do
    {
        printf("Enter treatment priority (1 = highest): ");
        scanf("%d", &patient->treatment_priority);

        if (patient->treatment_priority < 1 ||
            patient->treatment_priority > 3)
        {
            printf("Invalid priority! Enter 1, 2, or 3.\n");
        }

    } while (patient->treatment_priority < 1 ||
             patient->treatment_priority > 3);
    
    printf("\n----- MAXIMUM RESOURCE REQUIREMENTS -----\n");
    do
    {
        printf("Maximum ICU beds required: ");
        scanf("%d", &patient->max_icu_beds);

        if (patient->max_icu_beds < 0)
            printf("Invalid value! Enter 0 or greater.\n");

    } while (patient->max_icu_beds < 0);

    do
    {
        printf("Maximum ventilators required: ");
        scanf("%d", &patient->max_ventilators);

        if (patient->max_ventilators < 0)
            printf("Invalid value! Enter 0 or greater.\n");

    } while (patient->max_ventilators < 0);

    do
    {
        printf("Maximum operation theatres required: ");
        scanf("%d", &patient->max_operation_theatres);

        if (patient->max_operation_theatres < 0)
            printf("Invalid value! Enter 0 or greater.\n");

    } while (patient->max_operation_theatres < 0);

    patient->allocated_icu_beds = 0;
    patient->allocated_ventilators = 0;
    patient->allocated_operation_theatres = 0;

    patient->requested_icu_beds = 0;
    patient->requested_ventilators = 0;
    patient->requested_operation_theatres = 0;
    patient->resource_request_status = RESOURCE_REQUEST_NONE;

    patient->patient_status = PATIENT_NEW;

    printf("\nPatient registered successfully!");
    printf("\nPatient ID: %d\n", patient->patient_id);
}
