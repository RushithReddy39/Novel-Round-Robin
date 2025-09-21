#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int process_id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int turnaround_time;
    int waiting_time;
} Process;

int compare(const void *a, const void *b) {
    const Process *process1 = (const Process *)a;
    const Process *process2 = (const Process *)b;
    return process1->burst_time - process2->burst_time;
}

void performRoundRobin(Process processes[], int num_processes) {
    int current_time = 0;
    int context_switch = 0;
    int total_turnaround_time = 0;
    int total_waiting_time = 0;
  
    qsort(processes, num_processes, sizeof(Process), compare);

    int median_index = num_processes / 2;
    int median;

    if (num_processes % 2 == 0) {
        median = (processes[median_index - 1].burst_time + processes[median_index].burst_time) / 2;
    } else {
        median = processes[median_index].burst_time;
    }

    int highest_burst_time = processes[num_processes - 1].burst_time;
    int optimal_time_quantum = (highest_burst_time + median) / 2;
  
    do {
        int completed = 1;
        int previous_process_id = -1;
        
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].remaining_time > 0) {
                completed = 0;
                
                if (previous_process_id != processes[i].process_id) {
                    context_switch++;
                    previous_process_id = processes[i].process_id;
                }
                
                int quantum = (processes[i].remaining_time <= optimal_time_quantum) ? processes[i].remaining_time : optimal_time_quantum;
                processes[i].remaining_time -= quantum;
                current_time += quantum;
                
                printf("Process %d executed for %d units.\n", processes[i].process_id, quantum);
                
                if (processes[i].remaining_time <= 0) {
                    processes[i].turnaround_time = current_time - processes[i].arrival_time;
                    processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
                    printf("Process %d completed.\n", processes[i].process_id);
                }
            }
        }
        
        if (completed)
            break;
    } while (1);
  
    printf("\nRound Robin Scheduling Summary\n");
    printf("Total Time Quantum: %d\n", optimal_time_quantum);
    printf("Total Context Switches: %d\n", context_switch);
  
    printf("\nProcess\tArrival Time\tBurst Time\tTurnaround Time\tWaiting Time\n");
    for (int i = 0; i < num_processes; i++) {
        total_turnaround_time += processes[i].turnaround_time;
        total_waiting_time += processes[i].waiting_time;
        printf("%d\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].process_id, processes[i].arrival_time, processes[i].burst_time, processes[i].turnaround_time, processes[i].waiting_time);
    }
  
    printf("\nAverage Turnaround Time: %.2f\n", (float)total_turnaround_time / num_processes);
    printf("Average Waiting Time: %.2f\n", (float)total_waiting_time / num_processes);
}

int main() {
    Process processes[100];
    int num_processes;
  
    printf("Enter the number of processes: ");
    scanf("%d", &num_processes);
  
    printf("Enter arrival time and burst time for each process:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("Process %d\n", i + 1);
        printf("Arrival Time: ");
        scanf("%d", &processes[i].arrival_time);
        printf("Burst Time: ");
        scanf("%d", &processes[i].burst_time);
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].turnaround_time = 0;
        processes[i].waiting_time = 0;
        processes[i].process_id = i + 1;  
        }
  
    printf("\nExecuting Scheduling with Optimal Time Quantum...\n");
    performRoundRobin(processes, num_processes);
  
    return 0;
}
