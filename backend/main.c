#include <stdio.h>
#include "patient.h"
#include "scheduling.h"
#include "process.h"
#include "resources.h"
#include "deadlock.h"

#define MAX_PATIENTS 100

int main()
{
    Patient patients[MAX_PATIENTS];
    HospitalResources hospital_resources;
    initialize_resources(&hospital_resources);
    initialize_resource_semaphore();

    int patient_count = 0;
    static int next_patient_id = 101;

    int choice;

    printf("====================================\n");
    printf("   EMERGENCY HOSPITAL MANAGEMENT\n");
    printf("====================================\n");

    do
    {
        printf("\n1. Register Patient");
        printf("\n2. Display Registered Patients");
        printf("\n3. Run FCFS Treatment Schedule");
        printf("\n4. Run SJF Treatment Schedule");
        printf("\n5. Run Priority-Based Treatment Schedule");
        printf("\n6. Run Round Robin Treatment Schedule");
        printf("\n7. Display Hospital Resource Availability");
        printf("\n8. Assign Resources to Patient");
        printf("\n9. Display Resource Request Tracking\n");
        printf("10. Detect Resource Deadlock\n");
        printf("11. Recover Resource Deadlock\n");
        printf("12. Exit\n");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:

                if (patient_count < MAX_PATIENTS)
                {
                    register_patient(
                        &patients[patient_count],
                        next_patient_id++
                    );

                    patient_count++;
                }
                else
                {
                    printf("\nPatient registration limit reached!");
                }

                break;

            case 2:

                if (patient_count == 0)
                {
                    printf("\nNo patients registered yet.\n");
                }
                else
                {
                    printf("\n===== REGISTERED PATIENTS =====\n");

                    for (int i = 0; i < patient_count; i++)
                    {
                        printf("\nPatient ID: %d",
                               patients[i].patient_id);

                        printf("\nPatient Name: %s",
                               patients[i].patient_name);

                        printf("\nArrival Time: %d",
                               patients[i].arrival_time);

                        printf("\nEstimated Treatment Duration: %d",
                               patients[i].estimated_treatment_duration);

                        printf("\nTreatment Priority: %d\n",
                               patients[i].treatment_priority);
                        printf("Treatment Status: %s\n",
                               get_patient_status_name(patients[i].patient_status));
                    }
                }

                break;
            case 3:

                if (patient_count == 0)
                {
                    printf("\nNo patients available for scheduling.\n");
                }
                else
                {
                    run_fcfs_schedule(patients, patient_count,&hospital_resources);
                }
 
                break;
            
            case 4:

                if (patient_count == 0)
                {
                    printf("\nNo patients available for scheduling.\n");
                }
                else
                {
                    run_sjf_schedule(patients, patient_count,&hospital_resources);
                }

                break;
            case 5:

                if (patient_count == 0)
                {
                    printf("\nNo patients available for scheduling.\n");
                }
                else
                {
                    run_priority_schedule(patients, patient_count,&hospital_resources);
                }

                break;
            
            case 6:

                if (patient_count == 0)
                {
                    printf("\nNo patients available for scheduling.\n");
                }
                else
                {
                    int time_quantum;
                    printf("\nEnter time quantum: ");
                    scanf("%d", &time_quantum);
                    if (time_quantum <= 0)
                    {
                        printf("\nInvalid time quantum!\n");
                    }
                    else
                    {
                        run_round_robin_schedule(patients, patient_count,time_quantum,&hospital_resources);
                    }
                }

                break;
            case 7:
                display_resources(&hospital_resources);
                break;

            case 8:
            {
                int search_id;
                int patient_index = -1;

                int icu_beds;
                int ventilators;
                int operation_theatres;

                printf("\nEnter Patient ID: ");
                scanf("%d", &search_id);

                // Find the patient
                for (int i = 0; i < patient_count; i++)
                {
                    if (patients[i].patient_id == search_id)
                    {
                        patient_index = i;
                        break;
                    }
                }

                if (patient_index == -1)
                {
                printf("\nPatient not found!\n");
                break;
                }

                printf("\nEnter ICU beds required: ");
                scanf("%d", &icu_beds);

                printf("Enter ventilators required: ");
                scanf("%d", &ventilators);

                printf("Enter operation theatres required: ");
                scanf("%d", &operation_theatres);

                assign_resources(&hospital_resources,patients,patient_count,&patients[patient_index],icu_beds,ventilators,operation_theatres);

                break;
            }
            case 9:
                display_resource_requests(patients, patient_count);
                break;
            case 10:

                detect_deadlock(patients,patient_count,&hospital_resources);
                break;
            case 11:
                recover_deadlock(patients,patient_count,&hospital_resources);
                break;
            case 12:

                destroy_resource_semaphore();

                printf("\nExiting Hospital Management System...\n");
                break;

            default:

                printf("\nInvalid choice! Try again.\n");
        }

    }while (choice != 12);

    return 0;
}
