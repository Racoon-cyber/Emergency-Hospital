
#include <stdio.h>
#include "scheduling.h"
#include "process.h"

void run_fcfs_schedule(Patient patients[],int patient_count,HospitalResources *resources)
{
    int order[100];
    int completion_time = 0;

    // Copy patient indexes
    for (int i = 0; i < patient_count; i++)
    {
        order[i] = i;
    }

    // Sort patients by arrival time
    for (int i = 0; i < patient_count - 1; i++)
    {
        for (int j = 0; j < patient_count - i - 1; j++)
        {
            if (patients[order[j]].arrival_time >
                patients[order[j + 1]].arrival_time)
            {
                int temp = order[j];
                order[j] = order[j + 1];
                order[j + 1] = temp;
            }
        }
    }

    printf("\n===== FCFS TREATMENT SCHEDULE =====\n");

    for (int i = 0; i < patient_count; i++)
    {
        int index = order[i];
        // Mark arrived patients as Ready
        for (int j = 0; j < patient_count; j++)
        {
            if (patients[j].arrival_time <= completion_time &&
              patients[j].patient_status == PATIENT_NEW)
            {
                update_patient_status(&patients[j], PATIENT_READY);
            }
        }

        if (completion_time < patients[index].arrival_time)
        {
            completion_time = patients[index].arrival_time;
        }
        update_patient_status(&patients[index], PATIENT_RUNNING);

        completion_time +=patients[index].estimated_treatment_duration;
        // Mark treatment as completed
        update_patient_status(&patients[index], PATIENT_TERMINATED);
        // Automatically release the patient's resources
        release_resources(resources,&patients[index],patients[index].allocated_icu_beds,
            patients[index].allocated_ventilators,patients[index].allocated_operation_theatres);

        printf("\nPatient ID: %d",
               patients[index].patient_id);

        printf("\nPatient Name: %s",
               patients[index].patient_name);

        printf("\nProcessing Starts: %d",
               completion_time -
               patients[index].estimated_treatment_duration);

        printf("\nProcessing Completes: %d\n",
               completion_time);
    }
}

void run_sjf_schedule(Patient patients[],int patient_count,HospitalResources *resources)
{
    int completed[100] = {0};
    int current_time = 0;

    printf("\n===== SJF TREATMENT SCHEDULE =====\n");

    for (int count = 0; count < patient_count; count++)
    {
        int shortest_index = -1;

        // Find the shortest available treatment
        for (int i = 0; i < patient_count; i++)
        {
            if (completed[i] == 0 &&
                patients[i].arrival_time <= current_time)
            {
                if (shortest_index == -1 ||
                    patients[i].estimated_treatment_duration <
                    patients[shortest_index].estimated_treatment_duration)
                {
                    shortest_index = i;
                }
            }
        }

        // If no patient has arrived, move time forward
        if (shortest_index == -1)
        {
            int earliest_index = -1;

            for (int i = 0; i < patient_count; i++)
            {
                if (completed[i] == 0)
                {
                    if (earliest_index == -1 ||
                        patients[i].arrival_time <
                        patients[earliest_index].arrival_time)
                    {
                        earliest_index = i;
                    }
                }
            }

            current_time = patients[earliest_index].arrival_time;
            count--;
            continue;
        }
        // Mark arrived patients as Ready
        for (int j = 0; j < patient_count; j++)
        {
            if (completed[j] == 0 &&
             patients[j].arrival_time <= current_time)
            {
                update_patient_status(&patients[j], PATIENT_READY);
            }
        }

        // Mark selected patient as Running
        update_patient_status(&patients[shortest_index],PATIENT_RUNNING);
        int start_time = current_time;

        current_time +=
            patients[shortest_index].estimated_treatment_duration;

        printf("\nPatient ID: %d",
               patients[shortest_index].patient_id);

        printf("\nPatient Name: %s",
               patients[shortest_index].patient_name);

        printf("\nProcessing Starts: %d", start_time);

        printf("\nProcessing Completes: %d\n", current_time);

        completed[shortest_index] = 1;
        // Mark treatment as completed
        update_patient_status(&patients[shortest_index],PATIENT_TERMINATED);
        // Automatically release the patient's resources
        release_resources(resources,&patients[shortest_index],patients[shortest_index].allocated_icu_beds,
            patients[shortest_index].allocated_ventilators,patients[shortest_index].allocated_operation_theatres);
    }
}

void run_priority_schedule(Patient patients[], int patient_count,HospitalResources *resources)
{
    int completed[100] = {0};
    int current_time = 0;

    printf("\n===== PRIORITY-BASED TREATMENT SCHEDULE =====\n");

    for (int count = 0; count < patient_count; count++)
    {
        int highest_priority_index = -1;

        // Find the highest-priority patient who has arrived
        for (int i = 0; i < patient_count; i++)
        {
            if (completed[i] == 0 &&
                patients[i].arrival_time <= current_time)
            {
                if (highest_priority_index == -1 ||
                    patients[i].treatment_priority <
                    patients[highest_priority_index].treatment_priority)
                {
                    highest_priority_index = i;
                }
            }
        }

        // If no patient has arrived, move time forward
        if (highest_priority_index == -1)
        {
            int earliest_index = -1;

            for (int i = 0; i < patient_count; i++)
            {
                if (completed[i] == 0)
                {
                    if (earliest_index == -1 ||
                        patients[i].arrival_time <
                        patients[earliest_index].arrival_time)
                    {
                        earliest_index = i;
                    }
                }
            }

            current_time = patients[earliest_index].arrival_time;
            count--;
            continue;
        }
                // Mark arrived patients as Ready
        for (int j = 0; j < patient_count; j++)
        {
            if (completed[j] == 0 &&
                patients[j].arrival_time <= current_time)
            {
                update_patient_status(&patients[j], PATIENT_READY);
            }
        }
                // Mark selected patient as Running
        update_patient_status(&patients[highest_priority_index],PATIENT_RUNNING);
        int start_time = current_time;

        current_time +=
            patients[highest_priority_index].estimated_treatment_duration;

        printf("\nPatient ID: %d",
               patients[highest_priority_index].patient_id);

        printf("\nPatient Name: %s",
               patients[highest_priority_index].patient_name);

        printf("\nProcessing Starts: %d", start_time);

        printf("\nProcessing Completes: %d\n", current_time);

        completed[highest_priority_index] = 1;
        // Mark treatment as completed
        update_patient_status(&patients[highest_priority_index],PATIENT_TERMINATED);
        // Automatically release the patient's resources
        release_resources(resources,&patients[highest_priority_index],patients[highest_priority_index].allocated_icu_beds,
           patients[highest_priority_index].allocated_ventilators,patients[highest_priority_index].allocated_operation_theatres);
    }
}

void run_round_robin_schedule(Patient patients[],int patient_count,int time_quantum,HospitalResources *resources)
{
    int queue[100];
    int arrival_order[100];
    int remaining[100];

    int front = 0;
    int rear = 0;
    int queue_count = 0;

    int current_time = 0;
    int next_patient = 0;
    int completed_count = 0;

    // Prepare patient indexes and treatment durations
    for (int i = 0; i < patient_count; i++)
    {
        arrival_order[i] = i;

        remaining[i] =
            patients[i].estimated_treatment_duration;
    }

    // Sort patients by arrival time
    for (int i = 0; i < patient_count - 1; i++)
    {
        for (int j = 0; j < patient_count - i - 1; j++)
        {
            if (patients[arrival_order[j]].arrival_time >
                patients[arrival_order[j + 1]].arrival_time)
            {
                int temp = arrival_order[j];
                arrival_order[j] = arrival_order[j + 1];
                arrival_order[j + 1] = temp;
            }
        }
    }

    printf("\n===== ROUND ROBIN TREATMENT SCHEDULE =====\n");

    while (completed_count < patient_count)
    {
        // Add patients who have arrived
        while (next_patient < patient_count &&
               patients[arrival_order[next_patient]].arrival_time
               <= current_time)
        {
            queue[rear] = arrival_order[next_patient];

            rear = (rear + 1) % 100;
            queue_count++;
            update_patient_status(&patients[arrival_order[next_patient]],PATIENT_READY);
            next_patient++;
        }

        // If the queue is empty, move to the next arrival
        if (queue_count == 0)
        {
            current_time =
                patients[arrival_order[next_patient]].arrival_time;

            continue;
        }

        // Select the next patient
        int index = queue[front];

        front = (front + 1) % 100;
        queue_count--;
        // Mark selected patient as Running
        update_patient_status(&patients[index], PATIENT_RUNNING);
        
        int start_time = current_time;
        int treatment_time;

        if (remaining[index] > time_quantum)
        {
            treatment_time = time_quantum;
        }
        else
        {
            treatment_time = remaining[index];
        }

        current_time += treatment_time;
        remaining[index] -= treatment_time;

        printf("\nPatient: %s",
               patients[index].patient_name);

        printf("\nPatient ID: %d",
               patients[index].patient_id);

        printf("\nProcessing Starts: %d", start_time);

        printf("\nProcessing Ends: %d\n", current_time);

        // Add newly arrived patients before re-adding this patient
        while (next_patient < patient_count &&
               patients[arrival_order[next_patient]].arrival_time
               <= current_time)
        {
            queue[rear] = arrival_order[next_patient];

            rear = (rear + 1) % 100;
            queue_count++;
            update_patient_status(&patients[arrival_order[next_patient]],PATIENT_READY);
            next_patient++;
        }

        if (remaining[index] == 0) 
        {
            completed_count++;
            update_patient_status(&patients[index], PATIENT_TERMINATED);
            // Automatically release resources after treatment completion
            release_resources(resources,&patients[index],patients[index].allocated_icu_beds,
               patients[index].allocated_ventilators,patients[index].allocated_operation_theatres);
            printf("Treatment completed.\n");
        }
        else
        {
            // Mark unfinished patient as Ready
            update_patient_status(&patients[index], PATIENT_READY);

            // Return unfinished patient to the back of the queue
            queue[rear] = index;

            rear = (rear + 1) % 100;
            queue_count++;

            printf("Remaining treatment duration: %d\n",remaining[index]);
        }
    }
}