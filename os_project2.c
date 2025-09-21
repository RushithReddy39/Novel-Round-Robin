#include <stdio.h>

typedef struct {
    int process_id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int turnaround_time;
    int waiting_time;
} Process;

void performRoundRobin(Process processes[], int num_processes, int time_quantum) {
    int current_time = 0;
    int context_switch = 0;
    int total_turnaround_time = 0;
    int total_waiting_time = 0;
  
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
                
                int quantum = (processes[i].remaining_time <= time_quantum) ? processes[i].remaining_time : time_quantum;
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
    printf("Time Quantum: %d\n", time_quantum);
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
    int time_quantum;
  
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
  
    printf("Enter the time quantum: ");
    scanf("%d", &time_quantum);
  
    printf("\nExecuting Round Robin Scheduling with Time Quantum %d...\n", time_quantum);
    performRoundRobin(processes, num_processes, time_quantum);
  
    return 0;
}
	

