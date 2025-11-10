#include <stdio.h>

struct Process {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int waiting;
    int turnaround;
    int completed;
};

// ---------------- SJF PREEMPTIVE (SRTF) ----------------
void sjf_preemptive(struct Process p[], int n) {
    int completed = 0, current_time = 0, shortest = -1, min_remaining;
    float total_wait = 0, total_tat = 0;

    printf("\n--- Shortest Job First (Preemptive) ---\n");
    while (completed != n) {
        shortest = -1;
        min_remaining = 1e9;

        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= current_time && p[i].remaining > 0 && p[i].remaining < min_remaining) {
                min_remaining = p[i].remaining;
                shortest = i;
            }
        }

        if (shortest == -1) {
            current_time++;
            continue;
        }

        p[shortest].remaining--;
        current_time++;

        if (p[shortest].remaining == 0) {
            completed++;
            p[shortest].completed = current_time;
            p[shortest].turnaround = p[shortest].completed - p[shortest].arrival;
            p[shortest].waiting = p[shortest].turnaround - p[shortest].burst;
            total_wait += p[shortest].waiting;
            total_tat += p[shortest].turnaround;
        }
    }

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival, p[i].burst,
               p[i].completed, p[i].turnaround, p[i].waiting);
    }

    printf("\nAverage Waiting Time: %.2f", total_wait / n);
    printf("\nAverage Turnaround Time: %.2f\n", total_tat / n);
}

// ---------------- ROUND ROBIN ----------------
void round_robin(struct Process p[], int n, int quantum) {
    int completed = 0, current_time = 0;
    float total_wait = 0, total_tat = 0;
    int done[n];
    for (int i = 0; i < n; i++) done[i] = 0;

    printf("\n--- Round Robin (Quantum = %d) ---\n", quantum);

    while (completed != n) {
        int executed = 0;
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= current_time && p[i].remaining > 0) {
                executed = 1;
                if (p[i].remaining > quantum) {
                    current_time += quantum;
                    p[i].remaining -= quantum;
                } else {
                    current_time += p[i].remaining;
                    p[i].remaining = 0;
                    p[i].completed = current_time;
                    p[i].turnaround = p[i].completed - p[i].arrival;
                    p[i].waiting = p[i].turnaround - p[i].burst;
                    total_wait += p[i].waiting;
                    total_tat += p[i].turnaround;
                    completed++;
                }
            }
        }
        if (!executed) current_time++; // If no process ready, idle
    }

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival, p[i].burst,
               p[i].completed, p[i].turnaround, p[i].waiting);
    }

    printf("\nAverage Waiting Time: %.2f", total_wait / n);
    printf("\nAverage Turnaround Time: %.2f\n", total_tat / n);
}

// ---------------- MAIN FUNCTION ----------------
int main() {
    int n, quantum;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n], temp[n];
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("\nEnter Arrival Time for P%d: ", i + 1);
        scanf("%d", &p[i].arrival);
        printf("Enter Burst Time for P%d: ", i + 1);
        scanf("%d", &p[i].burst);
        p[i].remaining = p[i].burst;
    }

    printf("\nEnter Time Quantum for Round Robin: ");
    scanf("%d", &quantum);

    // Copy original data (since both algorithms modify remaining time)
    for (int i = 0; i < n; i++) temp[i] = p[i];

    sjf_preemptive(p, n); // Run SJF (Preemptive)
    round_robin(temp, n, quantum); // Run Round Robin

    return 0;
}
